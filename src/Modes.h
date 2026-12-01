#pragma once

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string_view>
#include <vector>

#include "Tests.h"
#include "output/CoreOut.h"

namespace Modes
{

struct Mode
{
    std::string_view shortName;
    std::string_view longName;
    std::string_view description;
    void (*execute)();
};

inline const std::vector<Mode>& get()
{
    static const std::vector<Mode> modes = {
#if defined(_DEBUG) || !defined(NDEBUG)
        {"d",
         "debug",
         "Debug stakeholder grouping and go step by step though the algorithm",
         []() { Tests::debugTest.run(); }},
        {"t",
         "traces",
         "Generate traces of the execution of stakeholder grouping in traces/examples",
         []() { Tests::traceTest.run(); }},
#endif
        {"v",
         "validate",
         "Validates all algorithms against each other (without BruteForce)",
         []() { Tests::validationTestStandard.run(); }},
        {"vs",
         "validate-small",
         "Validates all algorithms against each other (with BruteForce but only with up to 5 stakeholders)",
         []() { Tests::validationTestSmall.run(); }},
        {"ve",
         "validate-exhaustive",
         "Exhaustively validates all algorithms against each other (without BruteForce). This may take a very long "
         "time!",
         []() { Tests::validationTestExhaustive.run(); }},
        {"pq", "performance-quick", "Run quick performance tests", []() { Tests::performanceTestQuick.run(); }},
        {"pqbf",
         "performance-quick-brute-force",
         "Run quick performance tests only for Brute Force",
         []() { Tests::performanceTestQuickBruteForce.run(); }},
        {"pqha",
         "performance-quick-hungarian-algorithm",
         "Run quick performance tests only for the Hungarian Algorithm",
         []() { Tests::performanceTestQuickHungarianAlgorithm.run(); }},
        {"pqssp",
         "performance-quick-shortest-successive-path",
         "Run quick performance tests only for the Shortest Successive Path algorithm",
         []() { Tests::performanceTestQuickShortestSuccessivePath.run(); }},
        {"pqsg",
         "performance-quick-stakeholder-grouping",
         "Run quick performance tests only for Stakeholder Grouping",
         []() { Tests::performanceTestQuickStakeholderGrouping.run(); }},
        {"pqmg",
         "performance-quick-matroid-greedy",
         "Run quick performance tests only for the Matroid Greedy algorithm",
         []() { Tests::performanceTestQuickMatroidGreedy.run(); }},
        {"pe",
         "performance-exhaustive",
         "Runs exhausive performance tests with randomized data",
         []() {
             // Kernel warmup
             Tests::validationTestStandard.run();

             Tests::performanceTestExhaustive.run();
         }},
        {"pro",
         "performance-rising-objects",
         "Run performance tests with rising number of objects at fixed number of stakeholders",
         []() {
             // Kernel warmup
             Tests::validationTestStandard.run();

             Tests::performanceTestRisingObjects5Stakeholders.run();
             Tests::performanceTestRisingObjects15Stakeholders.run();
             Tests::performanceTestRisingObjects50Stakeholders.run();
         }},
        {"prs",
         "performance-rising-stakeholders",
         "Run performance tests with rising number of stakeholders at fixed number of objects",
         []() {
             // Kernel warmup
             Tests::validationTestStandard.run();

             Tests::performanceTestRisingStakeholders10Objects.run();
             Tests::performanceTestRisingStakeholders50Objects.run();
             Tests::performanceTestRisingStakeholders1500Objects.run();
         }},
        {"pci",
         "performance-changing-interests",
         "Run performance tests with changing distributions of interests",
         []() {
             // Kernel warmup
             Tests::validationTestStandard.run();

             Tests::performanceTestRisingInterests.run();
             Tests::performanceTestChangingInterestDistributions.run();
         }}};

    return modes;
}

void print()
{
    for (const Mode& mode : get())
    {
        std::cout << std::left << std::setw(6) << mode.shortName;
        std::cout << mode.longName;
        std::cout << "\n";
        CoreOut::wrappedText(std::cout, mode.description, 80, 6);
    }
};

void run(const char* input)
{
    for (const Mode& mode : get())
    {
        if (input == mode.shortName || input == mode.longName)
        {
            mode.execute();
            return;
        }
    }

    std::cout << "Unknown mode: " << input << '\n';
}

} // namespace Modes
