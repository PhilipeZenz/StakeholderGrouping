#pragma once

#include <map>
#include <ranges>

#include "../base/AlgorithmInputGenerator.h"

using Range = std::pair<double, double>;

namespace Presets
{

namespace Performance
{
static const AlgorithmInputGeneratorOptions& standard()
{
    static const AlgorithmInputGeneratorOptions options{
        .possibleNumObjects = {10, 30, 60, 100, 140, 190, 250},
        .possibleNumStakeholders = {1, 3, 6, 10, 14, 19, 25, 32},
        .ratingDistributions =
            {std::make_shared<RealDistribution>(),
             std::make_shared<ExponentialDistribution>(),
             std::make_shared<ReflectedExponentialDistribution>(),
             std::make_shared<NormalDistribution>(),
             std::make_shared<InvertedNormalDistribution>()},
        .ratingQuantizations = {0, 10},
        .numInterestsRanges = {Range(0.0, 1.0), Range(0.0, 0.5), Range(0.5, 1.0)},
        .numInterestsDistributions =
            {std::make_shared<RealDistribution>(),
             std::make_shared<ExponentialDistribution>(),
             std::make_shared<ReflectedExponentialDistribution>(),
             std::make_shared<NormalDistribution>(),
             std::make_shared<InvertedNormalDistribution>()},
        .interestDistributions = {0, 1, 10},
        .interestRatingCorrelations = {0, 1},
        .numIterations = 1};

    return options;
}

static const AlgorithmInputGeneratorOptions& quick()
{
    static const AlgorithmInputGeneratorOptions options{
        .possibleNumObjects = {10, 60, 100, 250},
        .possibleNumStakeholders = {1, 6, 10, 25},
        .ratingDistributions =
            {std::make_shared<RealDistribution>(),
             std::make_shared<ExponentialDistribution>(),
             std::make_shared<ReflectedExponentialDistribution>(),
             std::make_shared<NormalDistribution>(),
             std::make_shared<InvertedNormalDistribution>()},
        .ratingQuantizations = {0, 10},
        .numInterestsRanges = {Range(0.0, 1.0), Range(0.0, 0.5), Range(0.5, 1.0)},
        .numInterestsDistributions =
            {std::make_shared<RealDistribution>(),
             std::make_shared<ExponentialDistribution>(),
             std::make_shared<ReflectedExponentialDistribution>(),
             std::make_shared<NormalDistribution>(),
             std::make_shared<InvertedNormalDistribution>()},
        .interestDistributions = {0, 1, 10},
        .interestRatingCorrelations = {0},
        .numIterations = 1};

    return options;
}

const AlgorithmInputGeneratorOptions& risingNumObjects(const int numStakeholders, const int limit)
{
    static std::map<std::pair<int, int>, AlgorithmInputGeneratorOptions> presets;

    auto key = std::make_pair(numStakeholders, limit);

    auto it = presets.find(key);

    if (it == presets.end())
    {
        auto createOptions = [&]() {
            AlgorithmInputGeneratorOptions options{
                .possibleNumObjects =
                    [&]() {
                        std::vector<int> v;
                        for (int i = 1; i <= limit; i = i << 1)
                        {
                            v.push_back(i + numStakeholders);
                        }
                        return v;
                    }(),
                .possibleNumStakeholders = {numStakeholders},
                .ratingDistributions = {std::make_shared<RealDistribution>()},
                .ratingQuantizations = {0, 1, 10},
                .numInterestsRanges = {{0.0, 1.0}, {0.0, 0.5}, {0.5, 1.0}},
                .numInterestsDistributions = {std::make_shared<RealDistribution>()},
                .interestDistributions = {0},
                .interestRatingCorrelations = {0, 0.5, -0.5},
                .numIterations = 5};

            return options;
        };

        it = presets.emplace(key, createOptions()).first;
    }

    return it->second;
}

const AlgorithmInputGeneratorOptions& risingNumStakeholders(const int numObjects, const int limit)
{
    static std::map<std::pair<int, int>, AlgorithmInputGeneratorOptions> presets;

    auto key = std::make_pair(numObjects, limit);

    auto it = presets.find(key);

    if (it == presets.end())
    {
        auto createOptions = [&]() {
            AlgorithmInputGeneratorOptions options{
                .possibleNumObjects = {numObjects},
                .possibleNumStakeholders =
                    [&]() {
                        std::vector<int> v;
                        for (int i = 1; i < limit && i < numObjects; i += 1)
                            v.push_back(i);
                        return v;
                    }(),
                .ratingDistributions = {std::make_shared<RealDistribution>()},
                .ratingQuantizations = {0, 1, 10},
                .numInterestsRanges = {{0.0, 1.0}, {0.0, 0.5}, {0.5, 1.0}},
                .numInterestsDistributions = {std::make_shared<RealDistribution>()},
                .interestDistributions = {0},
                .interestRatingCorrelations = {0, 0.5, -0.5},
                .numIterations = 5};

            return options;
        };

        it = presets.emplace(key, createOptions()).first;
    }

    return it->second;
}

static const AlgorithmInputGeneratorOptions& risingInterests()
{
    static const AlgorithmInputGeneratorOptions options{
        .possibleNumObjects = {1500},
        .possibleNumStakeholders = {40},
        .ratingDistributions = {std::make_shared<RealDistribution>()},
        .ratingQuantizations = {0},
        .numInterestsRanges = {Range(0.1, 0.1), Range(0.3, 0.3), Range(0.5, 0.5), Range(0.7, 0.7), Range(0.9, 0.9)},
        .numInterestsDistributions = {std::make_shared<RealDistribution>()},
        .interestDistributions = {1},
        .interestRatingCorrelations = {0},
        .numIterations = 50};

    return options;
}

static const AlgorithmInputGeneratorOptions& changingInterestDistributions()
{
    static const AlgorithmInputGeneratorOptions options{
        .possibleNumObjects = {1500},
        .possibleNumStakeholders = {40},
        .ratingDistributions = {std::make_shared<RealDistribution>()},
        .ratingQuantizations = {0},
        .numInterestsRanges = {Range(0.0, 1.0)},
        .numInterestsDistributions =
            {std::make_shared<RealDistribution>(),
             std::make_shared<ExponentialDistribution>(),
             std::make_shared<ReflectedExponentialDistribution>(),
             std::make_shared<NormalDistribution>(),
             std::make_shared<InvertedNormalDistribution>()},
        .interestDistributions = {1},
        .interestRatingCorrelations = {0},
        .numIterations = 50};

    return options;
}

} // namespace Performance
} // namespace Presets
