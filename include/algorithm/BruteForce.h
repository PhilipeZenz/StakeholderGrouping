#pragma once

#include "../base/AlgorithmBase.h"

class BruteForce : public AlgorithmBase
{
  public:
    bool run(const AlgorithmInput& input, int* const chosenObjects) override;
    const char* name() override { return "BruteForce"; }
    AlgorithmEnum algorithmEnum() override { return AlgorithmEnum::BF; }
};
