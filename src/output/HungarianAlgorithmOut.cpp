#include "HungarianAlgorithmOut.h"

#include <iomanip>

namespace HungarianAlgorithmOut
{
void matrix(std::ostream& outStream, const double* const matrix, const int numRows, const int numColumns)
{
    for (int row = 0; row < numRows * numColumns; row += numColumns)
    {
        for (int column = 0; column < numColumns; ++column)
        {
            double val = matrix[row + column];
            if (val >= 0.0)
            {
                outStream << " ";
            }
            outStream << std::fixed << std::setprecision(6) << val;
            outStream << " ";
        }
        outStream << '\n';
    }
    outStream << '\n';
}

void independantZeros(
    std::ostream& outStream,
    const int numRows,
    const int numColumns,
    int* independantZeros)
{
    for (int row = 0; row < numRows; ++row)
    {
        for (int col = 0; col < numColumns; ++col)
        {
            if (col == independantZeros[row])
            {
                outStream << " 0.000000 ";
            }
            else
            {
                outStream << " -------- ";
            }
        }
        outStream << '\n';
    }
    outStream << '\n';
}
} // namespace HungarianAlgorithmOut
