#include "../../include/algorithm/StakeholderGrouping.h"

#include <algorithm>
#include <iostream>

#include "../../include/base/AlgorithmAssertion.h"
#include "../output/StakeholderGroupingOut.h"
#include "../util/StagedVector.h"

bool StakeholderGrouping::run(const AlgorithmInput& input, int* const chosenObjects)
{

#if defined(_DEBUG) || !defined(NDEBUG)
    for (int stakeholder = 0; stakeholder < input.numStakeholders; ++stakeholder)
    {
        chosenObjects[stakeholder] = -1;
    }
#endif

    int* objects = new int[input.numObjects];

    StakeholderSet stakeholders(input.numStakeholders);

    StakeholderSet* stakeholderInterestsByObject =
        static_cast<StakeholderSet*>(::operator new[](sizeof(StakeholderSet) * input.numObjects));
    for (int object = 0; object < input.numObjects; ++object)
    {
        objects[object] = object;
        ::new (&stakeholderInterestsByObject[object]) StakeholderSet(input.numStakeholders);
    }

    for (int stakeholder = 0; stakeholder < input.numStakeholders; ++stakeholder)
    {
        stakeholders.add(stakeholder);
        int numInterests = input.getNumInterests(stakeholder);
        for (int idx = 0; idx < numInterests; ++idx)
        {
            int interestingObject = input.getInterests(stakeholder)[idx];
            stakeholderInterestsByObject[interestingObject].add(stakeholder);
        }
    }

    // Sort objects descending by rating. Objects with the highest rating
    // are looked at first.
    std::sort(objects, objects + input.numObjects, [&input](int objectA, int objectB) {
        return input.getRating(objectA) > input.getRating(objectB);
    });

    // This container is actually only required in
    // findValidGroups(). We create it here once and
    // reuse it though for performance reasons.
    //
    // Incomplete groups never have only one stakeholder,
    // therefore we need one less than the maximum number
    // of stakeholders.
    StagedVector<Group>* incompleteGroups = new StagedVector<Group>[input.numStakeholders - 1]();

    bool result = processObjects(
        input,
        objects,
        input.numObjects,
        0,
        0,
        stakeholders,
        stakeholderInterestsByObject,
        incompleteGroups,
        chosenObjects IFDEBUG(, 0));

    delete[] incompleteGroups;
    for (int object = 0; object < input.numObjects; ++object)
    {
        stakeholderInterestsByObject[object].~StakeholderSet();
    }
    ::operator delete[](stakeholderInterestsByObject);
    delete[] objects;

    return result;
}

