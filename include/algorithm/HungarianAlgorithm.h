#pragma once

#include "../../src/util/BitSetDynamic.h"
#include "../../src/util/BitSetSmart.h"
#include "../../src/util/BitSetStatic.h"
#include "../base/AlgorithmBase.h"

/// <summary>
/// The bitset implementation to use to store the indices or columns or rows
/// in the matrix. Since the Hungarian Algorithm approach is not suitable for
/// a big number of objects, the selection of BitSetDynamic is the optimal case
/// for matrices that are small but can become also larger. Running tests with
/// 10, 50 and 80 objects, both BitSetStatic<128> and BitSetSmart<64> proved
/// to be slower, probably because BitSetStatic<128> uses space on the stack
/// that is rarely used and the overhead for the management of stack and heap
/// resources in BitSetSmart<64> is larger than the benefit of having only one
/// element of the bitset on the stack.
/// </summary>
using ColumnOrRowBitset = BitSetDynamic;

class HungarianAlgorithm : public AlgorithmBase
{
  public:
    bool run(const AlgorithmInput& input, int* const chosenObjects) override;
    const char* name() override { return "HungarianAlgorithm"; }
    AlgorithmEnum algorithmEnum() override { return AlgorithmEnum::HA; }

  private:
    void prepareMatrix(const AlgorithmInput& input, double* const matrix);
    void substractRowMinima(const AlgorithmInput& input, double* const matrix);
    void substractColumnMinima(const AlgorithmInput& input, double* const matrix);
    void adjustMatrix(const AlgorithmInput& input, double* const matrix, int* chosenObjects);
    int findIndependantZeros(
        const AlgorithmInput& input,
        double* const matrix,
        int* chosenObjects,
        ColumnOrRowBitset& visited);

    bool augment(
        const AlgorithmInput& input,
        const std::vector<int>* const zeroColumns,
        int* columnToRow,
        int row,
        ColumnOrRowBitset& visited);

    bool validateChosenObjects(const AlgorithmInput& input, int* chosenObjects);

    /// <summary>
    /// Epsilon value for double corrections of double imprecision towards zero.
    /// Choosing this value too low may cause the algorithm being stuck in endless
    /// loops, choosing this value too high may lead to inaccurate, suboptimal
    /// solutions yielded by the algorithm.
    /// </summary>
    static constexpr double epsilon = 1e-15;
};
