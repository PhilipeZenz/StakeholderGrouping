#pragma once

#include <ostream>

#include "../../include/algorithm/StakeholderGrouping.h"
#include "../../include/base/AlgorithmInput.h"

namespace StakeholderGroupingOut
{
void discardObject(std::ostream& outStream, int object, int recursionDepth);
void processedObjects(std::ostream& outStream, const int* const objects, const int numObjects, int recursionDepth);
void searchingGroup(std::ostream& outStream,
                    const AlgorithmInput& input,
                    const int* const objects,
                    const int numObjects,
                    StakeholderSet stakeholders,
                    int recursionDepth);
void noGroupFound(std::ostream& outStream, int numObjectsRemaining, int recursionDepth);
void groupFound(std::ostream& outStream,
                const AlgorithmInput& input,
                const int* const objects,
                const int numObjects,
                const StakeholderGrouping::Group& group,
                int recursionDepth);
void chooseObject(std::ostream& outStream,
                  int object,
                  int stakeholder,
                  int numRemainingStakeholders,
                  int recursionDepth);
void beginRecursion(std::ostream& outStream, const char* message, int recursionDepth);
void endRecursion(std::ostream& outStream, int numStakeholdersRemaining, int recursionDepth);
}; // namespace StakeholderGroupingOut
