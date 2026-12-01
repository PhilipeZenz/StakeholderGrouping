# Stakeholder Grouping

**Stakeholder Grouping** is an optimization algorithm that I have developed
independently to solve the following problem:

1. First, we have a set of objects $\mathbb{O}$. Each object $o$ is assigned a
   rating $r(o)$.
2. Second, we have a set of stakeholders $\mathbb{S}$, where each stakeholder
   $s$ has interests $I(s) \subseteq \mathbb{O}$ in one or more of these
   objects.

**Question**: How can each stakeholder choose *exactly one* object so that the
sum of the ratings of all chosen objects is maximized?

We will call this mathematical problem the **Stakeholder Object Assignment
Problem**.

[Mathematical Definition of the Stakeholder Object Assignment
Problem](/doc/theory/MathematicalProblemDefinition.md)

## Repository contents

This repository contains:

 1. A theoretical discussion of the Stakeholder Grouping algorithm
 2. A C++ implementation of Stakeholder Grouping
 3. Reference C++ implementations of other approaches to solve the Stakeholder
    Object Assignment Problem based on known algorithms
 4. C++ code to validate and benchmark Stakeholder Grouping and the reference
    algorithms
 5. Benchmark results (raw CSV data and plots)

### Directory structure

| Directory | Description                                                                          |
|-----------|--------------------------------------------------------------------------------------|
| /doc      | Documentation resources                                                              |
| /include  | C++ header files for the implementations and validation/performance test framework   |
| /results  | Results of the performance tests (raw CSV data and plots)                            |
| /src      | C++ implementations of the algorithms and validation/performance test framework      |
| /stat     | Python scripts to generate plots from the raw performance test results               |
| /traces   | Debug outputs of some runs of Stakeholder Grouping that show how the algorithm works |


## Advantages

The examination of Stakeholder Grouping has shown that the execution time of the
algorithm is only loosely correlated with the number of objects $\mathbb{O}$ in
a Stakeholder Object Assignment Problem. With 15 stakeholders, Stakeholder
Grouping can process even one million of objects within 0.75 seconds.

The reference implementations based on the algorithms [Hungarian
Algorithm](/doc/referenceImplementations/HungarianAlgorithm.md) and [Matroid
Greedy](/doc/referenceImplementations/MatroidGreedy.md) show similar behavior
though. Which algorithm is the fastest depends on the particular input of the
Stakeholder Object Assignment Problem, but these differences may also be
implementation-specific. For details, see the [performance test
results](/doc/validationPerformance/PerformanceTestResults.md).

![Run time depending on number of
objects](results/stat/RisingObjects-15-Stakeholders-byNumObjectsWithoutBFAndSSP.png)

### Usage as online algorithm

Due to how the Stakeholder Grouping algorithm works (see [algorithm
flow](/doc/theory/AlgorithmFlow.md)), we do not need to know the interests for
all objects $\mathbb{O}$ when we start the algorithm, but can determine them
also dynamically while the algorithm is already running. Therefore, Stakeholder
Grouping can be used as an online algorithm what allows its usage in some
special scenarios (see [further use cases](/doc/useCases/UseCases.md)).

The same applies for the [Matroid
Greedy](/doc/referenceImplementations/MatroidGreedy.md) algorithm.

The possibility of the usage as an online algorithm is a property of the
algorithm itself, not of the implementation provided with this repository. None
of the implementations in this repository is ready for usage as online
algorithm.

### Numerical correctness

Because Stakeholder Grouping does no calculations with the ratings $r(o)$, it
provides [numerical correctness](/doc/theory/NumericCorrectness.md) and always
finds the optimal solution to the Stakeholder Object Assignment Problem. 

Except for [Matroid Greedy](/doc/referenceImplementations/MatroidGreedy.md),
which also always finds the optimal solution, the other reference algorithms may
rarely yield a slightly suboptimal solution due to double imprecision.

### Final decisions

All decisions (i.e. assignments of objects to stakeholders) made by Stakeholder
Grouping are final (see [algorithm flow](/doc/theory/AlgorithmFlow.md)). This
means that partial results yielded by Stakeholder Grouping could already be used
for further processing because they represent already a part of the final
solution.

