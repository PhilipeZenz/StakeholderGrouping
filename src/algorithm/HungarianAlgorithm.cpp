#include "../../include/algorithm/HungarianAlgorithm.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <iostream>
#include <vector>

#include "../../include/base/AlgorithmAssertion.h"
#include "../output/HungarianAlgorithmOut.h"

bool HungarianAlgorithm::run(const AlgorithmInput& input, int* const chosenObjects)
{
    if (input.numStakeholders > input.numObjects)
    {
        return false;
    }

    double* matrix = new double[input.numObjects * input.numStakeholders];

    prepareMatrix(input, matrix);
    OUTPUT(HungarianAlgorithmOut::matrix, matrix, input.numStakeholders, input.numObjects);

    substractRowMinima(input, matrix);
    OUTPUT(HungarianAlgorithmOut::matrix, matrix, input.numStakeholders, input.numObjects);

    if (input.numObjects == input.numStakeholders)
    {
        // In a quadratic matrix, we can also substract the column minima and create more zeros to
        // find the solution faster. In a rectangular matrix though, this would have an effect on
        // the result.
        substractColumnMinima(input, matrix);
        OUTPUT(HungarianAlgorithmOut::matrix, matrix, input.numStakeholders, input.numObjects);
    }

    ColumnOrRowBitset visited(input.numObjects);
    std::fill(chosenObjects, chosenObjects + input.numStakeholders, -1);

    while (true)
    {
        int numIndependantZeros = findIndependantZeros(input, matrix, chosenObjects, visited);
        OUTPUT(HungarianAlgorithmOut::independantZeros, input.numStakeholders, input.numObjects, chosenObjects);

        if (numIndependantZeros == input.numStakeholders)
        {
            break;
        }

        adjustMatrix(input, matrix, chosenObjects);
        OUTPUT(HungarianAlgorithmOut::matrix, matrix, input.numStakeholders, input.numObjects);
    }

    // Ensure that no stakeholder has choosen an object in
    // which he is actually not interested.
    bool solutionFound = validateChosenObjects(input, chosenObjects);

    delete[] matrix;

    return solutionFound;
}

void HungarianAlgorithm::prepareMatrix(const AlgorithmInput& input, double* const matrix)
{
    double effortfulJob = 2 * input.numStakeholders;

    // Initialize the matrix with very high efforts. Only where
    // a stakeholder is allowed to choose an object, we reduce
    // the effort.
    std::fill_n(matrix, input.numObjects * input.numStakeholders, effortfulJob);

    for (int stakeholder = 0; stakeholder < input.numStakeholders; ++stakeholder)
    {
        int numInterests = input.getNumInterests(stakeholder);
        for (int objectIdx = 0; objectIdx < numInterests; ++objectIdx)
        {
            int object = input.getInterests(stakeholder)[objectIdx];
            double rating = input.getRating(object);
            int matrixIdx = stakeholder * input.numObjects + object;

            // Hungarian algorithm minimizes the efforts, therefore invert the object rating.
            matrix[matrixIdx] = -rating;
        }
    }
}

void HungarianAlgorithm::substractRowMinima(const AlgorithmInput& input, double* const matrix)
{
    for (int row = 0; row < input.numStakeholders * input.numObjects; row += input.numObjects)
    {
        int rowEnd = row + input.numObjects;
        double minimum = matrix[row];
        for (int i = row + 1; i < rowEnd; ++i)
        {
            if (matrix[i] < minimum)
            {
                minimum = matrix[i];
            }
        }
        for (int i = row; i < rowEnd; ++i)
        {
            matrix[i] -= minimum;
        }
    }
}

void HungarianAlgorithm::substractColumnMinima(const AlgorithmInput& input, double* const matrix)
{
    for (int column = 0; column < input.numStakeholders; ++column)
    {
        double minimum = matrix[column];
        int columnEnd = column + input.numObjects * input.numStakeholders;
        for (int i = column + input.numObjects; i < columnEnd; i += input.numObjects)
        {
            if (matrix[i] < minimum)
            {
                minimum = matrix[i];
            }
        }
        for (int i = column; i < columnEnd; i += input.numObjects)
        {
            matrix[i] -= minimum;
        }
    }
}

