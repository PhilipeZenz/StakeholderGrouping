#pragma once

#include "../algorithm/BruteForce.h"
#include "../algorithm/HungarianAlgorithm.h"
#include "../algorithm/MatroidGreedy.h"
#include "../algorithm/ShortestSuccessivePath.h"
#include "../algorithm/StakeholderGrouping.h"
#include "AlgorithmBase.h"
#include "AlgorithmEnum.h"
#include "AlgorithmInputGenerator.h"
#include "AlgorithmInputGeneratorOptions.h"

/// <summary>
/// Base class for algorithm test runs.
/// </summary>
class TestBase
{
  public:
    TestBase(const AlgorithmInputGeneratorOptions& inputGeneratorOptions, AlgorithmEnum algorithmEnum)
        : inputGenerator(inputGeneratorOptions)
    {
        if (hasFlag(algorithmEnum, AlgorithmEnum::BruteForce))
        {
            algorithms.push_back(std::make_shared<BruteForce>());
        }
        if (hasFlag(algorithmEnum, AlgorithmEnum::HungarianAlgorithm))
        {
            algorithms.push_back(std::make_shared<HungarianAlgorithm>());
        }
        if (hasFlag(algorithmEnum, AlgorithmEnum::MatroidGreedy))
        {
            algorithms.push_back(std::make_shared<MatroidGreedy>());
        }
        if (hasFlag(algorithmEnum, AlgorithmEnum::ShortestSucessivePath))
        {
            algorithms.push_back(std::make_shared<ShortestSuccessivePath>());
        }
        if (hasFlag(algorithmEnum, AlgorithmEnum::StakeholderGrouping))
        {
            algorithms.push_back(std::make_shared<StakeholderGrouping>());
        }
    }
    virtual void run() = 0;

  protected:
    AlgorithmInputGenerator inputGenerator;
    std::vector<std::shared_ptr<AlgorithmBase>> algorithms;
};
