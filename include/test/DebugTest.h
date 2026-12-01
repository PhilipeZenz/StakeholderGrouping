#pragma once
#include "../base/AlgorithmBase.h"
#include "../base/AlgorithmInputGenerator.h"
#include "../base/TestBase.h"

#include <string>

/// <summary>
/// Executes the provided algorithms with all generated AlgorithmInput. If
/// an assertion error occurs in an algorithm, if an algorithm yields invalid
/// results or if the results of the algorithms differ for the same input,
/// emits an error message and automatically enters debugging.
/// </summary>
class DebugTest : public TestBase
{
  public:
    DebugTest(const AlgorithmInputGeneratorOptions& inputGeneratorOptions,
              AlgorithmEnum algorithmEnum,
              bool breakOnOutput,
              unsigned int startSeed = 0)
        : TestBase(inputGeneratorOptions, algorithmEnum)
        , breakOnOutput(breakOnOutput)
        , startSeed(startSeed)
    {
    }

    void run() override;

  private:
    const bool breakOnOutput;
    const unsigned int startSeed;
};
