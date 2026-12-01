#include "../../include/test/ValidationTest.h"

#include <chrono>
#include <iostream>

#include "../../include/base/AlgorithmAssertion.h"
#include "../output/CoreOut.h"
#include "../util/BitSetDynamic.h"
#include "../util/ConsoleHelper.h"

void ValidationTest::run()
{
    std::cout << "Validating " << inputGenerator.maxSeed << " test cases.";

    CoreOut::algorithms(std::cout, algorithms);

    AlgorithmInputGeneratorParams params;

    int numSolved = 0;
    int numNotSolvable = 0;
    int numErrors = 0;

    inputGenerator.reset(startSeed);
    while (std::optional<AlgorithmInput> input = inputGenerator.nextInput(params))
    {

#if defined(_DEBUG) || !defined(NDEBUG)
        bool printStatus = true;
#else
        // Only periodically emit messages in release mode. Much faster
        bool printStatus = params.seed == inputGenerator.maxSeed - 1 || params.seed % 10000 == 0;
#endif
        
        if (printStatus)
        {
            CoreOut::testProgress(std::cout, params.seed, inputGenerator.maxSeed);
            std::cout << " ";
            CoreOut::inputSummary(std::cout, *input);
            std::cout << " => ";
        }
        
        std::vector<TestResult> results(algorithms.size(), TestResult(*input));

        bool hasErrors = testAlgorithms(*input, results);
        bool resultsEqual = compareResults(results);

        if (!hasErrors && resultsEqual)
        {
            if (printStatus)
            {
                CoreOut::validationTestResultShort(std::cout, results[0]);
            }
            
            if (results[0].solutionFound)
            {
                ++numSolved;
            }
            else
            {
                ++numNotSolvable;
            }
        }
        else
        {
            std::cout << "ERROR\n";
            CoreOut::algorithmInput(std::cout, *input);

            for (size_t i = 0; i < algorithms.size(); ++i)
            {
                CoreOut::validationTestResultDetailed(std::cout, results[i]);
            }
            if (!resultsEqual)
            {
                std::cout << "Not all algorithms have come to the same result!\n";
            }
            ++numErrors;

#if defined(_DEBUG) || !defined(NDEBUG)
            testAlgorithmsDebug(*input);
#endif
        }
    }

    std::cout << "Solved:       " << numSolved << "\n";
    std::cout << "Not solvable: " << numNotSolvable << "\n";
    std::cout << "Errored:      " << numErrors << "\n";
}

bool ValidationTest::testAlgorithms(const AlgorithmInput& input, std::vector<ValidationTest::TestResult>& results)
{
    bool hasErrors = false;

    int* chosenObjects = new int[input.numStakeholders];

    for (size_t i = 0; i < algorithms.size(); ++i)
    {
        results[i].algorithm = algorithms[i];
        try
        {
            results[i].solutionFound = algorithms[i]->run(input, chosenObjects);
            results[i].testSuccessful = true;
            if (results[i].solutionFound)
            {
                results[i].chosenObjects.insert(
                    results[i].chosenObjects.begin(), chosenObjects, chosenObjects + input.numStakeholders);
                calculateTotalRating(input, results[i]);
                if (!validateStakeholderChoices(input, results[i]))
                {
                    hasErrors = true;
                }
            }
        }
        catch (const AlgorithmAssertion& e)
        {
            results[i].testSuccessful = false;
            results[i].assertionError = "Assertion failed: " + std::string(e.what());
            hasErrors = true;
        }
    }

    delete[] chosenObjects;

    return hasErrors;
}

void ValidationTest::testAlgorithmsDebug(const AlgorithmInput& input)
{
    int* chosenObjects = new int[input.numStakeholders];

    waitForEnter();
    for (size_t i = 0; i < algorithms.size(); ++i)
    {
        algorithms[i]->enableOutput(&std::cout, true);
        algorithms[i]->run(input, chosenObjects);
        algorithms[i]->disableOutput();
    }

    delete[] chosenObjects;
}

void ValidationTest::calculateTotalRating(const AlgorithmInput& input, TestResult& result)
{
    result.totalRating = 0.0;
    for (int i = 0; i < input.numStakeholders; ++i)
    {
        double rating = input.getRating(result.chosenObjects[i]);
        result.totalRating += rating;
    }
}

bool ValidationTest::validateStakeholderChoices(const AlgorithmInput& input, TestResult& result)
{
    BitSetDynamic chosenObjects(input.numObjects);

    auto isStakeholderInterestedInObject = [&input](int stakeholder, int chosenObject) {
        for (int idx = 0; idx < input.getNumInterests(stakeholder); ++idx)
        {
            int object = input.getInterests(stakeholder)[idx];
            if (object == chosenObject)
            {
                return true;
            }
        }
        return false;
    };

    bool valid = true;

    for (int stakeholder = 0; stakeholder < input.numStakeholders; ++stakeholder)
    {
        int chosenObject = result.chosenObjects[stakeholder];

        if (chosenObjects.contains(chosenObject))
        {
            result.validationErrors.push_back(
                "The object " + std::to_string(chosenObject) + " was chosen more than once!");
            valid = false;
        }

        chosenObjects.add(chosenObject);

        if (!isStakeholderInterestedInObject(stakeholder, chosenObject))
        {
            result.validationErrors.push_back(
                "Stakeholder " + std::to_string(stakeholder) + " is not allowed to take object " +
                std::to_string(chosenObject) + "!");
            valid = false;
        }
    }

    return valid;
}

bool ValidationTest::compareResults(const std::vector<TestResult>& results)
{
    bool latestSolutionFound = results[0].solutionFound;
    double latestTotalRating = results[0].totalRating;
    for (size_t i = 1; i < results.size(); ++i)
    {
        if (results[i].solutionFound != latestSolutionFound ||
            std::abs(results[i].totalRating - latestTotalRating) > 1e-9)
        {
            return false;
        }
        latestSolutionFound = results[i].solutionFound;
        latestTotalRating = results[i].totalRating;
    }

    return true;
}
