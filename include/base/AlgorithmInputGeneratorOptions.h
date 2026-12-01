#pragma once

#include <memory>
#include <vector>

#include "ProbabilityDistribution.h"

/// <summary>
/// Contains all possible values for AlgorithmInputGeneratorParams.
/// For the meaning of the values, see documentation of
/// AlgorithmInputGeneratorParams.
/// </summary>
struct AlgorithmInputGeneratorOptions {
    std::vector<int> possibleNumObjects;
    std::vector<int> possibleNumStakeholders;
    std::vector<std::shared_ptr<ProbabilityDistribution>> ratingDistributions;
    std::vector<int> ratingQuantizations;
    std::vector<std::pair<double, double>> numInterestsRanges;
    std::vector<std::shared_ptr<ProbabilityDistribution>> numInterestsDistributions;
    std::vector<double> interestDistributions;
    std::vector<double> interestRatingCorrelations;
    unsigned int numIterations;
};
