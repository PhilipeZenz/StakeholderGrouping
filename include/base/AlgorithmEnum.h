#pragma once

enum class AlgorithmEnum {
    None = 0,
    BruteForce = 1,
    BF = 1,
    HungarianAlgorithm = 2,
    HA = 2,
    MatroidGreedy = 4,
    MG = 4,
    ShortestSucessivePath = 8,
    SSP = 8,
    StakeholderGrouping = 16,
    SG = 16,
    All = BF | HA | SSP | SG | MG
};

constexpr AlgorithmEnum operator|(AlgorithmEnum a, AlgorithmEnum b)
{
    return static_cast<AlgorithmEnum>(static_cast<int>(a) | static_cast<int>(b));
}

constexpr AlgorithmEnum operator&(AlgorithmEnum a, AlgorithmEnum b)
{
    return static_cast<AlgorithmEnum>(static_cast<int>(a) & static_cast<int>(b));
}

constexpr bool hasFlag(AlgorithmEnum value, AlgorithmEnum flag) { return (value & flag) != AlgorithmEnum::None; }
