# Derivation of the theoretical runtime complexity

This document contains the derivation of the theoretical runtime complexity of
Stakeholder grouping based on 

 * the total number of objects $N_O$ and 
 * the total number of stakeholders $N_S$. 

The discussion requires a general understanding of how the algorithm works, what
is outlined in the [algorithm flow](AlgorithmFlow.md) document.

## Preparations

1. Stakeholder Grouping requires the objects $\mathbb{O}$ to be sorted by their
rating $r(o)$ in descending order.

2. Also, Stakeholder Grouping needs to be able to access the interests $I(o)$ in a
way so that for each $o \in \mathbb{O}$, we can get the interested stakeholders
$\subseteq \mathbb{S}$.

Depending on the context in which Stakeholder Grouping is used, we may need to
or may not need to prepare the input data to meet these requirements. For this
reason, the preparation of the input data is not included in the discussion of
theoretical runtime complexity of the core algorithm.

However, we will take a brief look at potential preparation steps.

### Sorting of the objects

Sorting the objects by their rating can be done with ```std::sort()```. The
theoretical runtime complexity is known to be:

$$ \mathcal{O}(N_O \cdot log(N_O)) $$

See: https://en.cppreference.com/cpp/algorithm/sort

### Transforming the interests

For the case that the interests are not in a structure where for each object $o
\in \mathbb{O}$, there are a number of interested stakeholders $I(o) \subseteq
\mathbb{S}$, but instead are in a structure as given in the description of the
Stakeholder Object Assignment Problem where for each stakeholder $s \in \mathbb{S}$, we
can get the objects in which he is interested $I(s) \subseteq \mathbb{O}$, we need to
transform the interests. 

We have to iterate over each stakeholder $s \in \mathbb{S}$ and then over each
interesting object $o \in I(s)$. 

In the best case, each stakeholder is interested in only one object:

$$ T_{best}(N_O, N_S) = \mathcal{O}(N_S) $$

In the worst case, each stakeholder is interested in each object:

$$ T_{worst}(N_O, N_S) = \mathcal{O}(N_O \cdot N_S) $$


## Preconditions

For the discussion of the theoretical runtime complexity of the algorithm, we
require three preconditions that have been proved in separate documents.

1. Whenever we call `findValidGroups()` with a number of objects $\vert O
   \vert$ equal to the number of stakeholders $\vert S \vert$, we are
   **guaranteed** to find a $valid$ stakeholder group 
   
   (see [Considerations on the number of objects in a stakeholder
   group](NumberOfObjectsInStakeholderGroup.md).)

1. Because in `processObjects()`, we look at the objects one after each other,
   it follows that whenever we find a $valid$ stakeholder group $G = (O_G,
   S_G)$, the number of objects in this group must be smaller than the total
   number of stakeholders $\mathbb{S}$ in the Stakeholder Object Assignment
   Problem.

   (see [Considerations on the number of objects in a stakeholder
   group](NumberOfObjectsInStakeholderGroup.md).)

2. Whenever in `processObject()`, we look at a particular object and find that
   stakeholders are interested in this object, we already know that this object
   will be assigned to a stakeholder in the final solution yielded by the
   algorithm. It cannot happen that this object is not chosen by a stakeholder. 
   
   This means, that for the whole algorithm, we will call `findValidGroup()`
   with only as many *different* objects as objects need to be assigned to
   stakeholders.

   (see [Considerations on regarded and discarded
   objects](RegardedAndDiscardedObjects.md))

## Exponential runtime

To understand the coming discussion of the theoretical runtime complexity, it is
important to understand how operations with an exponential theoretical runtime
class $\mathcal{O}(2^N)$ behave when they are repeated, where the value of $N$
is incremented by one for each operation:

$$ \sum_{x = 1}^{N} {2^x} = 2^1 + 2^2 ... + 2^N $$

One might assume that the resulting runtime class was $\mathcal{O}(N \cdot 2^N)$
because for $N$ times, an operation with a runtime class of $\mathcal{O}(2^N)$
is executed.

In fact though, the runtime class is still $\mathcal{O}(2^N)$ because:

