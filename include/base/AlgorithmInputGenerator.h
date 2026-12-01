#pragma once

#include <optional>

#include "AlgorithmInput.h"
#include "AlgorithmInputGeneratorOptions.h"
#include "AlgorithmInputGeneratorParams.h"

class AlgorithmInputGenerator
{
  public:
    /// <summary>
    /// The maximum seed that can be used for the AlgorithmInputGenerator.
    /// The maximum seed is equal to the number of different AlgorithmInput
    /// values that the generator can generate.
    /// </summary>
    const unsigned int maxSeed;

    /// <summary>
    /// Creates a new AlgorithmInputGenerator.
    /// </summary>
    /// <param name="options">Defines options for generation of AlgorithmInput.</param>
    AlgorithmInputGenerator(const AlgorithmInputGeneratorOptions& options)
        : maxSeed(static_cast<unsigned int>(
              options.possibleNumObjects.size() * options.possibleNumStakeholders.size() *
              options.ratingDistributions.size() * options.ratingQuantizations.size() *
              options.numInterestsRanges.size() * options.numInterestsDistributions.size() *
              options.interestDistributions.size() * options.interestRatingCorrelations.size() * options.numIterations))
        , options(options)
    {
    }

    /// <summary>
    /// Generates an AlgorithmInput using the provided seed.
    /// </summary>
    /// <param name="seed">Shall not exceed maxSeed.</param>
    /// <param name="input">Reference to fill with the generated input.</param>
    /// <param name="params">Reference to fill with the params used for generation.</param>
    AlgorithmInput getInput(unsigned int seed, AlgorithmInputGeneratorParams& params);

    /// <summary>
    /// Generates the next AlgorithmInput using the autoincremented internal seed.
    /// </summary>
    /// <param name="input">Reference to fill with the generated input.</param>
    /// <param name="params">Reference to fill with the params used for generation.</param>
    /// <returns>Whether a new input was generated.</returns>
    std::optional<AlgorithmInput> nextInput(AlgorithmInputGeneratorParams& params);

    /// <summary>
    /// Resets the internal seed. After this has been called, nextInput() will
    /// start form the first AlgorithmInput again.
    /// </summary>
    void reset(unsigned int startSeed = 0) { currentSeed = startSeed; }

  private:
    struct AlgorithmInputBuilder
    {
        int numObjects;
        int numStakeholders;
        int numInterests;
        double* ratings;
        int* interests;
        int* numInterestsPerStakeholder;
        int** interestsPerStakeholder;
    };

    /// <summary>
    /// Options to create AlgorithmInputGeneratorParams from a seed.
    /// </summary>
    const AlgorithmInputGeneratorOptions& options;

    /// <summary>
    /// Random number generator.
    /// </summary>
    std::mt19937 randomGenerator;

    /// <summary>
    /// The current internal seed used by nextInput().
    /// </summary>
    unsigned int currentSeed = 0;

    /// <summary>
    /// Chooses params for the AlgorithmInput generation using the provided seed.
    /// </summary>
    /// <param name="seed"></param>
    /// <returns></returns>
    const AlgorithmInputGeneratorParams getParams(unsigned int seed);

    /// <summary>
    /// Generates AlgorithmInput using the provided params.
    /// </summary>
    /// <param name="params"></param>
    /// <returns></returns>
    AlgorithmInput generateInput(const AlgorithmInputGeneratorParams& params);

    /// <summary>
    /// Generates the ratings for the objects.
    /// </summary>
    /// <param name="input"></param>
    /// <param name="params"></param>
    void generateObjectRatings(AlgorithmInputBuilder& input, const AlgorithmInputGeneratorParams& params);

    /// <summary>
    /// Generates the stakeholder interests, i.e. which stakeholders are interested
    /// in which objects.
    /// </summary>
    /// <param name="input"></param>
    /// <param name="params"></param>
    void generateStakeholderInterests(AlgorithmInputBuilder& input, const AlgorithmInputGeneratorParams& params);

    void generateNumInterests(AlgorithmInputBuilder& input, const AlgorithmInputGeneratorParams& params);

    /// <summary>
    /// Uses a fast method to generate equally distributed stakeholder interests.
    /// This method works only if params.interestDistribution and
    /// params.interestRatingCorrelation are both 0.
    /// </summary>
    /// <param name="input"></param>
    /// <param name="params"></param>
    void generateStakeholderInterestsFast(AlgorithmInputBuilder& input, const AlgorithmInputGeneratorParams& params);

    /// <summary>
    /// Generates stakeholder interests where some objects are more interesting
    /// than other ones, i.e. where not both params.interestDistribution and
    /// params.interestRatingCorrelation are 0.
    /// </summary>
    /// <param name="input"></param>
    /// <param name="params"></param>
    void generateStakeholderInterestsWithDistribution(
        AlgorithmInputBuilder& input,
        const AlgorithmInputGeneratorParams& params);

    /// <summary>
    /// Generates interest probabilities, i.e. how likely a stakeholder is interested
    /// in a certain object, taking into account the settings in the params.
    /// </summary>
    /// <param name="input">Object ratings are read from this reference.</param>
    /// <param name="params"></param>
    /// <returns></returns>
    std::vector<double>
    generateInterestProbabilities(const AlgorithmInputBuilder& input, const AlgorithmInputGeneratorParams& params);

    /// <summary>
    /// Randomly chooses in how many objects a stakeholder is interested, taking
    /// into account the settings in the params.
    /// </summary>
    /// <param name="params"></param>
    /// <returns></returns>
    int chooseNumStakeholderInterests(const AlgorithmInputGeneratorParams& params);

    /// <summary>
    /// For a single stakeholder, chooses the objects in that the stakeholder is
    /// interested taking into account the interest probabilities for each object.
    /// </summary>
    /// <param name="interestProbabilities">Obtained by generateInterestProbabilities().</param>
    /// <param name="numInterests">Obtained by chooseNumStakeholderInterests().</param>
    /// <param name="interests">Where to write the chosen objecst.</param>
    void chooseStakeholderInterests(
        const std::vector<double>& interestProbabilities,
        const int numInterests,
        int* interests);
};
