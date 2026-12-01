#include "../../include/base/AlgorithmInputGenerator.h"

#include <algorithm>
#include <memory>
#include <numeric>
#include <random>

#include "../util/FenwickTree.h"

std::optional<AlgorithmInput> AlgorithmInputGenerator::nextInput(AlgorithmInputGeneratorParams& params)
{
    if (currentSeed == maxSeed)
    {
        return std::nullopt;
    }

    return getInput(currentSeed++, params);
}

AlgorithmInput AlgorithmInputGenerator::getInput(unsigned int seed, AlgorithmInputGeneratorParams& params)
{
    params = getParams(seed);
    return generateInput(params);
}

const AlgorithmInputGeneratorParams AlgorithmInputGenerator::getParams(unsigned int seed)
{
    auto nextOption = [&seed](unsigned int numOptions) {
        unsigned int option = seed % numOptions;
        seed /= numOptions;
        return option;
    };

    auto nextVectorOption = [&nextOption]<typename T>(const std::vector<T>& options) {
        unsigned int numOptions = static_cast<unsigned int>(options.size());
        return options[nextOption(numOptions)];
    };

    AlgorithmInputGeneratorParams params;
    params.seed = seed;
    params.iteration = nextOption(options.numIterations);
    params.interestRatingCorrelation = nextVectorOption(options.interestRatingCorrelations);
    params.interestDistribution = nextVectorOption(options.interestDistributions);
    params.numInterestsDistribution = nextVectorOption(options.numInterestsDistributions);
    params.numInterestsRange = nextVectorOption(options.numInterestsRanges);
    params.ratingQuantization = nextVectorOption(options.ratingQuantizations);
    params.ratingDistribution = nextVectorOption(options.ratingDistributions);
    params.numStakeholders = nextVectorOption(options.possibleNumStakeholders);
    params.numObjects = nextVectorOption(options.possibleNumObjects);

    return params;
}

AlgorithmInput AlgorithmInputGenerator::generateInput(const AlgorithmInputGeneratorParams& params)
{
    randomGenerator.seed(params.iteration);

    AlgorithmInputBuilder input;
    input.numObjects = params.numObjects;
    input.numStakeholders = params.numStakeholders;
    generateObjectRatings(input, params);
    generateStakeholderInterests(input, params);

    return AlgorithmInput(
        input.numObjects,
        input.numStakeholders,
        input.numInterests,
        std::move(input.ratings),
        std::move(input.interests),
        std::move(input.numInterestsPerStakeholder),
        std::move(input.interestsPerStakeholder));
}

void AlgorithmInputGenerator::generateObjectRatings(
    AlgorithmInputBuilder& input,
    const AlgorithmInputGeneratorParams& params)
{
    input.ratings = new double[input.numObjects];

    for (int object = 0; object < params.numObjects; ++object)
    {
        double rating = params.ratingDistribution->get(randomGenerator);
        if (params.ratingQuantization != 0)
        {
            int step = static_cast<int>(rating * (params.ratingQuantization + 1));
            if (step > params.ratingQuantization)
            {
                step = params.ratingQuantization;
            }
            rating = static_cast<double>(step) / params.ratingQuantization;
        }
        input.ratings[object] = rating;
    }
}

void AlgorithmInputGenerator::generateStakeholderInterests(
    AlgorithmInputBuilder& input,
    const AlgorithmInputGeneratorParams& params)
{
    generateNumInterests(input, params);

    input.interests = new int[input.numInterests];
    input.interestsPerStakeholder = new int*[params.numStakeholders];

    if (params.interestDistribution != 0.0 || params.interestRatingCorrelation != 0.0)
    {
        generateStakeholderInterestsWithDistribution(input, params);
    }
    else
    {
        generateStakeholderInterestsFast(input, params);
    }
}

void AlgorithmInputGenerator::generateNumInterests(
    AlgorithmInputBuilder& input,
    const AlgorithmInputGeneratorParams& params)
{
    input.numInterestsPerStakeholder = new int[params.numStakeholders];
    int totalNumInterests = 0;
    for (int stakeholder = 0; stakeholder < params.numStakeholders; ++stakeholder)
    {
        int numStakeholderObjects = chooseNumStakeholderInterests(params);
        input.numInterestsPerStakeholder[stakeholder] = numStakeholderObjects;
        totalNumInterests += numStakeholderObjects;
    }
    input.numInterests = totalNumInterests;
}

