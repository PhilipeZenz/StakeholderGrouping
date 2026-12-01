# Use Cases for Stakeholder Grouping

This document presents some hypothetical use cases that can be modelled as
Stakeholder Object Assignment Problem and therefore can be addressed with
Stakeholder Grouping or one of the reference algorithms.

The Stakeholder Object Assignment Problem consists of:

 * the objects $\mathbb{O}$
 * the stakeholders $\mathbb{S}$
 * the ratings $r(o)$
 * and the interests $I(s)$

## General examples

### Example: A company of specialists

A company that employs many specialists $\mathbb{S}$ has organized its work into
packages of one work week $\mathbb{O}$. 
   
Each work package has a certain importance $r(o)$. Also, because each work
package requires special skills, it is not suitable for each employee and an
employee can work only on certain packages $I(s)$. 
   
**Question**: How shall the work packages be distributed among the specialists
so that the most important packages are done first, if possible.

### Example: Efficient placement of advertisement

A company has created a number of different advertisements $\mathbb{S}$ for a
new product. Each advertisement shall be placed on a different website
$\mathbb{O}$, though not each advertisement seems to fit for each website
$I(s)$. The company has a list of relevant websites where each website has a
different number of daily visitors $r(o)$. 
   
**Question**: How can the company place the advertisements to reach the greatest
audience?

## Suitability for different problems

As the [performance tests](../validationPerformance/PerformanceTestResults.md)
have shown, the biggest limitation of Stakeholder Grouping is that the
calculation of the best assignment of the objects to the stakeholders is quite
inefficient if the number of stakeholders is too high ($\gtrsim 50$). At the
same time, the execution time of Stakeholder Grouping is only loosely correlated
to the number of objects. Stakeholder Grouping can process one million of
objects within agreeable time.

This makes Stakeholder Grouping especially suitable for cases where the number
of stakeholders is known to be limited, but the number of objects can become
very high. For example, Stakeholder Grouping could be adapted to use cases where
the objects are:

 * coordinates on a map
 * pixels on a screen
 * seconds in a year
  
The same applies for the reference algorithms [Hungarian
Algorithm](../referenceImplementations/HungarianAlgorithm.md) and [Matroid
Greedy](../referenceImplementations/MatroidGreedy.md).

### Example: Calculations in a computer center

Imagine there was a computer center in a big city that periodically has to
perform a number of calculations $\mathbb{S}$ with a very high energy
consumption. 

The managers of the computer center want to run these calculations at points of
time $\mathbb{O}$ where the energy consumption of the city is not already high. 

However, each of the calculations must be done within a certain interval of time
$I(s)$. 

With statistics on the overall energy consumption of the city for each hour in a
year $r(o)$, the computer center schedules the calculations.

## Incremental usage of Stakeholder Grouping

Because of two special properties, that have already been outlined in the
[README](../../README.md), Stakeholder Grouping can operate on an incrementally
growing Stakeholder Object Assignment Problem.

The relevant properties are:

1. **Final decisions**: Assignments of objects to stakeholders made by
   Stakeholder Grouping are never corrected. Instead, Stakeholder Grouping
   immediately finds the best assignment. This property is useful where the
   early availability of partial results brings a benefit.
2. **Usage as online algorithm**: As long as we can ensure that the objects are
   passed to the algorithm in descending order with respect to their rating, we
   do not need to know already for all objects which stakeholders have an
   interest in them. This property can be very useful in scenarios where the
   computation of the interest itself relies on complex calculations or needs to
   be requests from external sources.

### Example: Live assignment of apartments

To demonstrate the use of these two properties of stakeholder grouping, we come
back to the example from the [README](../../README.md) where a property
management wants to give apartments $\mathbb{O}$ to their clients $\mathbb{S}$.

We extend this scenario with the limitation that we do not immediately know
which client is interested in which apartment. Instead, to know which clients
are interested in a particular apartment, we first need to query this
information from a web form for each apartment. This process is considered as
very time-consuming.

Using Stakeholder Grouping as **online** algorithm, we do not need to gather the
interests for all apartments. Instead, we can begin with a few apartments and
query the interests for further apartments from the customers as soon as we see
that we need more objects to come to a solution.

Also, due to the fact that Stakeholder Grouping yields valid partial results,
when requesting the interests for more apartments, we do not necessarily need to
query these interest from all stakeholders. We can exclude stakeholders for whom
we already found an apartment.