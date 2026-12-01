#include "StakeholderGroupingOut.h"

#include <iomanip>

namespace StakeholderGroupingOut
{

void discardObject(std::ostream& outStream, int object, int recursionDepth)
{
    outStream << std::string(recursionDepth * 8, ' ') << "No (more) stakeholder interested:\n";
    outStream << std::string(recursionDepth * 8, ' ') << object << "\n\n";
}

void processedObjects(std::ostream& outStream, const int* const objects, const int numObjects, int recursionDepth)
{
    outStream << std::string(recursionDepth * 8, ' ');
    outStream << "Object(s) to process:\n";
    outStream << std::string(recursionDepth * 8, ' ');
    for (int i = 0; i < numObjects; ++i)
    {
        outStream << objects[i] << " ";
    }
    outStream << "\n\n";
}

void searchingGroup(
    std::ostream& outStream,
    const AlgorithmInput& input,
    const int* const objects,
    const int numObjects,
    StakeholderSet stakeholders,
    int recursionDepth)
{
    outStream << std::string(recursionDepth * 8, ' ') << "Searching group ... ";
    outStream << "   (new object was added)";
    outStream << "\n";

    int numStakeholders = stakeholders.size();
    int* stakeholdersArray = new int[numStakeholders];
    stakeholders.all(stakeholdersArray, numStakeholders);

    for (int i = 0; i < numStakeholders; ++i)
    {
        int stakeholder = stakeholdersArray[i];
        outStream << std::string(recursionDepth * 8, ' ') << stakeholder << " => ";
        for (int j = 0; j < numObjects; ++j)
        {
            int object = objects[j];
            if (object == -1)
            {
                continue;
            }
            int stakeholderInterested = false;
            for (int k = 0; k < input.getNumInterests(stakeholder); ++k)
            {
                int stakeholderObject = input.getInterests(stakeholder)[k];
                if (stakeholderObject == object)
                {
                    // Stakeholder is interested in this object
                    stakeholderInterested = true;
                    break;
                }
            }
            if (stakeholderInterested)
            {
                outStream << object;
            }
            else
            {
                outStream << " ";
            }
            outStream << " ";
        }
        outStream << '\n';
    }
    outStream << '\n';

    delete[] stakeholdersArray;
}

void noGroupFound(std::ostream& outStream, int numObjectsRemaining, int recursionDepth)
{
    outStream << std::string(recursionDepth * 8, ' ') << "No group found!";
    outStream << std::string(8, ' ') << "(" << numObjectsRemaining << " objects remaining)\n\n";
}

void groupFound(
    std::ostream& outStream,
    const AlgorithmInput& input,
    const int* const objects,
    const int numObjects,
    const StakeholderGrouping::Group& group,
    int recursionDepth)
{
    outStream << std::string(recursionDepth * 8, ' ') << "Group found:";
    outStream << "\n";

    int numStakeholders = group.stakeholders.size();
    int* stakeholders = new int[numStakeholders];
    group.stakeholders.all(stakeholders, numStakeholders);

    for (int i = 0; i < numStakeholders; ++i)
    {
        int stakeholder = stakeholders[i];
        outStream << std::string(recursionDepth * 8, ' ') << stakeholder << " => ";
        for (int j = 0; j < numObjects; ++j)
        {
            int object = objects[j];
            int stakeholderInterested = false;
            for (int k = 0; k < input.getNumInterests(stakeholder); ++k)
            {
                int stakeholderObject = input.getInterests(stakeholder)[k];
                if (stakeholderObject == object)
                {
                    // Stakeholder is interested in this object
                    stakeholderInterested = true;
                    break;
                }
            }
            if (stakeholderInterested)
            {
                outStream << object;
            }
            else
            {
                outStream << " ";
            }
            outStream << " ";
        }
        outStream << '\n';
    }
    outStream << '\n';

    delete[] stakeholders;
}

void chooseObject(
    std::ostream& outStream,
    int object,
    int stakeholder,
    int numStakeholdersRemaining,
    int recursionDepth)
{
    outStream << std::string(recursionDepth * 8, ' ') << "Choose:\n";
    outStream << std::string(recursionDepth * 8, ' ') << stakeholder << " => " << object;
    outStream << std::string(17, ' ') << "(" << numStakeholdersRemaining << " stakeholders remaining)\n\n";
}

void beginRecursion(std::ostream& outStream, const char * message, int recursionDepth)
{
    outStream << std::string(recursionDepth * 8, ' ') << "======> (" << message << ")\n\n";
}

void endRecursion(std::ostream& outStream, int numStakeholdersRemaining, int recursionDepth)
{
    outStream << std::string(recursionDepth * 8, ' ') << "<=====\n";
    outStream << std::string(recursionDepth * 8, ' ') << std::string(23, ' ') << "(" << numStakeholdersRemaining
              << " stakeholders remaining)\n\n";
}
}; // namespace StakeholderGroupingOut
