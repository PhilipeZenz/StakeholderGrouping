# Numeric correctness of Stakeholder Grouping

The numeric correctness of an algorithm examines whether its calculations are
correct not only with regard to the underlying mathematics, but also when they
are executed on a computer. The most important aspects are:

 * integer overflows and underflows
 * floating point imprecision / double imprecision

## Integer overflows and underflows

The implementation of Stakeholder Grouping uses integers:

 * as IDs for objects and stakeholders
 * as indices in arrays
 * to count objects or stakeholders

Due to this, all calculations with integers depend on the size of the input data
for the Stakeholder Object Assignment Problem.

The implementation of Stakeholder Grouping in this repository uses 32-bit
integers in many places. The implementation could be changed to use 64-bit
integers though to allow larger input data. In this case, integer over- or
underflows due to too large input data become a purely theoretical problem. The
real limitation is the memory. An 64-bit integer can address $2^{64}$ indices in
an array. Even if each object in that array had only one byte, the total size of
this array would be about 18 million terabytes.

Therefore, Stakeholder Grouping can be easily implemented in a way so that it
provides numerical correctness with regard to integer over- or underflows for
all realistic inputs.

## Floating point imprecision / double imprecision

The only double values that occur in the implementation of Stakeholder Grouping
are the ratings $r(o)$ of the objects. Because Stakeholder Grouping does not do
calculations with the ratings but only uses them as sorting criteria for the
objects, Stakeholder Grouping is robust against errors due to double imprecision
by design.

This is a special property of Stakeholder Grouping that among the reference algorithms, only the [Matroid Greedy](../referenceImplementations/MatroidGreedy.md) algorithm also provides.

The other reference algorithms do calculations with the ratings and may rarely return slightly suboptimal results or get stuck in endless loops due to double imprecision.