int HungarianAlgorithm::findIndependantZeros(
    const AlgorithmInput& input,
    double* const matrix,
    int* chosenObjects,
    ColumnOrRowBitset& visited)
{

    int* columnToRow = new int[input.numObjects];
    std::fill_n(columnToRow, input.numObjects, -1);

    int matchingSize = 0;

    for (int row = 0; row < input.numStakeholders; ++row)
    {
        if (chosenObjects[row] != -1)
        {
            columnToRow[chosenObjects[row]] = row;
            ++matchingSize;
        }
    }

    std::vector<int>* zeroColumns = new std::vector<int>[input.numObjects];

    for (int row = 0; row < input.numStakeholders; ++row)
    {
        for (int col = 0; col < input.numObjects; ++col)
        {
            if (std::abs(matrix[row * input.numObjects + col]) <= epsilon)
            {
                zeroColumns[row].push_back(col);
            }
        }
    }

    for (int row = 0; row < input.numStakeholders; ++row)
    {
        if (chosenObjects[row] != -1)
        {
            continue;
        }
        visited.clear();
        if (augment(input, zeroColumns, columnToRow, row, visited))
        {
            ++matchingSize;
        }
    }

    std::fill(chosenObjects, chosenObjects + input.numStakeholders, -1);

    for (int col = 0; col < input.numObjects; ++col)
    {
        if (columnToRow[col] != -1)
        {
            chosenObjects[columnToRow[col]] = col;
        }
    }

    delete[] zeroColumns;
    delete[] columnToRow;

    return matchingSize;
}

bool HungarianAlgorithm::augment(
    const AlgorithmInput& input,
    const std::vector<int>* const zeroColumns,
    int* columnToRow,
    int row,
    ColumnOrRowBitset& visited)
{
    for (int col : zeroColumns[row])
    {
        if (visited.contains(col))
        {
            continue;
        }

        visited.add(col);

        if (columnToRow[col] == -1)
        {
            columnToRow[col] = row;
            return true;
        }

        if (augment(input, zeroColumns, columnToRow, columnToRow[col], visited))
        {
            columnToRow[col] = row;
            return true;
        }
    }
    return false;
}

void HungarianAlgorithm::adjustMatrix(const AlgorithmInput& input, double* const matrix, int* chosenObjects)
{
    ColumnOrRowBitset reachableRows(input.numStakeholders);
    ColumnOrRowBitset reachableColumns(input.numObjects);

    int* columnToRow = new int[input.numObjects];
    std::fill_n(columnToRow, input.numObjects, -1);

    for (int row = 0; row < input.numStakeholders; ++row)
    {
        if (chosenObjects[row] != -1)
            columnToRow[chosenObjects[row]] = row;
    }

    std::vector<int> stack;
    for (int row = 0; row < input.numStakeholders; ++row)
    {
        if (chosenObjects[row] == -1)
        {
            reachableRows.add(row);
            stack.push_back(row);
        }
    }

    while (!stack.empty())
    {
        int row = stack.back();
        stack.pop_back();

        for (int col = 0; col < input.numObjects; ++col)
        {
            if (std::abs(matrix[row * input.numObjects + col]) > epsilon)
                continue;

            // From a row, follow only unmatched zero edges.
            if (chosenObjects[row] == col || reachableColumns.contains(col))
                continue;

            reachableColumns.add(col);

            // From a column, follow its matched edge back to a row.
            int matchedRow = columnToRow[col];
            if (matchedRow != -1 && !reachableRows.contains(matchedRow))
            {
                reachableRows.add(matchedRow);
                stack.push_back(matchedRow);
            }
        }
    }

    // Step 2: Find the smallest uncovered value.
    // The minimum cover consists of:
    // unreachable rows + reachable columns.
    // Uncovered cells are reachable rows + unreachable columns.
    double minimum = std::numeric_limits<double>::infinity();

    for (int row = 0; row < input.numStakeholders; ++row)
    {
        if (!reachableRows.contains(row))
            continue;

        for (int col = 0; col < input.numObjects; ++col)
        {
            if (!reachableColumns.contains(col))
            {
                minimum = std::min(minimum, matrix[row * input.numObjects + col]);
            }
        }
    }
    ALGORITHM_ASSERT(std::isfinite(minimum), "Non finite minimum");

    // Step 3: Adjust the matrix.
    for (int row = 0; row < input.numStakeholders; ++row)
    {
        for (int col = 0; col < input.numObjects; ++col)
        {
            int idx = row * input.numObjects + col;

            if (reachableRows.contains(row) && !reachableColumns.contains(col))
            {
                // Uncovered cell: subtract the minimum.
                matrix[idx] -= minimum;
            }
            else if (!reachableRows.contains(row) && reachableColumns.contains(col))
            {
                // Covered twice: add the minimum.
                matrix[idx] += minimum;
            }
        }
    }

    delete[] columnToRow;
}

bool HungarianAlgorithm::validateChosenObjects(const AlgorithmInput& input, int* chosenObjects)
{
    for (int stakeholder = 0; stakeholder < input.numStakeholders; ++stakeholder)
    {
        bool found = false;
        int chosenObject = chosenObjects[stakeholder];
        int numInterests = input.getNumInterests(stakeholder);
        for (int objectIdx = 0; objectIdx < numInterests; ++objectIdx)
        {
            int object = input.getInterests(stakeholder)[objectIdx];
            if (object == chosenObject)
            {
                // The stakeholder has chosen an object in which he is interested.
                found = true;
                break;
            }
        }
        if (!found)
        {
            // The stakeholder has chosen an object in which he is NOT interested.
            return false;
        }
    }

    return true;
}