bool StakeholderGrouping::processObjects(
    const AlgorithmInput& input,
    int* objects,
    const int numObjects,
    const int numRelevantObjects,
    const int newObjectsOffset,
    StakeholderSet& stakeholders,
    StakeholderSet* stakeholderInterestsByObject,
    StagedVector<Group>* incompleteGroups,
    int* chosenObjects IFDEBUG(, int recursionDepth))
{
    OUTPUT(StakeholderGroupingOut::processedObjects, objects, numObjects, IFDEBUG(recursionDepth) IFRELEASE(0));

    int numAvailableObjects = 0;
    int numChosenObjects = 0;

    for (int idx = 0; idx < numObjects; ++idx)
    {
        if (idx == numRelevantObjects)
        {
            if (newObjectsOffset >= numObjects)
            {
                break;
            }
            idx = newObjectsOffset;
        }

        int object = objects[idx];

        ALGORITHM_ASSERT(object != -1, "Access to object in void area!");
        ALGORITHM_ASSERT(object > -1 && object < input.numObjects, "Invalid object id!");

        if (idx != numAvailableObjects)
        {
            objects[numAvailableObjects] = object;
        }

        StakeholderSet& interestedStakeholders = stakeholderInterestsByObject[object];
        interestedStakeholders.intersect(stakeholders);
        if (idx >= newObjectsOffset)
        {
            int numInterestedStakeholders = interestedStakeholders.size();
            if (numInterestedStakeholders == 0)
            {
                // No (more) stakeholder is interested in this object.
                OUTPUT(StakeholderGroupingOut::discardObject, object, IFDEBUG(recursionDepth) IFRELEASE(0));
#if defined(_DEBUG) || !defined(NDEBUG)
                objects[idx] = -1;
#endif
                continue;
            }
        }
#if defined(_DEBUG) || !defined(NDEBUG)
        else
        {
            ALGORITHM_ASSERT(
                interestedStakeholders.size() > 0, "All stakeholders lost interest in already regared object!");
        }
#endif
        ++numAvailableObjects;

        // Search repeatedly for stakeholder groups with among
        // the available objects until no more group is found.
        // Then, add the next object. Because objects are sorted
        // by rating, by adding them one after each other, we
        // can be sure that the first solution we find is already
        // the best solution.
        // The qualities of a stakeholder group outlined in the
        // README.md of this repository ensure that each only
        // distributions of objects are regarded where each
        // stakeholder can get an object.

        std::optional<Group> group;

        OUTPUT(
            StakeholderGroupingOut::searchingGroup,
            input,
            objects,
            numAvailableObjects,
            stakeholders,
            IFDEBUG(recursionDepth) IFRELEASE(0));

        if (!findValidGroup(
                objects,
                numAvailableObjects,
                stakeholders,
                stakeholderInterestsByObject,
                incompleteGroups,
                numAvailableObjects,
                group))
        {
            OUTPUT(StakeholderGroupingOut::noGroupFound, numObjects - idx - 1, IFDEBUG(recursionDepth) IFRELEASE(0));
            continue;
        }

        int* startPtr = objects;
        std::partition(objects, objects + numAvailableObjects, [&group, &startPtr](int& object) {
            int index = static_cast<int>(&object - startPtr);
            return group->objects.contains(index); // The bit set contains object positions in the array, not ids
        });

        OUTPUT(
            StakeholderGroupingOut::groupFound,
            input,
            objects,
            group->numObjects,
            *group,
            IFDEBUG(recursionDepth) IFRELEASE(0));

        // Assign one object to one stakeholder within the group.
        int objectToChoose = objects[0];
        int stakeholderToChoose = stakeholderInterestsByObject[objectToChoose].first();

        ALGORITHM_ASSERT(
            stakeholderToChoose != -1, "The group contains an object in which no stakeholder is interested!");
        ALGORITHM_ASSERT(
            chosenObjects[stakeholderToChoose] == -1,
            "The object " + std::to_string(objectToChoose) + " was attempted to choose twice!");

        chosenObjects[stakeholderToChoose] = objectToChoose;
        ++numChosenObjects;

        OUTPUT(
            StakeholderGroupingOut::chooseObject,
            objectToChoose,
            stakeholderToChoose,
            stakeholders.size() + group->numStakeholders - 1,
            IFDEBUG(recursionDepth) IFRELEASE(0));

        stakeholders.remove(group->stakeholders);
        int numStakeholders = stakeholders.size();
        if (numStakeholders > 0)
        {
            OUTPUT(StakeholderGroupingOut::beginRecursion, "remaining objects", IFDEBUG(recursionDepth) IFRELEASE(0));
            bool result = processObjects(
                input,
                objects + group->numObjects,
                numObjects - group->numObjects,
                std::max(numAvailableObjects, numRelevantObjects) - group->numObjects,
                std::max(idx + 1, newObjectsOffset) - group->numObjects,
                stakeholders,
                stakeholderInterestsByObject,
                incompleteGroups,
                chosenObjects IFDEBUG(, recursionDepth + 1));
            OUTPUT(StakeholderGroupingOut::endRecursion, stakeholders.size(), IFDEBUG(recursionDepth) IFRELEASE(0));

            if (!result)
            {
                // Fast return for no solution

                return false;
            }
        }

        if (group->numStakeholders > 1)
        {
            // Find objects for the other stakeholders in the group
            // by calling the Stakeholder Grouping algorithm recursively.
            OUTPUT(StakeholderGroupingOut::beginRecursion, "group", IFDEBUG(recursionDepth) IFRELEASE(0));
            group->stakeholders.remove(stakeholderToChoose);
            bool result = processObjects(
                input,
                objects + 1,
                group->numObjects - 1,
                0,
                0,
                group->stakeholders,
                stakeholderInterestsByObject,
                incompleteGroups,
                chosenObjects IFDEBUG(, recursionDepth + 1));
            OUTPUT(StakeholderGroupingOut::endRecursion, stakeholders.size(), IFDEBUG(recursionDepth) IFRELEASE(0));
            ALGORITHM_ASSERT(result, "Not all stakeholders in a stakeholder group received an object.");
        }

        return true;
    }

    // After looking at all objects, still not all stakeholders have
    // gotten an object. There is no solution to the problem.
    return false;
}

