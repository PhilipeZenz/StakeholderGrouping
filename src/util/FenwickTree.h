#pragma once

#include <algorithm>
#include <vector>

/// <summary>
/// FenwickTree imlementation (see https://cp-algorithms.com/data_structures/fenwick.html)
/// Not part of Stakeholder Grouping or any other reference algorithm,
/// but required by the AlgorithmInputGenerator to create stakeholder
/// interests with a non-linear distribution.
/// </summary>
class FenwickTree
{
  private:
    std::vector<double> tree;
    std::vector<double> originalWeights;

  public:
    FenwickTree(const std::vector<double>& weights)
        : originalWeights(weights)
    {
        tree.resize(weights.size() + 1, 0.0);
        for (size_t i = 0; i < weights.size(); ++i)
        {
            add(i, weights[i]);
        }
    }

    void add(size_t idx, double delta)
    {
        idx++;
        while (idx < tree.size())
        {
            tree[idx] += delta;

            if (tree[idx] < 0.0)
            {
                // Fix double imprecision
                tree[idx] = 0.0;
            }

            idx += (idx & -static_cast<std::ptrdiff_t>(idx));
        }
    }

    void update(size_t idx, double newWeight)
    {
        double delta = newWeight - originalWeights[idx];
        originalWeights[idx] = newWeight;
        add(idx, delta);
    }

    double total() const
    {
        size_t idx = tree.size() - 1;
        double sum = 0;
        while (idx > 0)
        {
            sum += tree[idx];
            idx -= (idx & -static_cast<std::ptrdiff_t>(idx));
        }
        return (sum < 0.0) ? 0.0 : sum;
    }

    size_t indexOf(double r)
    {
        size_t idx = 0;
        for (size_t i = 1ULL << 30; i > 0; i >>= 1)
        {
            if (idx + i < tree.size() && r > tree[idx + i])
            {
                idx += i;
                r -= tree[idx];
            }
        }
        size_t finalIdx = std::min(idx, originalWeights.size() - 1);

        // Due to double imprecision, we may find an index where the weight is
        // 0.0. In this case, we just take the next index.
        while (finalIdx < originalWeights.size() && originalWeights[finalIdx] <= 0.0)
        {
            finalIdx++;
        }

        // If instead the index we found exceeds the size, we go backwards until
        // we find a valid element.
        if (finalIdx >= originalWeights.size())
        {
            finalIdx = originalWeights.size() - 1;
            while (finalIdx > 0 && originalWeights[finalIdx] <= 0.0)
            {
                finalIdx--;
            }
        }

        return finalIdx;
    }
};
