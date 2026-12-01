#pragma once

#include <memory>
#include <vector>

#include "ProbabilityDistribution.h"

/// <summary>
/// Parameters used by AlgorithmInputGenerator to generate
/// a single AlgorithmInput.
/// </summary>
struct AlgorithmInputGeneratorParams {

    /// <summary>
    /// The number of objects in the AlgorithmInput to create.
    /// </summary>
    int numObjects;

    /// <summary>
    /// The number of stakeholders in the AlgorithmInput to create.
    /// </summary>
    int numStakeholders;

    /// <summary>
    /// The distribution of the object ratings in the AlgorithmInput
    /// to create. E.g. use a ExponentialDistribution to make low
    /// ratings more likely.
    /// </summary>
    std::shared_ptr<ProbabilityDistribution> ratingDistribution;

    /// <summary>
    /// How many different discrete ratings to use. The lower this value,
    /// the higher the likelihood for different objects having the same
    /// rating.
    /// Setting this to 0 disables rating quantization and allows any
    /// value for ratings what makes different objects having the same
    /// rating extremly unlikely.
    /// </summary>
    int ratingQuantization;

    /// <summary>
    /// The range from which the number of objects that a stakeholder is
    /// interested in is chosen, as percentage of all available objects.
    /// E.g. setting this to (0.5, 1.0) results in each stakeholders
    /// begin interested at least in the half of all objects.
    /// </summary>
    std::pair<double, double> numInterestsRange;

    /// <summary>
    /// How the number of objects that a stakeholder is interested in is
    /// distributed within the range. E.g. use a ExponentialDistribution
    /// to make stakeholders being interested in only few objects more
    /// likely.
    /// </summary>
    std::shared_ptr<ProbabilityDistribution> numInterestsDistribution;

    /// <summary>
    /// How the interest of the stakeholders is distributed among the
    /// objects. A value of 0 makes makes each stakeholder in which
    /// objects he is interested. With a higher value, the interest
    /// of the stakeholders increasingly focuses on certain objects
    /// while other objects become likely less interesting for all
    /// stakeholders.
    /// </summary>
    double interestDistribution;

    /// <summary>
    /// How much the rating of an object correlates with the likelihood
    /// that a stakeholder is interested in this object. Values must
    /// be between -1.0 and 1.0 Low values mean that the stakeholders
    /// are more likely interested in objects with low rating, high
    /// values that stakeholders are more likely interested in objects
    /// with high rating. A value of 0 means no correlation between
    /// interest and object rating.
    /// </summary>
    double interestRatingCorrelation;

    /// <summary>
    /// The number of the iteration where all other parameters are the
    /// same. This value is internally used as seed for the random
    /// number generator.
    /// </summary>
    unsigned int iteration;

    /// <summary>
    /// The seed used by the AlgorithmInputGenerator to produce these
    /// AlgorithmInputGeneratorParams.
    /// </summary>
    unsigned int seed;
};
