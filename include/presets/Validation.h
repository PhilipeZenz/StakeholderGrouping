#pragma once

#include <ranges>

#include "../base/AlgorithmInputGenerator.h"

using Range = std::pair<double, double>;

namespace Presets
{

namespace Validation
{

/// <summary>
/// Generates input for the algorithms to validate them against each
/// other while modulating the most important parameters of the
/// AlgorithmInputGenerator.
/// These AlgorithmInputGeneratorOptions are not suitable for BruteForce.
/// </summary>
/// <returns></returns>
static const AlgorithmInputGeneratorOptions& standard()
{
    static const AlgorithmInputGeneratorOptions options{
        .possibleNumObjects = {1, 3, 10, 30, 50},
        .possibleNumStakeholders = {1, 3, 5, 10, 15, 20},
        .ratingDistributions = {std::make_shared<RealDistribution>()},
        .ratingQuantizations = {0, 1, 5, 100},
        .numInterestsRanges = {Range(0.0, 1.0)},
        .numInterestsDistributions = {std::make_shared<RealDistribution>()},
        .interestDistributions = {0, 1, 100},
        .interestRatingCorrelations = {0},
        .numIterations = 10};

    return options;
}

/// <summary>
/// Generates input for the algorithms to validate them against each
/// other while modulating the most important parameters of the
/// AlgorithmInputGenerator. Uses only a very small number of stakeholders
/// to allow the validation against the Brute Force Implementation.
/// </summary>
/// <returns></returns>
static const AlgorithmInputGeneratorOptions& small()
{
    static const AlgorithmInputGeneratorOptions options{
        .possibleNumObjects = {1, 3, 10, 30, 50},
        .possibleNumStakeholders = {1, 2, 3, 4, 5},
        .ratingDistributions = {std::make_shared<RealDistribution>()},
        .ratingQuantizations = {0, 1, 5, 100},
        .numInterestsRanges = {Range(0.0, 1.0)},
        .numInterestsDistributions = {std::make_shared<RealDistribution>()},
        .interestDistributions = {0, 1, 100},
        .interestRatingCorrelations = {0},
        .numIterations = 10};

    return options;
}

/// <summary>
/// Generates input for the algorithms to validate them against each
/// other while extensively using the parameters of the
/// AlgorithmInputGenerator. May take a lot of time to run.
/// These AlgorithmInputGeneratorOptions are not suitable for BruteForce.
/// </summary>
/// <returns></returns>
static const AlgorithmInputGeneratorOptions& exhaustive()
{
    static const AlgorithmInputGeneratorOptions options{
        .possibleNumObjects = {1, 3, 10, 30, 50, 100, 1500},
        .possibleNumStakeholders = {1, 3, 5, 15, 20, 40},
        .ratingDistributions =
            {std::make_shared<RealDistribution>(),
             std::make_shared<ExponentialDistribution>(),
             std::make_shared<ExponentialDistribution>(0.1),
             std::make_shared<ExponentialDistribution>(100),
             std::make_shared<ReflectedExponentialDistribution>(),
             std::make_shared<ReflectedExponentialDistribution>(0.1),
             std::make_shared<ReflectedExponentialDistribution>(100),
             std::make_shared<NormalDistribution>(),
             std::make_shared<NormalDistribution>(0.1),
             std::make_shared<NormalDistribution>(10),
             std::make_shared<InvertedNormalDistribution>(),
             std::make_shared<InvertedNormalDistribution>(0.1),
             std::make_shared<InvertedNormalDistribution>(10)},
        .ratingQuantizations = {0, 1, 5, 100},
        .numInterestsRanges = {Range(0.2, 1.0), Range(0.2, 0.5), Range(0.5, 1.0), Range(0.2, 0.8)},
        .numInterestsDistributions =
            {std::make_shared<RealDistribution>(),
             std::make_shared<ExponentialDistribution>(),
             std::make_shared<ExponentialDistribution>(0.1),
             std::make_shared<ExponentialDistribution>(100),
             std::make_shared<ReflectedExponentialDistribution>(),
             std::make_shared<ReflectedExponentialDistribution>(0.1),
             std::make_shared<ReflectedExponentialDistribution>(100),
             std::make_shared<NormalDistribution>(),
             std::make_shared<NormalDistribution>(0.1),
             std::make_shared<NormalDistribution>(10),
             std::make_shared<InvertedNormalDistribution>(),
             std::make_shared<InvertedNormalDistribution>(0.1),
             std::make_shared<InvertedNormalDistribution>(10)},
        .interestDistributions = {0, 1, 100},
        .interestRatingCorrelations = {0, 1, -1, 0.5, -0.5},
        .numIterations = 10};

    return options;
}

} // namespace Validation
} // namespace Presets