$$ \sum_{x = 1}^{N} {2^x} \lt 2 \cdot 2^N = \mathcal{O}(2^N) $$

This can be demonstrated easily:

$$ 2 + 4 + 8 + ... + 1024 < 2048 $$


## `findValidGroups()`

Now, we look at how efficient we can retrieve a $valid$ stakeholder group in
`findValidGroup()` called with a set of objects $O$, a set of stakeholders $S$
and the interests $I(o)$.

### Best case

In the best case, we only have to look at the most recent object $o_{current}
\in O$ and find that only one stakeholder is interested in this object. We can
immediately return with the $valid$ group $G = ( \lbrace o_{current} \rbrace, I(o_{current}))$.

$$ T_{best}(N_O, N_S) = \mathcal{O}(1) $$

### Worst case

In the worst case, we have to look at all possible combinations of the objects
$O$ that contain the current object $o_{current}$. The number of unordered
combinations of $N$ objects is known to be $2^N$.

Therefore, in the worst case, the theoretical runtime complexity is

$$ T_{worst}(N_O, N_S) = 2^{N_O - 1} - 1 = \mathcal{O}(2^{N_O}) $$

Since we have found that `findValidGroup()` is never called with more objects
than stakeholders (see [Considerations on the number of objects in a stakeholder
group](NumberOfObjectsInStakeholderGroup.md)), we can also express the
worst-case theoretical runtime complexity as:

$$ T_{worst}(N_O, N_S) = 2^{N_S - 1} - 1 = \mathcal{O}(2^{N_S}) $$

### Further considerations

#### The non-impact of the iteration over the objects

One might argue that the worst-case theoretical runtime complexity was
$\mathcal{O}(N \cdot 2^{N_S})$ because we also have to iterate over all objects
$O$. When beginning with the iteration though, we do not have incomplete groups
yet to which we need to add the current object. Therefore, the worst-case
theoretical runtime complexity can be expressed as:

$$ T_{worst}(N_O, N_S) =  2^0 + 2^1 + ... + 2^{N_S - 2} + 2^{N_S - 1} \lt
2^{N_S} $$ 

#### Consideration of pruning mechanisms

At this point, it is also important to note that the case where we have to look
at *all* combinations of the objects $O$ before we find a $valid$ stakeholder
group is presumable purely hypothetical. Due to the pruning mechanisms described
in the discussion of the [algorithm flow](AlgorithmFlow.md), we probably always
remove some groups from the processing. Further research is required on whether
cases exist where none of the groups is removed.

We could assume that one stakeholder group that takes a lot of time to find is
the group that contains all stakeholders $S$ and all objects $O$, where each
stakeholder is interested in each object, because we have to iterate over all
objects to complete it never find a smaller $valid$ group.

$$ \begin{array}{r|cc} \ s_1 & o_A & o_B & o_C & o_D \\
\ s_2 & o_A & o_B & o_C & o_D \\
\ s_3 & o_A & o_B & o_C & o_D \\
\ s_4 & o_A & o_B & o_C & o_D \\
\end{array} $$

Surprisingly, this group can be found within $\mathcal{O}(N)$. This is because
we sort out all groups that we know of that they cannot be completed anymore. In
the case of above group, we already know when looking at the first object $o_D$
that we will need to find three more objects at all because there are four
stakeholders interested in $o_D$. Therefore, when iterating over the objects
$o_D ... o_A$, we always have to use the current object to extend the group and
automatically sort out all combinations where only one object is missing.

Therefore, we could assume that the runtime of `findValidGroup()` is worse when
only few stakeholders are interested in the objects that we look at first and at
any step of the iteration, we have seen more stakeholders than
objects, as in this example:

$$ \begin{array}{r|cc} \ s_1 & o_B \\
\ s_2 & o_B & o_C \\
\ s_3 & o_B & o_C & o_D \\
\ s_4 & o_B & o_C & o_D \\
\end{array} $$

Holding this condition for the whole iteration in `findValidGroup()` is only
possible though if we have at least one more stakeholder than object.

This could lead us to the presumption that the worst-case theoretical runtime of
the algorithm is