Compared to the other reference implementations, this property is unique for
Stakeholder Grouping. [Matroid
Greedy](/doc/referenceImplementations/MatroidGreedy.md) makes final decisions on
the selection of objects, but assignment decisions can change. All other
reference implementations either do not yield partial results for may correct
already made decisions so that the results are only reliable when the algorithm
terminates.

## Limitations

The most important disadvantage of Stakeholder Grouping is that the execution
time becomes quite unpredictable if the number of stakeholders $\mathbb{S}$ is
too high. 

The [performance tests](/doc/validationPerformance/PerformanceTestResults.md)
show that with a rising number of stakeholders, Stakeholder Grouping becomes
significantly slower, with many outliers exhibiting even longer execution times.
If the number of Stakeholders is $\gtrsim 50$, Stakeholder Grouping becomes
quite unusable with an increasing chance for inputs than cannot be processed
within agreeable time. Some inputs that I have tested ran for many hours without
finding a solution.

Note the logarithmic scale of the y-axis:

![Run time depending on number of
stakeholders](/results/stat/RisingStakeholders-1500-Objects-byNumStakeholdersTo50WithoutBFLogY.png)

Due to this, at the moment, Stakeholder Grouping must be regarded as an
algorithm that is only used in scenarios where the number of stakeholders is
naturally limited. More research is required on how the performance of
Stakeholder Grouping could be improved when operating on Stakeholder Object
Assignment Problems with a number of stakeholders $\gtrsim 50$.

## Use cases

For a real world scenario that can be modelled as a Stakeholder Object
Assignment Problem, imagine a property management that wants to give a number of
apartments $\mathbb{O}$ to a number of interested customers $\mathbb{S}$. Each
customer $s$ has an interest in different apartments $I(s)$ and each apartment
$o$ shall be given away with a certain priority $r(o)$.

The question is, how can the property management satisfy all its customers while
giving away the apartments with the highest priority.

 * [Discussion of further use cases](doc/useCases/UseCases.md)

## Theory

Theoretical discussions on the Stakeholder Grouping algorithm are found in the
following documents:

### Essential readings

 * [The concept of stakeholder groups](doc/theory/StakeholderGroups.md)
 * [Algorithm flow](doc/theory/AlgorithmFlow.md)

### Theoretical Algorithmic complexity

#### Runtime complexity

$$T_{best}(N_O, N_S) = \mathcal{O}(N_S)$$

$$T_{worst}(N_O, N_S) = \mathcal{O}(N_O + 2^{N_S})$$

 * [Derivation of the theoretical runtime
complexity](doc/theory/RuntimeComplexity.md)

#### Memory complexity

$$S_{input}(N_O, N_S) = \mathcal{O}(N_O)$$ 

$$S_{auxiliary}(N_O, N_S) = \mathcal{O}(2^{N_S})$$ 

 * [Derivation of the theoretical memory
complexity](doc/theory/MemoryComplexity.md)

### Algorithmic Correctness

 * [Termination of Stakeholder Grouping](/doc/theory/Termination.md)
 * [Partial and total correctness of Stakeholder
Grouping](/doc/theory/PartialTotalCorrectness.md)
 * [Numeric correctness of Stakeholder
   Grouping](/doc/theory/NumericCorrectness.md)

### Mathematical Backgrounds

 * [Mathematical definition of the Stakeholder Object Assignment
Problem](/doc/theory/MathematicalProblemDefinition.md)
 * [Mathematical proof for the Free-First-Choice property of a valid stakeholder
group](doc/theory/FreeFirstChoiceProof.md)
 * [Considerations on the number of objects in a stakeholder
group](doc/theory/NumberOfObjectsInStakeholderGroup.md)
 * [Considerations on regarded and discarded
objects](doc/theory/RegardedAndDiscardedObjects.md)



## Implementation

The aim of the C++ project in this repository was to provide an environment to
test, validate and evaluate the Stakeholder Grouping implementation and the
reference implementations with many different sets of input data.

