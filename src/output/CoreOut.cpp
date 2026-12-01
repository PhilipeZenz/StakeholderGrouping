#include "CoreOut.h"

#include <iomanip>
#include <iostream>
#include <sstream>

namespace CoreOut
{

void wrappedText(std::ostream& outStream, std::string_view text, size_t width, size_t indent = 0)
{
    std::istringstream stream{std::string(text)};
    std::string word;
    size_t lineLength = 0;

    outStream << std::string(indent, ' ');

    while (stream >> word)
    {
        if (lineLength + word.length() + 1 > width && lineLength > 0)
        {
            outStream << '\n' << std::string(indent, ' ');
            lineLength = 0;
        }
        else if (lineLength > 0)
        {
            outStream << ' ';
            ++lineLength;
        }

        outStream << word;
        lineLength += word.length();
    }

    outStream << '\n';
}

void algorithms(std::ostream& outStream, const std::vector<std::shared_ptr<AlgorithmBase>>& algorithms)
{
    outStream << "Algorithms:\n";
    for (size_t i = 0; i < algorithms.size(); ++i)
    {
        outStream << (i + 1) << ". " << algorithms[i]->name() << "\n";
    }
    outStream << "\n\n";
}

void algorithmInput(std::ostream& outStream, const AlgorithmInput& input)
{
    const int maxMumObjectsPerLine = 10;

    int objectsWidth = static_cast<int>(std::log10(input.numObjects - 1)) + 1;
    int stakeholdersWidth = static_cast<int>(std::log10(input.numStakeholders - 1)) + 1;

    outStream << "Objects:\n";

    for (int object = 0; object < input.numObjects; ++object)
    {
        outStream << std::setw(objectsWidth) << object;
        outStream << " => ";
        outStream << std::fixed << std::setprecision(3) << input.getRating(object);

        if ((object + 1) % maxMumObjectsPerLine == 0)
        {
            outStream << '\n';
        }
        else
        {
            outStream << "   ";
        }
    }
    outStream << "\n\n";

    outStream << "Stakeholders:\n";

    for (int stakeholder = 0; stakeholder < input.numStakeholders; ++stakeholder)
    {
        outStream << std::setw(stakeholdersWidth) << stakeholder;
        outStream << " => ";

        for (int idx = 0; idx < input.getNumInterests(stakeholder); ++idx)
        {
            if (idx != 0)
            {
                if (idx % maxMumObjectsPerLine == 0)
                {
                    outStream << "\n";
                    outStream << std::setw(stakeholdersWidth) << " ";
                    outStream << "    ";
                }
                else
                {
                    outStream << " ";
                }
            }

            int object = input.getInterests(stakeholder)[idx];
            double rating = input.getRating(object);
            outStream << std::setw(objectsWidth) << object;
            outStream << " (";
            outStream << std::fixed << std::setprecision(3) << rating;
            outStream << ")";
        }

        outStream << '\n';
    }
    outStream << '\n';
}

void testProgress(std::ostream& outStream, unsigned int currentSeed, unsigned int maxSeed)
{
    double percentComplete = static_cast<double>(currentSeed) / maxSeed * 100.0;

    outStream << currentSeed << "/" << maxSeed;
    outStream << " (";
    outStream << std::fixed << std::setprecision(2) << percentComplete;
    outStream << " %)";
}

void inputSummary(std::ostream& outStream, const AlgorithmInput& input)
{
    outStream << " [";
    outStream << input.numObjects;
    outStream << ", ";
    outStream << input.numStakeholders;
    outStream << "]";
}

void chosenObjects(std::ostream& outStream, const AlgorithmInput& input, const int* const chosenObjects)
{
    outStream << "Chosen objects:\n";
    for (int i = 0; i < input.numStakeholders; ++i)
    {
        double rating = input.getRating(chosenObjects[i]);
        outStream << i << " => " << chosenObjects[i] << " (" << rating << ")\n";
    }
    outStream << "\n";
}

void totalRating(std::ostream& outStream, const double totalRating)
{
    outStream << std::fixed << std::setprecision(10);
    outStream << "Total rating: " << totalRating << "\n";
    outStream << "\n";
}

void notSolvable(std::ostream& outStream)
{
    outStream << "not solvable\n";
    outStream << "\n";
}

void separator(std::ostream& outStream) { outStream << "------------------------------\n"; }

void validationTestResultShort(std::ostream& outStream, const ValidationTest::TestResult& result)
{
    if (result.testSuccessful)
    {
        outStream << "successful (";
        if (result.solutionFound)
        {
            outStream << std::fixed << std::setprecision(3) << result.totalRating;
        }
        else
        {
            outStream << "not solvable";
        }
        outStream << ")";
    }
    else
    {
        outStream << "ERROR";
    }
    outStream << '\n';
}

void validationTestResultDetailed(std::ostream& outStream, const ValidationTest::TestResult& result)
{
    outStream << "Results (" << result.algorithm->name() << "):\n\n";
    if (!result.testSuccessful)
    {
        if (!result.assertionError.empty())
        {
            outStream << "Assertion failed: " << result.assertionError;
        }
        else
        {
            outStream << "Unknown error!";
        }
        outStream << '\n';
        return;
    }
    if (!result.solutionFound)
    {
        CoreOut::notSolvable(outStream);
    }
    else
    {
        CoreOut::chosenObjects(outStream, result.input, result.chosenObjects.data());
        CoreOut::totalRating(outStream, result.totalRating);
    }
    if (result.validationErrors.size())
    {
        for (std::string error : result.validationErrors)
        {
            outStream << error << "\n";
        }
        outStream << "\n";
    }
}
} // namespace CoreOut
