#include "../../include/algorithm/BruteForce.h"

#include <algorithm>
#include <iostream>

#include "../util/BitSetSmart.h"

bool BruteForce::run(const AlgorithmInput& input, int* const chosenObjects)
{    
    int* stakeholders = new int[input.numStakeholders];
    for (int i = 0; i < input.numStakeholders; ++i)
    {
        stakeholders[i] = i;
    }

    bool solutionFound = false;
    double bestTotalRating = -1.0;

    // We need two buffers at all, therefore one additional
    int* additionalBuffer = new int[input.numStakeholders];

    // These two pointers are swapped whenever we find new solution candidate
    int* bestChosenObjectsBuffer = chosenObjects;
    int* currentChosenObjectsBuffer = additionalBuffer;

    do
    {
        BitSetSmart<64> chosenObjectsSet(input.numObjects);
        double totalRating = 0.0;
        bool permutationInvalid = false;

        for (int i = 0; i < input.numStakeholders; ++i)
        {
            int stakeholder = stakeholders[i];
            int numInterests = input.getNumInterests(stakeholder);
            const int* interests = input.getInterests(stakeholder);

            // Find the object with the best rating among the
            // stakeholder's interests.
            int chosenObject = -1;
            double bestRating = -1.0;
            for (int j = 0; j < numInterests; ++j)
            {
                int object = interests[j];
                if (chosenObjectsSet.contains(object))
                {
                    continue;
                }
                double rating = input.getRating(object);
                if (rating > bestRating)
                {
                    chosenObject = object;
                    bestRating = rating;
                }
            }

            if (chosenObject == -1)
            {
                // No more object remaining for this stakeholder.
                permutationInvalid = true;
                break;
            }

            currentChosenObjectsBuffer[stakeholder] = chosenObject;
            totalRating += input.getRating(chosenObject);
            chosenObjectsSet.add(chosenObject);
        }

        if (permutationInvalid)
        {
            continue;
        }

        if (totalRating > bestTotalRating)
        {
            // We found a new candidate for the best assignment.
            bestTotalRating = totalRating;
            std::swap(bestChosenObjectsBuffer, currentChosenObjectsBuffer);
            solutionFound = true;
        }

    } while (std::next_permutation(stakeholders, stakeholders + input.numStakeholders));

    if (solutionFound && chosenObjects != bestChosenObjectsBuffer)
    {
        memcpy(chosenObjects, bestChosenObjectsBuffer, input.numStakeholders * sizeof(int));
    }

    delete[] stakeholders;
    delete[] additionalBuffer;

    return solutionFound;
}