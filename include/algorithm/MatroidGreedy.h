#pragma once

#include "../base/AlgorithmBase.h"
#include "../../src/util/BitSetDynamic.h"

class MatroidGreedy : public AlgorithmBase
{
  public:
    bool run(const AlgorithmInput& input, int* const chosenObjects) override;
    const char* name() override { return "MatroidGreedy"; }
    AlgorithmEnum algorithmEnum() override { return AlgorithmEnum::MG; }

  private:
    bool augment(
        int object,
        const int* stakeholdersPerObjectOffsets,
        const int* stakeholdersPerObject,
        BitSetDynamic& visited,
        int* const chosenObjects);
};