void AlgorithmInputGenerator::generateStakeholderInterestsFast(
    AlgorithmInputBuilder& input,
    const AlgorithmInputGeneratorParams& params)
{
    auto objects = std::make_unique<int[]>(input.numObjects);
    std::iota(objects.get(), objects.get() + input.numObjects, 0);

    std::uniform_int_distribution<int> stakeholderObjectCountDistribution(1, input.numObjects);

    int* pos = input.interests;

    for (int stakeholder = 0; stakeholder < params.numStakeholders; ++stakeholder)
    {
        int numStakeholderObjects = input.numInterestsPerStakeholder[stakeholder];
        input.interestsPerStakeholder[stakeholder] = pos;
        if (numStakeholderObjects > 0)
        {
            std::shuffle(objects.get(), objects.get() + input.numObjects, randomGenerator);
            std::copy(objects.get(), objects.get() + numStakeholderObjects, pos);
            pos += numStakeholderObjects;
        }
    }
}

void AlgorithmInputGenerator::generateStakeholderInterestsWithDistribution(
    AlgorithmInputBuilder& input,
    const AlgorithmInputGeneratorParams& params)
{

    std::vector<double> interestProbabilities = generateInterestProbabilities(input, params);

    int* pos = input.interests;

    for (int stakeholder = 0; stakeholder < params.numStakeholders; ++stakeholder)
    {
        int numStakeholderObjects = input.numInterestsPerStakeholder[stakeholder];
        input.interestsPerStakeholder[stakeholder] = pos;
        chooseStakeholderInterests(interestProbabilities, numStakeholderObjects, pos);
        pos += numStakeholderObjects;
    }
}

std::vector<double> AlgorithmInputGenerator::generateInterestProbabilities(
    const AlgorithmInputBuilder& input,
    const AlgorithmInputGeneratorParams& params)
{
    std::vector<double> interestProbabilities;

    for (int object = 0; object < params.numObjects; ++object)
    {

        double objectSpecificProbability;

        if (params.interestDistribution == 0)
        {
            objectSpecificProbability = 0.5;
        }
        else
        {

            // Generate probabilities based on the object index using the expontial
            // function. This creates the effect that objects with a high index are
            // assigned a higher probability.
            double in = static_cast<double>(object);
            double normalizedIn = in / params.numObjects; // To avoid in std::exp returning inf

            double lambda = params.interestDistribution;
            double rawProbability = std::exp(lambda * normalizedIn);
            double minWeight = 1.0;
            double maxWeight = std::exp(lambda);
            objectSpecificProbability = (rawProbability - minWeight) / (maxWeight - minWeight); // 0.0 to 1.0
        }

        double ratingSpecificProbability;
        double correlationFactor;

        double rating = input.ratings[object];
        if (params.interestRatingCorrelation >= 0)
        {
            ratingSpecificProbability = rating;
            correlationFactor = params.interestRatingCorrelation;
        }
        else
        {
            ratingSpecificProbability = std::clamp(1.0 - rating, 0.0, 1.0);
            correlationFactor = -params.interestRatingCorrelation;
        }
        assert(ratingSpecificProbability >= 0.0 && ratingSpecificProbability <= 1.0);
        assert(correlationFactor >= 0.0 && correlationFactor <= 1.0);

        double interpolatedProbability =
            ((1 - correlationFactor) * objectSpecificProbability) + correlationFactor * ratingSpecificProbability;

        assert(interpolatedProbability >= 0.0 && interpolatedProbability <= 1.0);
        double clampedProbability =
            std::clamp(interpolatedProbability, 1e-15, 1.0); // To avoid double inaccuracy problems in the FenwickTree
        interestProbabilities.push_back(clampedProbability);
    }

    return interestProbabilities;
}

int AlgorithmInputGenerator::chooseNumStakeholderInterests(const AlgorithmInputGeneratorParams& params)
{
    double minPercentage = params.numInterestsRange.first;
    double maxPercentage = params.numInterestsRange.second;

    assert(minPercentage <= maxPercentage);

    double delta = std::clamp(maxPercentage - minPercentage, 0.0, 1.0);

    double interestPercentage = minPercentage + delta * params.numInterestsDistribution->get(randomGenerator);

    return std::clamp(static_cast<int>(params.numObjects * interestPercentage) + 1, 1, params.numObjects);
}

void AlgorithmInputGenerator::chooseStakeholderInterests(
    const std::vector<double>& interestProbabilities,
    const int numInterests,
    int* interests)
{
    FenwickTree tree(interestProbabilities);

    for (int objectIdx = 0; objectIdx < numInterests; ++objectIdx)
    {
        double sumInterestProbabilities = tree.total();
        std::uniform_real_distribution<double> dist(0.0, sumInterestProbabilities);
        double r = dist(randomGenerator);
        size_t object = tree.indexOf(r);
        interests[objectIdx] = static_cast<int>(object);
        tree.update(object, 0.0);
    }
}
