# Iteration strategies in `processObjects()`

In this document, we discuss two strategies for the iteration over the objects
in the function `processObjects()` of the Stakeholder Grouping algorithm
implementation. These strategies include:

 * the handling of objects in which no stakeholder is interested
 * the recursive calls to `processObjects()` 

As we have seen in the description of the [algorithm
flow](../theory/AlgorithmFlow.md), once a $valid$ stakeholder group $G = (O_G,
S_G)$ was found, `processObjects()` starts two recursive branches:

1. One branch operates on the remaining objects $O \setminus O_G$ and
   stakeholders $S \setminus S_G$ that are not part of the group.
1. The other branch operates on the objects $O_G \setminus {o_0}$ and
   stakeholders $S_G \setminus {s_0}$ within the found $valid$ stakeholder
   group, after one object $o_0 \in O_G$ has been assigned to one stakeholder
   $s_0 \in S_G$.


## Strategy 1: Deactivating objects

In a first attempt, the iteration over the objects in `processObjects()` was
realized without physically removing objects from the data array. Instead,
objects in which no stakeholder is interested were just deactivated by setting
the object ID at the given array index to `-1` and ignoring them when seeing
them again in a recursive call of `processObjects()` or in `findValidGroups()`.

For the recursive iteration over the remaining objects within a $valid$
stakeholder group, a new array was created. For the recursion branch operating
on the remaining objects outside the group, the group objects were set to `-1`
as well.

### Example

In the following example, the numbers refer to the object IDs. The objects are
sorted by their rating. The arrow shows the current iteration position.

Some stakeholders are interested in the objects $7$ and $1$:

$$\Large \begin{array}{cccccccccc} \  \underset{\uparrow}{7} &1 &6 &4 &0 &3 &2
&5 &9 &8 \end{array} $$

$$\Large \begin{array}{cccccccccc} \ 7 & \underset{\uparrow}{1} &6 &4 &0 &3 &2
&5 &9 &8 \end{array} $$

No stakeholder is interested in the object $6$. We deactivate the object by
setting the object ID to `-1`:

$$\Large \begin{array}{cccccccccc} \  7 &1 & \underset{\uparrow}{6} &4 &0 &3 &2
&5 &9 &8 \end{array} $$

$$\Large \begin{array}{cccccccccc} \  7 &1 & \underset{\uparrow}{-} &4 &0 &3 &2
&5 &9 &8 \end{array} $$

Some stakeholders are interested in the object $4$:

$$\Large \begin{array}{cccccccccc} \  7 &1 & - & \underset{\uparrow}{4} &0 &3 &2
&5 &9 &8 \end{array} $$

No stakeholder is interested in the object $0$. We deactivate the object by
setting the object ID to `-1`:

$$\Large \begin{array}{cccccccccc} \  7 &1 & - &4 &  \underset{\uparrow}{0} &3
&2 &5 &9 &8 \end{array} $$

$$\Large \begin{array}{cccccccccc} \  7 &1 & - &4 &  \underset{\uparrow}{-} &3
&2 &5 &9 &8 \end{array} $$

We find a $valid$ stakeholder group $G = (O_G, S_G)$ with $O_G = \lbrace 1, 4, 3\rbrace$.

$$\Large \begin{array}{cccccccccc} \ 7 &1 & - &4 & - & \underset{\uparrow}{3} &2
&5 &9 &8 \end{array} $$

#### Recursive call with remaining objects outside the group

We deactivate all objects $O_G$ in the array and call `processObjects()`
recursively on the remaining objects. Objects with an object ID of `-1` are
ignored in the recursive call.

$$\Large \begin{array}{cccccccccc} \ \underset{\uparrow}{7} & - & - & - & - & -
&2 &5 &9 &8 \end{array} $$

#### Recursive call with group objects

We create a new array with the objects of the stakeholder group (after one
object has been assigned) and call `processObjects()` recursively:

$$\Large \begin{array}{cc} \ \underset{\uparrow}{4} &3 \end{array} $$



### Evaluation

This approach proved to be very fast with regard to the execution time. However,
it had negative consequences for the memory usage. 

From the logical perspective, we know that `findValidGroup()` is [never called
with more objects than
stakeholders](../theory/NumberOfObjectsInStakeholderGroup.md). With deactivated
objects, the passed object array though could physically contain much more
objects than the number of stakeholders the function was called with. 

This meant that the required range of the [bit set](BitSets.md) to store the
objects in a stakeholder group (`struct StakeholderGrouping::Group`) became
dependent on the total number of objects instead of the number of stakeholders.
In scenarios with many thousands of objects, many gigabytes of memory were used
for `BitSetDynamic` objects with underlying arrays of many `unsigned long long
int`.

## Strategy 2: Reorganizing objects

