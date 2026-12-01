# General implementation and optimization guidelines

In this document, we will discuss guidelines that have been applied for the
implementation and optimization of Stakeholder Grouping. 

To improve the comparability of Stakeholder Grouping implementation with the
reference implementations, these guidelines have also been used for the
implementation of the Brute Force, Hungarian Algorithm, Matroid Greedy and
Shortest Successive Path.

## No unnecessary code in release builds

 1. All output messages that help debugging the algorithms are entirely removed
    from the code in release builds.
 2. All assertions that check whether the algorithm is working correctly but are
    not necessarily required for the algorithm to work are entirely removed from
    the code in release builds.
 3. All initializations that are not necessarily required for the algorithm to
    work are entirely removed from the code in release builds.

## Reuse of data structures

Where possible, auxiliary data structures required by the algorithms are created
when the algorithm starts and are reused over iterations or recursion levels
that the algorithm goes through. Creation of data auxiliary data structures on
the heap within loops or recursive functions is avoided.

This method usually improves the performance of an algorithm a lot since it
avoids unnecessary memory allocations and deallocations.

It has been observed though that in some cases, the creation of auxiliary data
structures at the beginning of the algorithm can also increase the execution
time. One example for this is in the implementation of the Hungarian Algorithm
where it proved faster to create the `columnToRow` array anew whenever
`findIndependantZeros()` or `adjustMatrix()` is called. In both functions, in
many random accesses to the array are required so that cache locality seems to
matter more than allocation and deallocation time.

## Passing data only via function parameters

In the implementation of the algorithms, all relevant data lives only in the
functions. If required, data is passed by parameters from function to function.
There are no member variables that contain data for the algorithms.

While there is no general rule that function parameters are faster or slower
than member variables, this rule has been chosen for two reasons:

1. The algorithm can be called on different threads from the same instance of
   the algorithm class without requiring special handling for thread safety.
2. The storage of the algorithm data does not depend on where the instance of
   the algorithm class is created. No matter whether the instances of the
   algorithm classes are on the stack or on the heap, all algorithm data is,
   unless explicitly created on the heap, on the stack.

## Usage of bit sets

Wherever it makes sense, the [bit set implementations](BitSets.md) are used,
that are part of this repository. With a few exceptions, they can be considered
to be faster than other collection types.

A bit set can be used wherever:

 1. a collection is needed that stores natural numbers,
 2. the order of the numbers does not matter and
 3. the range of the numbers is limited

A bit set may be not the best choice though:

 * if the numbers need to be iterable,
 * if many queries to the total amount of numbers are required or
 * if the amount of numbers usually stored is much smaller than the possible
   range of numbers (e.g., to store two values out of a range from 0 to
   1,000,000, a bit set is not the optimal choice)

## Avoidance of `std::vector`

Compared to a c style dynamic heap array, `std::vector` manages two additional
data fields:

 * the capacity
 * the current size
  
Also, even if initialized with a proper capacity, the `std::vector::push_back`
function has to check for the capacity and has to increase the size for every
call.

Although you can read in many places that `std::vector` is not slower,
benchmarking showed that replacing `std::vector` by dynamic c style dynamic heap
arrays in come cases can bring a clearly measurable performance boost about 5% to
10%.

For that reason, `std::vector` was avoided in all algorithm implementations
unless the technical possibility of a dynamically growing collection with an
unknown final size was explicitly needed.