$$ T_{worst}(N_O, N_S) = 2^{N_S - 2} - 1 $$

This is still $\mathcal{O}(2^{N_S})$ but also four times as fast as $2^{N_S}$.
Further research is required on how the pruning mechanisms in `findValidGroup()`
affect the theoretical runtime complexity.


## `processObjects()`

The function `processObjects()` is called with a set of objects $O$, a set of
stakeholders $S$ and the interests $I(o)$. We iterate over the objects $O$ until
we have assigned one object to one stakeholder. Then, we start recursive
branches of `processObjects()`.

### Best case

In the best case, whenever looking at the first object $o_{first} \in O$ during
a (recursive) call of `processObjects()`, we immediately find a $valid$ group
with only one object and stakeholder:

$$ G=( \lbrace o_{first} \rbrace, I(o_{first})), \vert I(o_{first}) \vert = 1 $$

Finding a $valid$ stakeholder group with only one object is possible in
$\mathcal{O}(1)$, as we have shown. 

Since after assigning one object from the group, there is no more object left in
the group, we skip the recursive call of `processObjects()` to distribute the
remaining objects within the group. 

Because we need to assign $N_S$ objects, we need to call `processObjects()`
$N_S$ times recursively on the remaining objects.

Therefore, the best case theoretical runtime complexity is:

$$T_{best}(N_O, N_S) = \mathcal{O}(N_S)$$

### Worst case

For the worst case, we will start with examining the theoretical runtime
complexity of one execution of `processObjects()` without consideration of the
recursive calls.

For each object $\in O$, we have to see first, whether at least one stakeholder
is still interested in this object. This operation is possible with
$\mathcal{O}(1)$. 

 1. If no more stakeholder is interested in the object, we discard the object:
    $\mathcal{O}(1)$
 2. Else, we call `findValidGroup()`: $\mathcal{O}(2^{N_S})$.

We know that we will call `findValidGroup()` for only as many *different*
objects $\in O$ as there are stakeholders $S$ (see [Considerations on regarded
and discarded objects](RegardedAndDiscardedObjects.md)). Because for each object
$\in O$, we can call `findValidGroup()` only once during one call of
`processObjects()`, we could express the theoretical runtime complexity for
`processObjects()` as:

$$ T_{worst}(N_O, N_S) = (N_O - N_S) \cdot \mathcal{O}(1) + N_S \cdot
\mathcal{O}(2^{N_S}) = \mathcal{O}(N_O + N_S \cdot 2^{N_S}) $$

In fact though, we must consider that we call `findValidGroup()` not always with
$N_S$ objects but increment the number of objects with every call, starting from
$1$ up to $N_S$.

We have shown above that:

$$\sum_{x = 1}^{N_S} {2^x} \leq 2 \cdot 2^{N_S} = \mathcal{O}(2^{N_S})$$

Therefore, the worst-case theoretical runtime complexity for one execution of
`processObjects()` is:

$$ T_{worst}(N_O, N_S) = (N_O - N_S) \cdot \mathcal{O}(1) + 2 \cdot
\mathcal{O}(2^{N_S}) = \mathcal{O}(N_O + 2^{N_S}) $$


#### The non-impact of the recursion

As we have seen in the description of the [algorithm flow](AlgorithmFlow.md),
`processObjects()` uses a Divide and Conquer strategy and, whenever a $valid$
stakeholder group is found, splits into two recursive branches. After removing
one object and one stakeholder, each branch processes one part of the remaining
objects and stakeholders.

Therefore, each recursive call of `processObjects()` operates at least one
object less compared to the parent call. In the worst case, the theoretical
runtime complexity of `processObjects()` is:

$$ T_{worst}(N_O, N_S) = N_O + 2^{N_S} + 2^{N_S - 1} + 2^{N_S - 2} + ... + 2^{1}
= \mathcal{O}(N_O + 2^{N_S}) $$

The runtime class of `processObjects()` and therefore the whole Stakeholder
Grouping algorithm remains $\mathcal{O}(N_O + 2^{N_S})$. The recursion does not
change the theoretical runtime complexity of the algorithm.

