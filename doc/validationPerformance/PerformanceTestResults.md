# Performance test results

This document describes the results of the performance tests for Stakeholder Grouping and the reference algorithms. The [performance test methods](PerformanceTestMethods.md) are discussed in a separate document.

The raw performance tests results are found in the [results/raw](../../results/raw/) directory.

This document presents only some selected plots. All plots are found in the
[results/stat](../../results/stat/) directory.

## Execution depending on the number of objects

The performance test results show that the execution time of the Stakeholder
Grouping is only loosely correlated with the number of objects. For 15
stakeholders, Stakeholder Grouping can process even one million of objects
within 0.75 seconds. Similar properties apply for the reference implementations
[Hungarian Algorithm](/doc/referenceImplementations/HungarianAlgorithm.md) and
[Matroid Greedy](/doc/referenceImplementations/MatroidGreedy.md).

![Run time depending on number of
objects](../../results/stat/RisingObjects-15-Stakeholders-byNumObjects.png)

Which algorithm is the fastest depends on the particular input of the
Stakeholder Object Assignment Problem.

For 5 and 15 stakeholders, Stakeholder Grouping was usually the fastest
between ~1,000 and ~100,000 objects, not though for 50 stakeholders.

![Run time depending on number of
objects](../../results/stat/RisingObjects-15-Stakeholders-byNumObjectsTo400000WithoutBFAndSSPOnlyMedian.png)

![Run time depending on number of
objects](../../results/stat/RisingObjects-50-Stakeholders-byNumObjectsTo400000WithoutBFAndSSPOnlyMedian.png)

For a very large amount of objects (> 150,000), Hungarian Algorithm usually was
the fastest at 15 and 50 stakeholders, but also had the greatest spread towards
way higher execution times as the 95th percentile shows very well.

![Run time depending on number of
objects](../../results/stat/RisingObjects-15-Stakeholders-byNumObjectsTo400000WithoutBFAndSSP.png)

In general, with regard to the number of objects, the differences in the
execution time between Stakeholder Grouping, Hungarian Algorithm and Matroid
Greedy are small. For example, at 1 million objects, the difference between the
median of the execution time of the slowest and the fastest algorithm has a
factor not more than 3. These differences may also be implementation-specific.

## Execution time depending on the number of stakeholders

The biggest limitation of Stakeholder Grouping that the performance tests show
is that it scales very bad with the number of stakeholders. While the reference
algorithms are quite stable with the regard to a rising number of stakeholders,
Stakeholder Grouping shows an increasing execution time, with many extreme
outliers exhibiting even longer execution times, if the number of stakeholders
it too high. More research is required on how this behavior can be reduced.

![Run time depending on number
stakeholders](../../results/stat/RisingStakeholders-1500-Objects-byNumStakeholdersWithoutBF.png)

With 1,500 objects, while the extreme outliers remain, with regard to the
median, Stakeholder Grouping scales better with a rising number of stakeholders
than [Shortest Successive
Path](/doc/referenceImplementations/ShortestSuccessivePath.md). 

Also, with 1,500 objects, between ~2 and ~28 stakeholders, Stakeholder Grouping
was faster than all reference implementations.

![Run time depending on number of
stakeholders](/results/stat/RisingStakeholders-1500-Objects-byNumStakeholdersTo50WithoutBFLogY.png)

Interestingly, this advantage decreases when there are only 100 objects (~2 to ~17 stakeholders)

![Run time depending on number of
stakeholders](/results/stat/RisingStakeholders-100-Objects-byNumStakeholdersTo50WithoutBFLogY.png)

Also, at 50 stakeholders, the probability for extreme outliers seems to decrease
with a rising number of objects. More tests would be required though to ensure
that this effect is not only due to the particular test inputs.

![Run time depending on number of
objects](/results/stat/RisingObjects-50-Stakeholders-byNumObjectsWithoutBFAndSSP.png)

Generally, [Matroid Greedy](/doc/referenceImplementations/MatroidGreedy.md)
scales best with an increasing number of stakeholders.

![Run time depending on number
stakeholders](../../results/stat/RisingStakeholders-100-Objects-byNumStakeholdersWithoutBFandSG.png)

## Execution time depending on number of interests

The examination of the execution time depending on the number of interests shows
that the execution time of Stakeholder Grouping increases, with many extreme
outliers, if the stakeholders are interested only 10% of all objects. If
stakeholders are interested in 30% or more of all objects, this effect
completely disappears. More research is required on how this could be avoided.


![Run time depending on number
interests](../../results/stat/risingInterests-byNumInterestsPerStakeholder.png)

Similarly, the execution time for Stakeholder Grouping is worse if the number of
interests per stakeholder has an exponential distribution, i.e., many
stakeholders are interested in only few objects, while only few stakeholders are
interested in many objects:

![Run time depending on number
interests](../../results/stat/changingInterestDistributions-byInterestsDistribution.png)