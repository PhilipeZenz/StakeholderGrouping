# Derivation of the theoretical memory complexity

In this document, we will discuss the theoretical memory complexity of the
Stakeholder Grouping algorithm based on  

 * the total number of objects $N_O$ and 
 * the total number of stakeholders $N_S$. 

The discussion requires a general understanding of how the algorithm works, what
is outlined in the [algorithm flow](AlgorithmFlow.md) document.

Unlike the theoretical runtime complexity which is a property of the algorithm
itself, the theoretical memory complexity depends on the data types used for the
implementation. The derivation of the theoretical memory complexity provided
with this document is therefore specific for the implementation of Stakeholder
Grouping in this repository.

## Definitions

For the derivation of the theoretical memory complexity, we do not consider the
input data of type `AlgorithmInput` which is implemented to be constant in this
repository and therefore cannot be changed by the algorithm. Depending on the
context where Stakeholder Grouping is used, the input data may be structured
differently and therefore also may have different dimensions.

Instead, we look at the following aspects:

 * $S_{input}$ is the theoretical memory complexity of all possibly
   non-constant data that the algorithm operates on and that may or may not
   preexist depending on the context of usage.

 * $S_{auxiliary}$ is the memory runtime complexity of all data that is created
   temporarily as part of the algorithm core and genuinely belongs to the
   algorithm.

## Consideration of Bit sets

In many places, Stakeholder Grouping operates on sets of objects or
stakeholders. 

Where the order of the objects or stakeholders does not matter and where we just
need to know whether an object or a stakeholder is included or not, these sets
are implemented as [bit sets](../implementation/BitSets.md), where $64$
stakeholders find place in one `long long unsigned int`.

Because, as the [performance
tests](../validationPerformance/PerformanceTestResults.md) have shown,
Stakeholder Grouping is not really suitable for Stakeholder Object Assignment
Problems where the number of stakeholders $N_S > 2 \cdot 64$, we consider a bit
set that depends on $N_S$ with $\mathcal{O}(1)$.

## Input complexity $S_{input}$


Stakeholder Grouping operates on:

 * A sorted list $\mathbb{O}$ of objects: $\mathcal{O}(N_O)$
 * A set $\mathbb{S}$ of all stakeholders: $\mathcal{O}(1)$
 * For each object $o \in  \mathbb{O}$, a set $I(o)$ containing the stakeholders interested in these
   objects: $N_O \cdot \mathcal{O}(1)$

Therefore, the theoretical memory complexity of the input data is:

$$S_{input}(N_O, N_S) = \mathcal{O}(N_O) + \mathcal{O}(1) + N_O \cdot
\mathcal{O}(1) = \mathcal{O}(N_O)$$ 

## Additional complexity $S_{auxiliary}$

The function `processObjects()` does take significant space that depends on
$N_O$ or $N_S$ and therefore has a theoretical memory complexity of
$\mathcal{O}(1)$.

We must consider though that `processObjects()` is called recursively. Because
the condition for every recursive call is that we have assigned one object to a
stakeholder, and we can assign an object to a stakeholder only $N_S$ times
because then, a solution is found, the resulting memory complexity for all
recursive calls to `processObjects()` is $\mathcal{O}(N_S)$.

The function `findValidGroup()` uses memory to store $incomplete$ stakeholder
groups. A stakeholder group consists of a set of objects and a set of
stakeholders. Because, as we have shown, any stakeholder group we find will
[never contain more objects than
stakeholders](NumberOfObjectsInStakeholderGroup.md), both the set of objects and
the set of stakeholders can be implemented as bit sets. Therefore, we consider
the memory complexity of one stakeholder group as $\mathcal{O}(1)$.

We have already discussed the potential number of stakeholder groups that we can
find one call of `findValidGroup()` in the discussion of the [theoretical
runtime complexity](RuntimeComplexity.md). Similarly, the theoretical memory
complexity of `findValidGroup()` is:


$$S_{findValidGroup}(N_O, N_S) = 2^{N_S - 1} - 1 = \mathcal{O}(2^{N_S})$$

The resulting auxiliary theoretical memory complexity of Stakeholder Grouping
is:

$$S_{auxiliary}(N_O, N_S) = \mathcal{O}(N_S) +  \mathcal{O}(2^{N_S}) =
\mathcal{O}(2^{N_S})$$ 