There are three main classes / class families:

 * `AlgorithmBase` with its subclasses 
   * `BruteForce`, 
   * `HungarianAlgorithm`,
   * `MatroidGreedy`,
   * `ShortestSuccessivePath` and 
   * `StakeholderGrouping`.
   
   They contain the implementations for the Stakeholder Grouping algorithm and
   four reference implementations based on known algorithms. All algorithms can
   all be called with the same input via a shared interface.

 * `AlgorithmInputGenerator` generates input data for the algorithms
   (`AlgorithmInput`) based on a set of options
   (`AlgorithmInputGeneratorOptions`) and a seed.

 * `TestBase` with the subclasses 
   * `DebugTest`, 
   * `PerformanceTest`, 
   * `TraceTest` and 
   * `ValidationTest` 

   The tests use an `AlgorithmInputGenerator`, test the algorithm
   implementations with this input and evaluate the results in an
   implementation-specific way.

### Implementation Details

 * [The Algorithm Input
   Generator](doc/implementation/AlgorithmInputGenerator.md)
 * [Bit Sets](/doc/implementation/BitSets.md)
 * [StagedVector](/doc/implementation/StagedVector.md)
 * [General implementation and optimization
guidelines](doc/implementation/ImplementationOptimizationGuidelines.md)
 * [Iteration strategies in
`processObjects()`](doc/implementation/IterationStrategies.md)
 * [Considerations on the order of recursive calls of
`processObjects()`](doc/implementation/OrderOfRecursiveCalls.md)

## Reference implementations

To compare Stakeholder Grouping to other approaches to solve the Stakeholder
Object Assignment Problem, four reference implementations have been created that
rely on existing algorithms:

 * [Brute Force](/doc/referenceImplementations/BruteForce.md)
 * [Hungarian Algorithm](/doc/referenceImplementations/HungarianAlgorithm.md)
 * [Matroid Greedy](/doc/referenceImplementations/MatroidGreedy.md)
 * [Shortest Successive
   Path](/doc/referenceImplementations/ShortestSuccessivePath.md)

## Validation tests

To empirically validate the correctness of Stakeholder Grouping, the results
yielded by Stakeholder Grouping have been compared to the results yielded by the
reference implementations for different inputs generated by the
`AlgorithmInputGenerator`.

 * [Validation tests](/doc/validationPerformance/ValidationTest.md)

## Performance tests

To empirically examine the performance of Stakeholder Grouping compared to the
reference algorithms, performance tests have been run where the execution time
for the solving of different Stakeholder Object Assignment Problems was measured
for Stakeholder Grouping and all reference implementations.

 * [Performance test
   methods](/doc/validationPerformance/PerformanceTestMethods.md)
 * [Performance test
   results](/doc/validationPerformance/PerformanceTestResults.md)

## Usage

### Downloading the executable

You can download the built executables from the latest release:

