# Matroid Greedy (reference implementation)

The Stakeholder Object Assignment Problem can be solved with a **greedy
algorithm** because it can be represented by a **weighted and transversal
matroid**.

## Greedy algorithms

A greedy algorithm, in general, is an algorithm that tries to find a solution to
a problem by always making the best local decision, or in other words, by making
the apparently best decision without considering the consequences of that
decision.

A simple greedy approach to solve the Stakeholder Object Assignment Problem
could be to iterate over all stakeholders and for each stakeholder, to assign
the object with the highest rating of all interesting and remaining objects.
While this approach in some cases may find the optimal solution, in other cases,
it may miss an existing solution. For example, if the first stakeholder was
interested in many objects, but took the only object in which the second
stakeholder is interested, a possible solution might be missed because the
algorithm did not consider the consequences of its decisions.

While, as we see, greedy algorithms in general cannot be expected to find the
optimal solution to an optimization problem, they do find the optimal solution
*exactly* if the optimization problem can be represented by a **matroid** and
the greedy algorithm is shaped according to the matroid structure.

See also:
https://www.jeremykun.com/2014/08/26/when-greedy-algorithms-are-perfect-the-matroid/

## Matroids

A matroid $M = (\mathcal{E}, \mathcal{I})$ is a mathematical structure that
consists of a set of elements $\mathcal{E}$ and a set $\mathcal{I}$ of
*independent* subsets of $\mathcal{E}$:

$$ \forall i \in \mathcal{I}: i \subseteq \mathcal{E} $$

The notion of *independency* originates from linear algebra where each element
of $\mathcal{I}$ would represent a set of linear independent vectors in a vector
space. However, the criteria of *independency* can be any condition as long as
the resulting $\mathcal{I}$ fulfils the three matroid axioms:

1. The non-emptiness axiom states that the empty set shall be an element of
   $\mathcal{I}$ and therefore, $\mathcal{I}$ is never empty:

$$ \lbrace \rbrace \in \mathcal{I} $$

2. The hereditary axiom states that if a set is in $\mathcal{I}$, all subsets of
   this set shall also be in $\mathcal{I}$:

$$ i \in \mathcal{I} \Rightarrow \forall i_{sub} \subseteq i: i_{sub} \in
\mathcal{I} $$

3. The exchange axiom states that if two different sized sets are in
   $\mathcal{I}$, there must be one element only in the larger set that can be
   added to the smaller set so that the resulting set is also in $\mathcal{I}$:

$$ i_A, i_B \in \mathcal{I} \text{ and } \vert i_A \vert < \vert i_B \vert
\Rightarrow \exists x \in i_B \setminus i_A: i_A \cup \lbrace x\rbrace \in
\mathcal{I} $$

### Transversal matroids

A transversal matroid 

$$M = (\mathcal{E}, \mathcal{I})$$

is a matroid where the independency is defined by the possibility of an
**injective** assignment of the elements in a subset $i \subseteq \mathcal{E}$
to a target set $T$

$$ f: i \hookrightarrow T$$

Injective means here that not more than one element $\in \mathcal{E}$ is
assigned to a particular element $\in T$.

Furthermore, the possibilities of assignment are limited by a given family of
allowed assignments:

$$(A_t)_{t \in T}$$

The independent subsets are:

$$ \mathcal{I} = \lbrace i \subseteq \mathcal{E} | \exists f: i \hookrightarrow
T \text{ such that } x \in A_{f(x)} \forall x \in i \rbrace $$

Adapted to the Stakeholder Object Assignment Problem, if we choose 

 * the elements $\mathcal{E}$ to represent all objects $\mathbb{O}$, 
 * the target set $T$ to represent all stakeholders $\mathbb{S}$,
 * and the family of possible assignments $(A_t)_{t \in T}$ to represent the
   interests $I(s)$
 
$\mathcal{I}$ contains all subsets of $\mathbb{O}$ where each object $o \in
\mathbb{O}$ can be assigned to a different stakeholder.

### Weighted matroids

A weighted matroid $M = (\mathcal{E}, \mathcal{I}, \mathcal{w})$ is a matroid
where for each element $e \in \mathcal{E}$, a weighting $\mathcal{w}(e)$ exists.
Adapted to the Stakeholder Object Assignment Problems, the weightings represent
the object ratings $r(o)$.

## Algorithm

For an optimization problem that can be represented by the weighted matroid $M =
(\mathcal{E}, \mathcal{I}, \mathcal{w})$, a greedy algorithm can be used to find
the largest independent subset of $i \subseteq \mathcal{E}$, $i \in
\mathcal{I}$, where the sum of the weights of the chosen elements is maximized.

Adapted to the Stakeholder Object Assignment Problem, we regard the weighted,
transversal matroid $M = (\mathbb{O}, \mathcal{I}, r)$ with the target set
$\mathbb{S}$ and the possible assignments $I(s)$. 

If the largest $i \in \mathcal{I}$ contains as many objects as stakeholder
$\mathbb{S}$ in the Stakeholder Object Assignment Problem, a solution was found.

```
bool matroidGreedy( objects, stakeholders )

	largestIndependentSet = {}

	for object : objects (sorted descending by rating)

		if ( object can be added to largestIndependentSet ) 

			largestIndependentSet.add( object )

			if ( largestIndependentSet.size == stakeholders.size )

				return true

	return false
```

When trying to add an object to the largest independent set, the algorithm may
find that all stakeholder interested in this object have already received
another object. In this case, with path augmentation, the algorithm has to try
to rearrange the assignments to allow adding this object to the largest
independent set. Only if no rearrangement is possible, the object is discarded.

Therefore, the algorithm is only greedy with respect to the choice of objects
$\in \mathbb{O}$ for the solution, not with respect to the actual assignment of
objects. Unlike Stakeholder Grouping, where each decision on an assignment is
final, the Matroid Greedy algorithm can correct assignment decisions.
