# StagedVector

A `StagedVector` is a special collection type that has been developed to store
incomplete stakeholder groups with the function `findValidGroup()` of the
Stakeholder Grouping algorithm.

## Context

In `findValidGroup()`, we have to store incomplete stakeholder groups ordered by
the number of stakeholders. Because the possible number of stakeholders is quite
limited in Stakeholder Grouping, the ordering was implemented using a bucket
sort like mechanism with a separate bucket for each number of stakeholders than
can occur in a stakeholder group. This layout allows an ordered iteration over
all groups without additional effort for sorting or reorganizing.

$$ \begin{array}{c|ccccccccc} \  \text{groups with 2 stakeholder} &G_2 &G_3 \\
\  \text{groups with 3 stakeholder} &G_1 &G_4 \\
\  \text{groups with 4 stakeholder} &G_0 \\
\end{array} $$

## Requirements

For the buckets themselves, special collection type was required that had to
fulfil the following properties:

### 1. Dynamic resizing

Since we do not know before how many incomplete groups we are going to find for
each possible number of stakeholders, we need a collection that dynamically can
grow in size. Allocating the maximum possible size for each bucket would be very
inefficient because for many buckets, we may eventually find out that they do
not even contain one element.

### 2. Adding elements during the iteration

Since in `findValidGroup()`, we discover new incomplete stakeholder groups while
iterating over existing incomplete stakeholder groups, we need to be able to add
elements to the buckets during the iteration. These elements shall become
visible only when the iteration ends though.

A `std::vector` does not fulfil this requirement because the iterators can
become invalid when the capacity is reached and a new memory section is
allocated after a call to `push_back()`.

### 3. Continuous memory layout

For fast iteration over the incomplete groups, we want them to be stored in a
continuous memory section.

A `std::list` therefore does not fulfil the requirements.

### 4. Deleting elements during the iteration

In `findValidGroups()`, during the iteration over the incomplete groups, for the
pruning mechanisms described in the [algorithm
flow](../theory/AlgorithmFlow.md), we have to remove some of the incomplete
groups from the further processing.

While we could just mark and skip these groups whenever we see them, physically
removing them from the iteration brings a performance benefit and has showed to
be essential to limit the memory usage to an agreeable amount.

## Implementation

The given requirements have been fulfilled with the implementation of
`StagedVector`.

### Committed and new area

A `StagedVector` manages two areas in one continuous memory block, the
**committed area** and the **new area**.

1. Iterations are always only over the committed area.
2. Items added during the iteration are added to the new area.
3. When `commit()` is called after an iteration, the end of the committed area
   is extended to the end of the new area.

#### Example

We begin the iteration over the committed area. The vertical line marks the end
of the committed area:

$$\Large \begin{array}{ccc|c} \  G_1 & G_2 & G_3 & \rule{1em}{0.4pt} \end{array} $$

During the iteration, we add another group to the new area:

$$\Large \begin{array}{ccc|c} \ G_1 & G_2 & G_3 & \color{lightgray}{G_4}
\end{array} $$

After the call to `commit()`, the committed area is extended:

$$\Large \begin{array}{cccc|} \  G_1 &G_2 &G_3 & G_4 \end{array} $$

### Reallocations

For a dynamic sized collection in a continuous memory block, we need a
reallocation mechanism that reserves a new memory block once the capacity is
reached. To avoid that the reallocation invalidates the iterators during an
iteration, when reallocating, we first move only the items from the new area.
The items from the committed area are only moved after `commit()`.

#### Example

We begin the iteration over the committed area. The capacity is already reached,
i.e., no more item can be added. The vertical line marks the end of the
committed area:

$$\Large \begin{array}{ccc|} \  G_1 &G_2 &G_3 & \end{array} $$

During the iteration, we add another group to the `StagedVector`. We reallocate
and put only the new objects into the new memory:

$$\Large \begin{array}{ccc|c} \  G_1 &G_2 &G_3\\
\  \rule{1em}{0.4pt} & \rule{1em}{0.4pt}  & \rule{1em}{0.4pt} & \color{lightgray}{G_4} \end{array} $$

After the call to `commit()`, we move all groups to the new memory. The old
memory is deallocated after this.

$$\Large \begin{array}{cccc|} \  \rule{1em}{0.4pt} & \rule{1em}{0.4pt} & \rule{1em}{0.4pt} \\
\  G_1 &G_2 &G_3 & G_4 \end{array} $$

### Deletions

For the deletion of an element, we define another area, the **deleted area**, which
comes at the very beginning of the continuous memory block. 

Whenever we decide during the iteration that a group shall be removed, we
overwrite this group with the first group after the deleted area. In the next
iteration, we start only after the end of the deleted area and have all relevant
groups in a continuous memory block. 

This mechanism may change the order of the relevant groups. `StagedVector` is
not required to be an ordered collection though.

#### Example

We begin the iteration over the committed area. The first vertical line marks
the end of the deleted area, the second the end of the committed area:

$$\Large \begin{array}{|ccc|c} \  G_1 &G_2 &G_3 & \rule{1em}{0.4pt} \end{array} $$

During the iteration, we want to delete $G_2$. $G_2$ is replaced by the first
element after the deleted area, $G_1$:

$$\Large \begin{array}{c|cc|c} \ \rule{1em}{0.4pt} &G_1 &G_3 & \rule{1em}{0.4pt} \end{array} $$

The next iteration starts at the end of the deleted area:

$$\Large \begin{array}{|cc|c} \ G_1 &G_3 & \rule{1em}{0.4pt} \end{array} $$

#### Optimization of memory usage

To optimize the memory usage of a `StagedVector`, during reallocations, the
total size of the memory can also be reduced by not considering the deleted area
for the new memory block. Also, reallocations can not only be triggered by
adding, but also by removing elements.

For further optimization of the memory usage, another mechanism has been
implemented that adds new objects first by writing to the deleted area before
increasing the size of the committed area. This mechanism does only work though
if after each iteration, `commit()` is called and the area before the current
element is not being accessed during an iteration. Therefore, this is a very
context-sensitive mechanism.