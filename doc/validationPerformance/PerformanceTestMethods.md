# Performance test methods

This document describes how the performance tests for Stakeholder Grouping and
the reference algorithms were carried out. The [performance test
results](PerformanceTestResults.md) are discussed in a separate document.

## General methods

 * All tests were run with **optimized release builds** where all console output
   that may occur in debug builds during the execution of an algorithm is not
   being compiled.
 * Before running measured tests, a **kernel warmup** was done by executing the
   standard validation test.
 * All algorithms were tested with the **same input data** for the Stakeholder
   Object Assignment Problem.
 * To prevent the order of the algorithms from influencing the test results, the
**algorithm order was changed** for every tested input.
 * To prevent inaccurate measurements due to clock shifts, the **monotonic
   clock** `std::chrono::steady_clock` was used.

## Scope

In the [discussion of the theoretical runtime complexity of Stakeholder
Grouping](../theory/RuntimeComplexity.md), it has been stated that Stakeholder
Grouping may need two preparation steps, which may also be unnecessary depending
on the structure of the input data.

 1. the sorting of the objects
 2. the transformation of the interests

Both steps are part of the implementation though and were counted in the
measurement of the execution time for the following reasons:

 * It is only required for Stakeholder Grouping and Matroid Greedy that the
   objects are sorted by their rating. All other reference implementations do
   not require the objects to be sorted. Since in many use cases, the objects
   will not already be sorted, counting the sorting as part of the execution
   time yields a better comparability.
 * Stakeholder Grouping and all reference implementations (except for Brute
   Force) require similar transformations of the interests. Therefore, the
   inclusion of these into the execution time should not affect the
   comparability between Stakeholder Grouping, Hungarian Algorithm, Matroid
   Greedy and Shortest Successive Path.

## Test environment

### Hardware

| CPU                        | Clock rate | Phys. cores | Log. cores | Architecture |
|----------------------------|------------|-------------|------------|--------------|
| AMD Ryzen 5 1600X Six-Core | 3.60 GHz   | 6           | 12         | x64          |

| RAM  | Frequency | Type |
|------|-----------|------|
| 16GB | 1200 MHz  | DDR4 |

### Software

| OS | C++ Standard | Compiler | Linker |
|----|--------------|----------|--------|
| Windows 10 x64 | C++20 | MSVC 19.44.35229.0| MS Incremental Linker 14.44.35229.0

Compiler-Flags:
```
/DWIN32 /D_WINDOWS /EHsc /O2 /Ob2 /DNDEBUG -std:c++20 -MD -Zi
```

Linker-Flags:

```
/machine:x64 /INCREMENTAL:NO /subsystem:console  /DEBUG:FULL
```

### Environment isolation

To provide, as far as possible, an isolated test environment on Windows, the
following measures were taken:

 * Cancellation of unnecessary tasks
 * Exclusion of the execution directory from Windows Defender
 * Suspension of Windows Updates
 * Stop of Windows indexing (`WSearch` service)
 * Setting the Windows power mode to `Best Performance`
 * Execution of the StakeholderGrouping.exe on two dedicated CPU cores (using
   the `runOnDedicatedCores.ps1` script from this repository)

## Test runs

Three different types of test runs were executed:

 1. Under a fixed number of stakeholders $N_S$, it was examined how Stakeholder
    Grouping and the reference algorithms behave, if the number of objects is
    increased. For 5, 15 and 50 Stakeholders, the number of objects was
    increased exponentially from $N_S + 2^0$ to $N_S + 2^{20}$
 2. Under a fixed number of objects $N_O$, it was examined how Stakeholder
    Grouping and the reference algorithms behave, if the number of stakeholders
    is increased. The number of stakeholders was increased linearly by $1$ for
    each new test row.
 3. Under a fixed number of objects $N_O$ and stakeholders $N_S$, it was
    algorithms: 
    1. If all stakeholders have a particular number of interests. 
    2. If the number of interests of the stakeholders has a certain distribution
   (e.g. an exponential distribution where most stakeholders have only few
   interests and only few stakeholders have many interests)

| Name                          | Cl. arg. | $N_O$         | $N_S$ | Number of tests per case and algorithm |
|-------------------------------|-----------------------|---------------|-------|----------------------------------------|
| RisingObjects-5-Stakeholders  | `pro`                 | 6 to ~1 Mio.  | 5     | 135                                    |
| RisingObjects-15-Stakeholders | `pro`                 | 16 to ~1 Mio. | 15    | 135                                    |
| RisingObjects-50-Stakeholders | `pro`                 | 51 to ~1 Mio. | 50    | 135                                    |
| RisingStakeholders-10-Objects  | `prs`                 | 10  | 1 to 10     | 135                                    |
| RisingStakeholders-100-Objects | `prs`                 | 100 | 1 to 100    | 135                                    |
| RisingStakeholders-1500-Objects | `prs`                 | 1500 | 1 to 250    | 135                                    |
| risingInterests | `pci`                 | 1500 | 40    | 50                                |
| changingInterestDistributions | `pci`                 | 1500 | 40    | 50                                    |