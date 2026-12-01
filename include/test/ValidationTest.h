#pragma once
#include "../base/AlgorithmBase.h"
#include "../base/AlgorithmInputGenerator.h"
#include "../base/TestBase.h"

/// <summary>
/// Executes the provided algorithms with all generated AlgorithmInput. If
/// an assertion error occurs in an algorithm, if an algorithm yields invalid
/// results or if the results of the algorithms differ for the same input,
/// emits an error message and automatically enters debugging.
/// </summary>
class ValidationTest : public TestBase
{
  public:
    struct TestResult {
        TestResult(const AlgorithmInput& input)
            : input(input)
        {
        }
        const AlgorithmInput& input;
        std::vector<int> chosenObjects;
        std::shared_ptr<AlgorithmBase> algorithm;
        bool testSuccessful = false;
        bool solutionFound = false;
        double totalRating = -1.0;
        std::string assertionError = "";
        std::vector<std::string> validationErrors;
    };

    ValidationTest(const AlgorithmInputGeneratorOptions& inputGeneratorOptions,
                   AlgorithmEnum algorithmEnum,
                   unsigned int startSeed = 0)
        : TestBase(inputGeneratorOptions, algorithmEnum)
        , startSeed(startSeed)
    {
    }

    void run() override;

  private:
    const unsigned int startSeed;
    bool testAlgorithms(const AlgorithmInput& input, std::vector<ValidationTest::TestResult>& results);
    void testAlgorithmsDebug(const AlgorithmInput& input);
    static void calculateTotalRating(const AlgorithmInput& input, ValidationTest::TestResult& result);
    static bool validateStakeholderChoices(const AlgorithmInput& input, ValidationTest::TestResult& result);
    static bool compareResults(const std::vector<TestResult>& results);
};