To avoid the memory usage problem explained above, another strategy was chosen
where deactivated objects cannot bloat the amount of data passed to
`findValidGroups()` and relevant objects are placed next to each other in one
continuous block of memory. 

### Array sections

For this strategy, the total array of objects was distributed into 4 sections
with moving boundaries.

1. The **group** section ($G$) contains objects within a $valid$ stakeholder
   group.
2. The **regarded** section ($R$) contains objects that we have already seen but
   not yet identified to be part of a $valid$ stakeholder group.
3. The **void** section ($V$) contains unused data
4. The **new** section ($N$) contains the objects that we did not yet regard.

### Iteration process

When the algorithm starts, the new section spans over the whole array of
objects. All other sections have an initial size of $0$.

For the iteration, the following rules apply:
1. Whenever we find a new object in which at least one stakeholder is
   interested, we add it to the end of the regarded section. By doing so, we
   increase the size of the regarded section and decrease the size of the new
   section by $1$.
    * If the void section has still a length of $0$, the object is overwritten
      by itself. In fact, only the boundaries of the regarded and new section
      change.
    * If the void section has a length $> 0$, the first object of the void
      section is overwritten, which is unused anyhow. In this case, the void
      section shifts to the right by $1$.

2. Whenever we find a new object in which no stakeholder is interested, we
   extend the void section by $1$ so that it contains this object.

3. Whenever we come to the beginning of the void section, we skip the whole
   section and go to the first object of the new section.
   
4. When we find a $valid$ group, we partition the objects within the regarded
   section. The objects within the group come first and form the group section.

### Example

In the following example, the numbers refer to the object IDs. The objects are
sorted by their rating. The arrow shows the current iteration position and the
letters indicate to which section each element of the array belongs.

Some stakeholders are interested in the objects $7$ and $1$. For both objects,
we grow the regarded section $R$:

$$\Large \begin{array}{cccccccccc} \ \underset{\uparrow}{\underset{N}{{7}}} &
\underset{N}{1} & \underset{N}{6} & \underset{N}{4} & \underset{N}{0} &
\underset{N}{3} & \underset{N}{2} & \underset{N}{5} & \underset{N}{9} &
\underset{N}{8} \end{array} $$

$$\Large \begin{array}{c|ccccccccc} \  \underset{\uparrow}{\underset{R}{{7}}} &
\underset{N}{1} & \underset{N}{6} & \underset{N}{4} & \underset{N}{0} &
\underset{N}{3} & \underset{N}{2} & \underset{N}{5} & \underset{N}{9} &
\underset{N}{8} \end{array} $$

$$\Large \begin{array}{c|ccccccccc} \ \underset{R}{{7}} &
\underset{\uparrow}{\underset{N}{1}} & \underset{N}{6} & \underset{N}{4} &
\underset{N}{0} & \underset{N}{3} & \underset{N}{2} & \underset{N}{5} &
\underset{N}{9} & \underset{N}{8} \end{array} $$

$$\Large \begin{array}{cc|cccccccc} \underset{R}{{7}} &
\underset{\uparrow}{\underset{R}{1}} & \underset{N}{6} & \underset{N}{4} &
\underset{N}{0} & \underset{N}{3} & \underset{N}{2} & \underset{N}{5} &
\underset{N}{9} & \underset{N}{8} \end{array} $$

No stakeholder is interested in the object $6$. We grow the void section $V$:

$$\Large \begin{array}{cc|cccccccc} \ \underset{R}{{7}} & \underset{R}{1} &
\underset{\uparrow}{\underset{N}{6}} & \underset{N}{4} & \underset{N}{0} &
\underset{N}{3} & \underset{N}{2} & \underset{N}{5} & \underset{N}{9} &
\underset{N}{8} \end{array} $$

$$\Large \begin{array}{cc|c|ccccccc} \ \underset{R}{{7}} & \underset{R}{1} &
\underset{\uparrow}{\color{lightgray}{\underset{V}{6}}} & \underset{N}{4} &
\underset{N}{0} & \underset{N}{3} & \underset{N}{2} & \underset{N}{5} &
\underset{N}{9} & \underset{N}{8} \end{array} $$

Some stakeholders are interested in the object $4$. We grow the regarded section
$R$:

$$\Large \begin{array}{cc|c|ccccccc} \ \underset{R}{{7}} & \underset{R}{1} &
\color{lightgray}{\underset{V}{6}} & \underset{\uparrow}{\underset{N}{4}} &
\underset{N}{0} & \underset{N}{3} & \underset{N}{2} & \underset{N}{5} &
\underset{N}{9} & \underset{N}{8} \end{array} $$

