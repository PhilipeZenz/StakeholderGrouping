#pragma once

#include <ranges>

#include "../base/AlgorithmInputGenerator.h"

using Range = std::pair<double, double>;

namespace Presets
{

namespace Debug
{

/// <summary>
/// Generates few example input for manual testing of the algorithm.
/// </summary>
/// <returns></returns>
static const AlgorithmInputGeneratorOptions& examples()
{
    static const AlgorithmInputGeneratorOptions options{
        .possibleNumObjects = {3, 5, 10},
        .possibleNumStakeholders = {3, 5},
        .ratingDistributions = {std::make_shared<RealDistribution>()},
        .ratingQuantizations = {100},
        .numInterestsRanges = {Range(0.0, 1.0)},
        .numInterestsDistributions = {std::make_shared<RealDistribution>()},
        .interestDistributions = {0, 10},
        .interestRatingCorrelations = {0},
        .numIterations = 2};

    return options;
}

} // namespace Debug
} // namespace Presets