bool StakeholderGrouping::findValidGroup(
    const int* const objects,
    const int numObjects,
    const StakeholderSet& stakeholders,
    StakeholderSet* stakeholderInterestsByObject,
    StagedVector<Group>* incompleteGroups,
    const int numAvailableObjects,
    std::optional<Group>& group)
{

    const int numStakeholders = stakeholders.size();

    ALGORITHM_ASSERT(numObjects <= numStakeholders, "findValidGroup() was called with more objects than stakeholders!");

    for (int i = 0; i < numStakeholders - 1; ++i)
    {
        incompleteGroups[i].clear();
    }

    int numRemainingObjects = numAvailableObjects;

    for (int objectIdx = numObjects - 1; objectIdx >= 0; --objectIdx)
    {
        int object = objects[objectIdx];

        ALGORITHM_ASSERT(object != -1, "Found object from void area!");

        StakeholderSet& interestedStakeholders = stakeholderInterestsByObject[object];

        int numInterestedStakeholders = interestedStakeholders.size();
        ALGORITHM_ASSERT(
            numInterestedStakeholders > 0, "Attempting to find stakeholder group among objects without interests!");
        if (numInterestedStakeholders > numAvailableObjects)
        {
            continue;
        }

        if (objectIdx == numObjects - 1)
        {
            ObjectSet initialObjects(numStakeholders);
            initialObjects.add(objectIdx);

            // All stakeholders interested in the object are part of the group.
            StakeholderSet initialStakeholders(interestedStakeholders);

            Group initial(1, numInterestedStakeholders, std::move(initialObjects), std ::move(initialStakeholders));

            if (initial.isComplete())
            {
                group.emplace(std::move(initial));

                return true;
            }
            else
            {
                incompleteGroups[initial.numStakeholders - 2].push_back(std::move(initial));
            }
        }

        for (int idx = 0; idx < numStakeholders - 1; ++idx)
        {

            int incompleteNumStakeholders = idx + 2;

            for (size_t i = 0; i < incompleteGroups[idx].size(); ++i)
            {
                Group& incomplete = incompleteGroups[idx][i];
                ALGORITHM_ASSERT(incomplete.numStakeholders == incompleteNumStakeholders, "badly placed group!");
                ALGORITHM_ASSERT(incomplete.numObjects < incomplete.numStakeholders, "group is already complete!");

                if (incompleteNumStakeholders > incomplete.numObjects + numRemainingObjects)
                {
                    // The currently incomplete group can never
                    // be completed, so we just can ignore it.
                    incompleteGroups[idx].remove(i);
                    continue;
                }

                // With sizeAfterAdd, we can calculate the size of the combined BitSet without
                // actually creating a new object. Faster, because we do not create the object
                // before we know that we really need it.
                int expandedNumStakeholders = incomplete.stakeholders.sizeAfterAdd(interestedStakeholders);

                if (expandedNumStakeholders > incomplete.numObjects + numRemainingObjects)
                {
                    // The potential expanded group can never
                    // be completed, so we just can ignore it.
                    if (incompleteNumStakeholders > incomplete.numObjects + numRemainingObjects - 1)
                    {
                        incompleteGroups[idx].remove(i);
                    }
                    continue;
                }

                ObjectSet expandedObjects(incomplete.objects);
                expandedObjects.add(objectIdx);

                StakeholderSet expandedStakeholders(incomplete.stakeholders);
                expandedStakeholders.add(interestedStakeholders);

                Group expanded(
                    incomplete.numObjects + 1,
                    expandedNumStakeholders,
                    std::move(expandedObjects),
                    std::move(expandedStakeholders));

                if (expanded.isComplete())
                {
                    group.emplace(std::move(expanded));

                    return true;
                }
                else
                {
                    if (incompleteNumStakeholders == expandedNumStakeholders)
                    {
                        incompleteGroups[idx].remove(i);
                    }
                    incompleteGroups[expandedNumStakeholders - 2].push_back(std::move(expanded));
                }
            }

            // No more changes are expected here because all
            // groups now will have more stakeholders.
            incompleteGroups[idx].commit();
        }

        --numRemainingObjects;
    }

    return false;
}
