#pragma once

#include <assert.h>
#include <optional>
#include <vector>

#include "../../src/util/BitSetDynamic.h"
#include "../../src/util/BitSetSmart.h"
#include "../../src/util/BitSetStatic.h"
#include "../../src/util/StagedVector.h"
#include "../base/AlgorithmAssertion.h"
#include "../base/AlgorithmBase.h"

/// <summary>
/// The BitSet implementation to choose for internal storage of objects in
/// stakeholder groups. Because the number of objects within a stakeholder
/// group cannot exceed the total number of stakeholders, this can be set
/// to the same type as StakeholderSet (see below.)
/// </summary>
using ObjectSet = BitSetStatic<128>;

/// <summary>
/// The BitSet implementation to choose for internal storage of stakeholders.
/// </summary>
using StakeholderSet = BitSetStatic<128>;

class StakeholderGrouping : public AlgorithmBase
{
  public:
    bool run(const AlgorithmInput& input, int* const chosenObjects) override;
    const char* name() override { return "StakeholderGrouping"; }
    AlgorithmEnum algorithmEnum() override { return AlgorithmEnum::SG; }

    /// <summary>
    /// For peformance reasons, a group stores the number of
    /// objects and stakeholders in additional fields, because
    /// the size of the BitSet is heavy to calculate.
    /// </summary>
    struct Group
    {

        int numObjects;
        int numStakeholders;
        ObjectSet objects;
        StakeholderSet stakeholders;

        Group(int numObjects, int numStakeholders, ObjectSet&& objects, StakeholderSet&& stakeholders)
            : numObjects(numObjects)
            , numStakeholders(numStakeholders)
            , objects(std::move(objects))
            , stakeholders(std::move(stakeholders))
        {
            ALGORITHM_ASSERT(
                numObjects == this->objects.size(), "numObjects did not match number of objects in group.");
            ALGORITHM_ASSERT(
                numStakeholders == this->stakeholders.size(),
                "numStakeholders did not match number of stakeholders in group.");
        }

        Group(Group&& other) noexcept
            : numObjects(other.numObjects)
            , numStakeholders(other.numStakeholders)
            , objects(std::move(other.objects))
            , stakeholders(std::move(other.stakeholders))
        {
        }

        Group(const Group&) = delete;
        Group& operator=(const Group&) = delete;
        Group& operator=(Group&&) noexcept = default;

        bool isComplete() const { return numObjects >= numStakeholders; }
    };

  private:
    bool processObjects(
        const AlgorithmInput& input,
        int* objects,
        const int numObjects,
        const int numRelevantObjects,
        const int newObjectsOffset,
        StakeholderSet& stakeholders,
        StakeholderSet* stakeholderInterestsByObject,
        StagedVector<Group>* incompleteGroups,
        int* chosenObjects IFDEBUG(, int recursionDepth));
    bool findValidGroup(
        const int* const objects,
        const int numObjects,
        const StakeholderSet& stakeholders,
        StakeholderSet* stakeholderInterestsByObject,
        StagedVector<Group>* incompleteGroups,
        const int numAvailableObjects,
        std::optional<Group>& group);
};
