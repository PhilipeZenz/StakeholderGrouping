#pragma once

#include <assert.h>
#include <memory>
#include <utility>

/// <summary>
/// Immutable input data for all implementations of algorithm base.
/// </summary>
struct AlgorithmInput {

    const int numObjects;
    const int numStakeholders;
    const int numInterests;

    AlgorithmInput(int numObjects,
                   int numStakeholders,
                   int numInterests,
                   double*&& ratings,
                   int*&& interests,
                   int*&& numInterestsPerStakeholder,
                   int**&& interestsPerStakeholder)
        : numObjects(numObjects)
        , numStakeholders(numStakeholders)
        , numInterests(numInterests)
        , ratings(std::exchange(ratings, nullptr))
        , interests(std::exchange(interests, nullptr))
        , numInterestPerStakeholder(std::exchange(numInterestsPerStakeholder, nullptr))
        , interestsPerStakeholder(std::exchange(interestsPerStakeholder, nullptr))
    {
    }

    AlgorithmInput(const AlgorithmInput& input) = delete;
    AlgorithmInput operator=(const AlgorithmInput& input) = delete;

    AlgorithmInput(AlgorithmInput&& other) noexcept
        : numObjects(other.numObjects)
        , numStakeholders(other.numStakeholders)
        , numInterests(other.numInterests)
        , ratings(std::exchange(other.ratings, nullptr))
        , interests(std::exchange(other.interests, nullptr))
        , numInterestPerStakeholder(std::exchange(other.numInterestPerStakeholder, nullptr))
        , interestsPerStakeholder(std::exchange(other.interestsPerStakeholder, nullptr))
    {
    }

    AlgorithmInput& operator=(AlgorithmInput&&) = delete;

    ~AlgorithmInput()
    {
        delete[] ratings;
        delete[] interests;
        delete[] numInterestPerStakeholder;
        delete[] interestsPerStakeholder; 
        // The int* in interestsPerStakeholder only point 
        // subranges of interests, therefore no delete of
        // of the int* required. 
    }

    inline double getRating(int object) const
    {
        assert(object < numObjects);
        return ratings[object];
    }

    inline const int* getInterests() const { return interests; }

    inline const int* getInterests(int stakeholder) const
    {
        assert(stakeholder < numStakeholders);
        return interestsPerStakeholder[stakeholder];
    }

    inline int getNumInterests(int stakeholder) const
    {
        assert(stakeholder < numStakeholders);
        return numInterestPerStakeholder[stakeholder];
    }

  private:
    double* ratings;
    int* interests;
    int* numInterestPerStakeholder;
    int** interestsPerStakeholder;
};