|                          | Debug                                                                                                                              | Release                                                                                                                                |
|:-------------------------|:-----------------------------------------------------------------------------------------------------------------------------------|:---------------------------------------------------------------------------------------------------------------------------------------|
| **Windows** (x64)        | [Windows Debug](https://github.com/PhilipeZenz/StakeholderGrouping/releases/latest/download/StakeholderGrouping-windows-Debug.zip) | [Windows Release](https://github.com/PhilipeZenz/StakeholderGrouping/releases/latest/download/StakeholderGrouping-windows-Release.zip) |
| **Linux (Ubuntu)** (x64) | [Linux Debug](https://github.com/PhilipeZenz/StakeholderGrouping/releases/latest/download/StakeholderGrouping-linux-Debug.zip)     | [Linux Release](https://github.com/PhilipeZenz/StakeholderGrouping/releases/latest/download/StakeholderGrouping-linux-Release.zip)     |

**Note**: When downloading the build, you browser or antivirus software may flag
the file as potentially unsafe. This may be due to the fact that the executable
is not digitally signed. Since the executables are not built on my computer but
on GitHub's servers, I cannot independently guarantee the integrity of the
resulting binaries. What I can confirm is that the source code I pushed to
GitHub does not intentionally contain any malicious code. You can also clone or
download the code and build the executable yourself.

### Building the executable yourself

You can clone this repository and build the executable yourself. In the
following sections, the required steps for building the executable with
[CMake](https://cmake.org/) and [Ninja Build](https://ninja-build.org/) are
described using the CMake-Presets that are part of this repository.

You can use any other build system and any other compiler though.


<details>
<summary><strong>Building on Windows</strong></summary>

On Windows, additionally to CMake and Ninja, you need the *MSVC* compiler. All
three usually come with Visual Studio and do not need to be installed. If you do
not have them, you can install them by selecting them in the Visual Studio
installer.

If you do not want to install Visual Studio, you can also just install the
[Build Tools for Visual
Studio](https://visualstudio.microsoft.com/de/downloads/) (scroll to the bottom
of the page).

Once you have all prerequisites, you can build the executable:

**Note**: These commands need to be run from the Windows **Developer
PowerShell**. In the normal PowerShell, the required paths to Ninja and MSVC are
usually not found.

```
cmake --preset windows-debug
cmake --build --preset windows-debug
```

```
cmake --preset windows-release
cmake --build --preset windows-release
```


</details>

<details>
<summary><strong>Building on Linux</strong></summary>

On Linux, additionally to CMake and Ninja, you need the *gcc* compiler. You can
install all three with the apt package manager:

```
sudo apt install cmake
sudo apt install ninja-build
sudo apt install gcc
```

Once you have all prerequisites, you can build the executable:

```
cmake --preset linux-debug
cmake --build --preset linux-debug
```

```
cmake --preset linux-release
cmake --build --preset linux-release
```
</details>

### Running the executable

The executable supports the following command line arguments to choose the
execution mode:

| Argument                                              | Description                                                                                                  |
|:------------------------------------------------------|:-------------------------------------------------------------------------------------------------------------|
| `d`, `debug`                                          | Debug stakeholder grouping and go step by step though the algorithm (only available in debug builds)         |
| `t`, `traces`                                         | Generate traces of the execution of stakeholder grouping in traces/examples (only available in debug builds) |
| `v`, `validate`                                       | Validates all algorithms against each other (without BruteForce)                                             |
| `vs`, `validate-small`                                | Validates all algorithms against each other (with BruteForce but only with up to 5 stakeholders)             |
| `ve`, `validate-exhaustive`                           | Exhaustively validates all algorithms against each other (without BruteForce). This may take a very long time!  |
| `pq`, `performance-quick`                             | Run quick performance tests                                                                                  |
| `pqbf`, `performance-quick-brute-force`               | Run quick performance tests only for Brute Force                                                             |
| `pqha`, `performance-quick-hungarian-algorithm`       | Run quick performance tests only for the Hungarian Algorithm                                                 |
| `pqmg`, `performance-quick-Matroid-greedy`            | Run quick performance tests only for Matroid Greedy                                                          |
| `pqssp`, `performance-quick-shortest-successive-path` | Run quick performance tests only for the Shortest Successive Path algorithm                                  |
| `pqsg`, `performance-quick-stakeholder-grouping`      | Run quick performance tests only for Stakeholder Grouping                                                    |
| `pe`, `performance-exhaustive`                        | Runs exhaustive performance tests with randomized data                                                        |
| `pro`, `performance-rising-objects`                   | Run performance tests with rising number of objects at fixed number of stakeholders                          |
| `prs`, `performance-rising-stakeholders`              | Run performance tests with rising number of stakeholders at fixed number of objects                          |
| `pci`, `performance-changing-interests`               | Run performance tests with changing distributions of interests                                               |

You can concatenate multiple arguments to run multiple modes one after each
other, e.g.

```
StakeholderGrouping.exe validate-small performance-quick performance-rising-objects
```

### Generating statistics

This repository contains python scripts to generate plots on the results of the
performance tests. Once you have run performance tests, you can generate
statistics.

#### Requirements

First, you need [Python](https://www.python.org/). Additionally, you need the
python libraries `matplotlib` and `pandas`:

```
python -m pip install pandas matplotlib
```

#### Automatically generating statistics

To generate statistics for all tests results found in the `results/raw`
directory:

```
python stat/createAll.py
```

The generated statistics are found in the directory `results/stat`.

You can modify the file `/stat/definitions/plots.py` to control which plots are
generated for each collection of test results.

#### Generating custom statistics

To generate custom statistics for a particular collection of test results, run:

```
python stat/createCustom.py
```

You can choose the set of test results, the value for the x-axis and the
grouping criteria for the plot.
