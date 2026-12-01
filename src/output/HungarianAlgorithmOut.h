#pragma once

#include <ostream>

#include "../../include/algorithm/HungarianAlgorithm.h"
#include "../../include/base/AlgorithmInput.h"

namespace HungarianAlgorithmOut
{
void matrix(std::ostream& outStream, const double* const matrix, const int numRows, const int numColumns);
void independantZeros(std::ostream& outStream,
    const int numRows,
    const int numColumns,
    int* independantZeros);
}