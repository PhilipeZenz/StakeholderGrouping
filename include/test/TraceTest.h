#pragma once
#include "../base/AlgorithmBase.h"
#include "../base/AlgorithmInputGenerator.h"
#include "../base/TestBase.h"

#include <filesystem>
#include <string>

/// <summary>
/// Executes the provided algorithms with all generated AlgorithmInput. If
/// an assertion error occurs in an algorithm, if an algorithm yields invalid
/// results or if the results of the algorithms differ for the same input,
/// emits an error message and automatically enters debugging.
/// </summary>
class TraceTest : public TestBase
{
  public:
    TraceTest(const AlgorithmInputGeneratorOptions& inputGeneratorOptions,
              AlgorithmEnum algorithmEnum,
              const std::string outDir)
        : TestBase(inputGeneratorOptions, algorithmEnum)
        , outDir(std::filesystem::path("traces") / outDir)
    {
    }

    void run() override;

  private:
    const std::filesystem::path outDir;
    std::filesystem::path getOutFilePath(AlgorithmInputGeneratorParams& params,
                                         AlgorithmInput& input,
                                         std::shared_ptr<AlgorithmBase> algorithm);
};
