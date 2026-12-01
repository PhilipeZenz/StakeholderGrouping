#include "../../include/algorithm/MatroidGreedy.h"

#include <algorithm>
#include <numeric>
#include <vector>

bool MatroidGreedy::run(const AlgorithmInput& input, int* const chosenObjects)
{
    std::fill_n(chosenObjects, input.numStakeholders, -1);

    // Invert the interests: for each object, the stakeholders interested in it
    int* stakeholdersPerObjectOffsets = new int[input.numObjects + 1];
    std::fill_n(stakeholdersPerObjectOffsets, input.numObjects + 1, 0);
    for (int stakeholder = 0; stakeholder < input.numStakeholders; ++stakeholder)
    {
        const int* interests = input.getInterests(stakeholder);
        for (int i = 0; i < input.getNumInterests(stakeholder); ++i)
        {
            ++stakeholdersPerObjectOffsets[interests[i] + 1];
        }
    }
    std::partial_sum(
        &stakeholdersPerObjectOffsets[0],
        &stakeholdersPerObjectOffsets[input.numObjects + 1],
        &stakeholdersPerObjectOffsets[0]);

    int* stakeholdersPerObject = new int[stakeholdersPerObjectOffsets[input.numObjects]];
    int* fillPosition = new int[input.numObjects];
    std::copy(&stakeholdersPerObjectOffsets[0], &stakeholdersPerObjectOffsets[input.numObjects], fillPosition);
    for (int stakeholder = 0; stakeholder < input.numStakeholders; ++stakeholder)
    {
        const int* interests = input.getInterests(stakeholder);
        for (int i = 0; i < input.getNumInterests(stakeholder); ++i)
        {
            stakeholdersPerObject[fillPosition[interests[i]]++] = stakeholder;
        }
    }
    delete[] fillPosition;

    int* objects = new int[input.numObjects];
    for (int object = 0; object < input.numObjects; ++object)
    {
        objects[object] = object;
    }

    std::sort(&objects[0], &objects[input.numObjects], [&input](int a, int b) {
        double ratingA = input.getRating(a);
        double ratingB = input.getRating(b);
        return ratingA != ratingB ? ratingA > ratingB : a < b;
    });

    int numChosenObjects = 0;
    BitSetDynamic visited(input.numStakeholders);
    for (int i = 0; i < input.numObjects; ++i)
    {
        int object = objects[i];
        if (numChosenObjects == input.numStakeholders)
        {
            break;
        }
        visited.clear();
        if (augment(object, stakeholdersPerObjectOffsets, stakeholdersPerObject, visited, chosenObjects))
        {
            ++numChosenObjects;
        }
    }

    delete[] stakeholdersPerObjectOffsets;
    delete[] stakeholdersPerObject;
    delete[] objects;

    return numChosenObjects == input.numStakeholders;
}

bool MatroidGreedy::augment(
    int object,
    const int* stakeholdersPerObjectOffsets,
    const int* stakeholdersPerObject,
    BitSetDynamic& visited,
    int* const chosenObjects)
{
    const int* begin = stakeholdersPerObject + stakeholdersPerObjectOffsets[object];
    const int* end = stakeholdersPerObject + stakeholdersPerObjectOffsets[object + 1];

    // First, look for a stakeholder who has no object yet.
    for (const int* it = begin; it != end; ++it)
    {
        if (chosenObjects[*it] == -1)
        {
            chosenObjects[*it] = object;
            return true;
        }
    }

    // Otherwise, try to move the object of an interested stakeholder
    // to another stakeholder.
    for (const int* it = begin; it != end; ++it)
    {
        int stakeholder = *it;
        if (visited.contains(stakeholder))
        {
            continue;
        }
        visited.add(stakeholder);

        if (augment(
                chosenObjects[stakeholder],
                stakeholdersPerObjectOffsets,
                stakeholdersPerObject,
                visited,
                chosenObjects))
        {
            chosenObjects[stakeholder] = object;
            return true;
        }
    }

    return false;
}