$$\Large \begin{array}{ccc|c|cccccc} \  \underset{R}{{7}} & \underset{R}{1} &
\underset{R}{4} & \underset{\uparrow}{\color{lightgray}{\underset{V}{4}}} &
\underset{N}{0} & \underset{N}{3} & \underset{N}{2} & \underset{N}{5} &
\underset{N}{9} & \underset{N}{8} \end{array} $$

No stakeholder is interested in the object $0$. We grow the void section $V$:

$$\Large \begin{array}{ccc|c|cccccc} \   \underset{R}{{7}} & \underset{R}{1} &
\underset{R}{4} & \color{lightgray}{\underset{V}{4}} &
\underset{\uparrow}{\underset{N}{0}} & \underset{N}{3} & \underset{N}{2} &
\underset{N}{5} & \underset{N}{9} & \underset{N}{8} \end{array} $$

$$\Large \begin{array}{ccc|cc|ccccc} \  \underset{R}{{7}} & \underset{R}{1} &
\underset{R}{4} & \color{lightgray}{\underset{V}{4}} &
\underset{\uparrow}{\color{lightgray}{\underset{V}{0}}} & \underset{N}{3} &
\underset{N}{2} & \underset{N}{5} & \underset{N}{9} & \underset{N}{8}
\end{array} $$

Some stakeholders are interested in the object $3$. We grow the regarded section
$R$:

$$\Large \begin{array}{ccc|cc|ccccc} \ \underset{R}{{7}} & \underset{R}{1} &
\underset{R}{4} & \color{lightgray}{\underset{V}{4}} &
\color{lightgray}{\underset{V}{0}} & \underset{\uparrow}{\underset{N}{3}} &
\underset{N}{2} & \underset{N}{5} & \underset{N}{9} & \underset{N}{8}
\end{array} $$

$$\Large \begin{array}{cccc|cc|cccc} \  \underset{R}{{7}} & \underset{R}{1} &
\underset{R}{4} & \underset{R}{3} & \color{lightgray}{\underset{V}{0}} &
\underset{\uparrow}{\color{lightgray}{\underset{V}{3}}} & \underset{N}{2} &
\underset{N}{5} & \underset{N}{9} & \underset{N}{8} \end{array} $$

We find a $valid$ stakeholder group $G = (O_G, S_G)$ with $O_G = \lbrace 1, 4, 3\rbrace$.
The regarded section is partitioned, the objects $O_G$ form the group section
$G$:

$$\Large \begin{array}{ccc|c|cc|cccc} \ \underset{G}{{1}} & \underset{G}{4} &
\underset{G}{3} & \underset{R}{7} & \color{lightgray}{\underset{V}{0}} &
\color{lightgray}{\underset{V}{3}} & \underset{N}{2} & \underset{N}{5} &
\underset{N}{9} & \underset{N}{8} \end{array} $$

#### Recursive call with remaining objects outside the group

We call `processObjects()` recursively on all objects but the ones in the group
section. The object $7$ is already in the regarded section $R$, we only check
whether we find a $valid$ group.

$$\Large \begin{array}{c|cc|cccc} \  \underset{\uparrow}{\underset{R}{7}} &
\color{lightgray}{\underset{V}{0}} & \color{lightgray}{\underset{V}{3}} &
\underset{N}{2} & \underset{N}{5} & \underset{N}{9} & \underset{N}{8}
\end{array} $$

Once we arrive at the beginning of the void section $V$, we immediately move to
the beginning of the new section $N$:

$$\Large \begin{array}{c|cc|cccc} \  \underset{R}{7} &
\underset{\uparrow}{\color{lightgray}{\underset{V}{0}}} &
\color{lightgray}{\underset{V}{3}} & \underset{N}{2} & \underset{N}{5} &
\underset{N}{9} & \underset{N}{8} \end{array} $$

$$\Large \begin{array}{c|cc|cccc} \  \underset{R}{7} &
\color{lightgray}{\underset{V}{0}} & \color{lightgray}{\underset{V}{3}} &
\underset{\uparrow}{\underset{N}{2}} & \underset{N}{5} & \underset{N}{9} &
\underset{N}{8} \end{array} $$

#### Recursive call with group objects

We call `processObjects()` recursively on the remaining objects of the group
(after one object has been assigned). All objects are treated as regarded $R$:

$$\Large \begin{array}{cc} \ \underset{\uparrow}{\underset{R}{4}} &
\underset{R}{3} \end{array} $$

### Evaluation

While the reorganizing of objects itself showed to be slightly slower than just
skipping deactivated objects, this strategy allows `findValidGroup()` to be
called with an array of objects that does not contain irrelevant objects and
therefore does not contain more objects than the number of stakeholders in the
call. Due to this, smaller bit sets could be used for the representation of the
objects in a stakeholder group what eventually brought an improvement both for
the execution time and the memory usage.