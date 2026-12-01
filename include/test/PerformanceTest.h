#pragma once

#include <filesystem>
#include <unordered_map>
#include <vector>

#include "../../src/util/CsvWriter.h"
#include "../base/AlgorithmBase.h"
#include "../base/AlgorithmInputGenerator.h"
#include "../base/TestBase.h"

/// <summary>
/// Executes the provided algorithms with all generated AlgorithmInput, measures
/// execution time and writes the results along with data from the AlgorithmInput
/// and AlgorithmInputGeneratorParams into a .csv file.
/// </summary>
class PerformanceTest : public TestBase
{
  public:
    PerformanceTest(const AlgorithmInputGeneratorOptions& inputGeneratorOptions,
                    AlgorithmEnum algorithmEnum,
                    const std::string outFileName,
                    const std::unordered_map<AlgorithmEnum, int>& numObjectCaps,
                    const std::unordered_map<AlgorithmEnum, int>& numStakeholderCaps)
        : TestBase(inputGeneratorOptions, algorithmEnum)
        , outFileName(outFileName)
        , numObjectCaps(numObjectCaps)
        , numStakeholderCaps(numStakeholderCaps)
    {
    }
    void run() override;

  private:
    inline static const std::filesystem::path outDir = std::filesystem::path("results") / "raw";
    static constexpr const char* csvFields[] = {"time",
                                                "algorithm",
                                                "numObjects",
                                                "numStakeholders",
                                                "matrixSize",
                                                "numInterests",
                                                "numInterestsPerStakeholder",
                                                "objectStakeholderRatio",
                                                "ratingDistribution",
                                                "ratingQuantization",
                                                "numInterestsRangeMin",
                                                "numInterestsRangeMax",
                                                "numInterestsDistribution",
                                                "interestDistribution",
                                                "interestRatingCorrelation"};

    const std::string outFileName;
    const std::unordered_map<AlgorithmEnum, int>& numObjectCaps;
    const std::unordered_map<AlgorithmEnum, int>& numStakeholderCaps;
    long long
    benchmarkAlgorithm(AlgorithmInput& input, std::shared_ptr<AlgorithmBase>& algorithm, int* const chosenObjects);
    CsvData getCsvData(AlgorithmInputGeneratorParams& params,
                       AlgorithmInput& input,
                       std::shared_ptr<AlgorithmBase>& algorithm,
                       long long duration);
};
