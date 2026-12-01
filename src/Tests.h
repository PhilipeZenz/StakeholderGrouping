#pragma once

#include <memory>
#include <unordered_map>

#include "../include/algorithm/BruteForce.h"
#include "../include/algorithm/HungarianAlgorithm.h"
#include "../include/algorithm/MatroidGreedy.h"
#include "../include/algorithm/ShortestSuccessivePath.h"
#include "../include/algorithm/StakeholderGrouping.h"
#include "../include/base/AlgorithmEnum.h"
#include "../include/base/AlgorithmInput.h"
#include "../include/base/AlgorithmInputGenerator.h"
#include "../include/base/AlgorithmInputGeneratorOptions.h"
#include "../include/presets/Debug.h"
#include "../include/presets/Performance.h"
#include "../include/presets/Validation.h"
#include "../include/test/DebugTest.h"
#include "../include/test/PerformanceTest.h"
#include "../include/test/TraceTest.h"
#include "../include/test/ValidationTest.h"

namespace Tests
{

// ----- DEBUGGING -----

inline DebugTest debugTest(Presets::Debug::examples(), AlgorithmEnum::SG, true);

inline TraceTest traceTest(Presets::Debug::examples(), AlgorithmEnum::SG, "examples");

// ----- VALIDATION -----

inline ValidationTest validationTestSmall(Presets::Validation::small(), AlgorithmEnum::All);

inline ValidationTest validationTestStandard(
    Presets::Validation::standard(),
    AlgorithmEnum::HA | AlgorithmEnum::SSP | AlgorithmEnum::SG | AlgorithmEnum::MG);

inline ValidationTest validationTestExhaustive(
    Presets::Validation::exhaustive(),
    AlgorithmEnum::HA | AlgorithmEnum::SSP | AlgorithmEnum::SG | AlgorithmEnum::MG,
    0);

// ----- PERFORMANCE -----

// If the number of objects exceeds the given value, the algorithm
// is skipped in the performance test.
inline std::unordered_map<AlgorithmEnum, int> numObjectCaps = []() {
    std::unordered_map<AlgorithmEnum, int> caps;
    caps[AlgorithmEnum::BF] = 1 << 21;
    caps[AlgorithmEnum::HA] = 1 << 21;
    caps[AlgorithmEnum::SSP] = 1 << 20;
    caps[AlgorithmEnum::SG] = 1 << 21;
    caps[AlgorithmEnum::MG] = 1 << 21;
    return caps;
}();

// If the number of stakeholders exceeds the given value, the algorithm
// is skipped in the performance test.
inline std::unordered_map<AlgorithmEnum, int> numStakeholderCaps = []() {
    std::unordered_map<AlgorithmEnum, int> caps;
    caps[AlgorithmEnum::BF] = 9;
    caps[AlgorithmEnum::HA] = 500;
    caps[AlgorithmEnum::SSP] = 500;
    caps[AlgorithmEnum::SG] = 50;
    caps[AlgorithmEnum::MG] = 500;
    return caps;
}();

inline PerformanceTest performanceTestQuick(
    Presets::Performance::quick(),
    AlgorithmEnum::HA | AlgorithmEnum::SSP | AlgorithmEnum::SG,
    "quick.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestQuickBruteForce(
    Presets::Performance::quick(),
    AlgorithmEnum::BF,
    "quick-bf.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestQuickHungarianAlgorithm(
    Presets::Performance::quick(),
    AlgorithmEnum::HA,
    "quick-ha.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestQuickShortestSuccessivePath(
    Presets::Performance::quick(),
    AlgorithmEnum::SSP,
    "quick-ssp.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestQuickStakeholderGrouping(
    Presets::Performance::quick(),
    AlgorithmEnum::SG,
    "quick-sg.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestQuickMatroidGreedy(
    Presets::Performance::quick(),
    AlgorithmEnum::MG,
    "quick-mg.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestExhaustive(
    Presets::Performance::standard(),
    AlgorithmEnum::HA | AlgorithmEnum::SSP | AlgorithmEnum::SG,
    "standard.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestRisingObjects5Stakeholders(
    Presets::Performance::risingNumObjects(5, 1 << 20),
    AlgorithmEnum::All,
    "RisingObjects-5-Stakeholders.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestRisingObjects15Stakeholders(
    Presets::Performance::risingNumObjects(15, 1 << 20),
    AlgorithmEnum::All,
    "RisingObjects-15-Stakeholders.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestRisingObjects50Stakeholders(
    Presets::Performance::risingNumObjects(50, 1 << 20),
    AlgorithmEnum::All,
    "RisingObjects-50-Stakeholders.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestRisingStakeholders10Objects(
    Presets::Performance::risingNumStakeholders(10, 250),
    AlgorithmEnum::All,
    "RisingStakeholders-10-Objects.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestRisingStakeholders50Objects(
    Presets::Performance::risingNumStakeholders(100, 250),
    AlgorithmEnum::All,
    "RisingStakeholders-100-Objects.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestRisingStakeholders1500Objects(
    Presets::Performance::risingNumStakeholders(1500, 250),
    AlgorithmEnum::All,
    "RisingStakeholders-1500-Objects.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestRisingInterests(
    Presets::Performance::risingInterests(),
    AlgorithmEnum::All,
    "risingInterests.csv",
    numObjectCaps,
    numStakeholderCaps);

inline PerformanceTest performanceTestChangingInterestDistributions(
    Presets::Performance::changingInterestDistributions(),
    AlgorithmEnum::All,
    "changingInterestDistributions.csv",
    numObjectCaps,
    numStakeholderCaps);

}; // namespace Tests
