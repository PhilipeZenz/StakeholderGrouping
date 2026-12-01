# Partial and total correctness of Stakeholder Grouping

In this section we will prove the partial and total correctness of Stakeholder
Grouping. To follow the coming considerations, an understanding of the
[algorithm flow](AlgorithmFlow.md) is required.

 * The **partial correctness** refers to the property that the algorithm yields the
correct result if it terminates. 
 * The **total correctness** refers to the property that the algorithm is partially
correct *and* always terminates.

Since we already have showed that Stakeholder Grouping [always
terminates](Termination.md), to prove the total correctness of the algorithm, we
still have to prove the partial correctness.

For the partial correctness, there are two aspects that we have to regard:

1. The **feasibility** of the algorithm is given if it finds an existing solution
   that fulfils all conditions.
2. The **optimality** of the algorithm is given if it finds the optimal solution.

## Feasibility

For the Stakeholder Object Assignment Problem, the feasibility of an algorithm
is violated if:
   1. The algorithm yields an invalid result, what could be: 
      1. a result where an object is chosen more than once or 
      2. a result where a stakeholder receives an object in which he is not
         interested.
   2. The algorithm yields no result while there is a possibility that each
      stakeholder can receive an object.

### Invalid results

Whenever in the Stakeholder Grouping algorithm, an object $o_0$ was assigned to
a stakeholder $s_0$, this object $o_0$ is removed from all further processing in
the recursive calls of `processObjects()`, along with the stakeholder $s_0$ to
which it was assigned. For that reason, it cannot happen that the same object
$o_0$ is assigned more than once.

Whenever in the Stakeholder Grouping algorithm, an object $o_0$ is assigned to a
stakeholder $o_0$, we first choose the object $o_0$. The stakeholder $s_0$ is
explicitly chosen from the stakeholders that are interested in this object
$I(o_0)$. Therefore, it cannot happen that a stakeholder receives an object in
which he is not interested.

### Missed results

The properties of a [stakeholder group](StakeholderGroups.md) ensure that, if we
only assign objects to stakeholders where both the object and the stakeholder
are part of a $valid$ stakeholder group and if we assign one object to each
stakeholder, we will find a valid solution. This must not necessarily mean
though that no solution exists if we do not find enough objects in $valid$
stakeholder groups.

To prove that the Stakeholder Grouping algorithm always finds a solution, if one
exists, we show that that it holds that a solution exists **exactly** when we
find the required number of objects in $valid$ stakeholder groups to satisfy all
stakeholders and that the absence of enough objects in $valid$ stakeholder
groups **always** means that there is no solution.

We assume that there was a valid assignment 

$$ A = \lbrace (s_0, o_0), (s_1, o_1), .., (s_x, o_x)\rbrace $$

where one object $o_x$ chosen by the stakeholder $s_x$ was not part of a $valid$
stakeholder group.

We have shown that all objects that we regard (i.e. call `findValidGroup()`
with them) are eventually added to a $valid$ stakeholder group (see
[Considerations on regarded and discarded
objects](RegardedAndDiscardedObjects.md)). 

Since $o_x$ has not become part of a $valid$ stakeholder group, we must assume
that we immediately discarded the object when we saw it for the first time. This
means that at the time we saw $o_x$, all stakeholders originally interested in
$o_x$ along with the stakeholder $s_x$ had already abandoned their interest in
that particular object because they have chosen other objects that have become
part of a $valid$ stakeholder group.

Since the stakeholder $s_x$ can be satisfied with another object $o_y$, we can
create a new assignment $A'$ where $o_x$ is replaced by $o_y$.

$A'$ must have been found by the algorithm, because $o_y$ is part of a $valid$
stakeholder group.

$$A = \lbrace (s_0, o_0), (s_1, o_1), .., (s_x, o_y)\rbrace $$

This means, that Stakeholder Grouping may not find a particular solution, but
will always find one solution of one or more solutions exist.

## Optimality

The optimality of a found solution is guaranteed by the sorting of the objects
$o \in \mathbb{O}$ by their rating $r(o)$ in descending order. 

Because *all* objects that are regarded are eventually added to a $valid$
stakeholder group (see [Considerations on regarded and discarded
objects](RegardedAndDiscardedObjects.md)) and therefore become part of the
solution, Stakeholder Grouping never regards lower rated objects if a solution
can be found only with objects with a higher rating. Therefore, the solution is
always optimal.