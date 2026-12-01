# Considerations on regarded and discarded objects

For the discussion of the algorithmic runtime complexity of `processObjects()`,
it is important to understand for how many different objects $o \in \mathbb{O}$
`findValidGroup()` is called.

The set of objects $\mathbb{O}$ refers to *all* objects in the Stakeholder
Object Assignment Problem. These are the objects that are put into the initial
call of `processObjects()`. They are not necessarily propagated to all recursive
calls of `processObjects()`.

## Definitions

For the coming explanations, it is essential to understand that during one call
of `processObjects()`, an object $o \in \mathbb{O}$ can only be seen one time
because we only iterate once over all objects. We may see an object again within
a recursive call though. At the same time, it may be that we see an object for
the first time in a recursive call. There is no guarantee that in the initial
call, we will see all objects because if we find a $valid$ stakeholder group
earlier, the initial call terminates and the execution is continued within the
recursive branches.

### Discarded and regarded objects

We define two sets:

First,

$$\mathbb{O}_{discarded} \subseteq \mathbb{O}$$ 

is the global set of objects that we discard when we see for the first time
because no (more) stakeholder has an interest in them. For these objects,
`findValidGroup()` is never called.

Second,

$$\mathbb{O}_{regarded} \subseteq \mathbb{O}$$

on the other hand is the set of objects in which at least one stakeholder
interested when we see them for the first time. For these objects,
`findValidGroup()` is called.

It is evident that:

$$ \mathbb{O}_{regarded} \cap  \mathbb{O}_{discarded } = \lbrace \rbrace  $$

### Chosen and orphaned objects

$\mathbb{O}_{regarded}$ subdivides again into two sets:

First,

$$\mathbb{O}_{chosen} \subseteq \mathbb{O}_{regarded}$$

is the set of objects that were regarded and finally assigned to a stakeholder.

Second, 

$$\mathbb{O}_{orphaned} \subseteq \mathbb{O}_{regarded}$$

is the set of objects that were considered as candidates but eventually were not
assigned to a stakeholder.


When the algorithm terminates, it holds that:

$$ \vert \mathbb{O}_{chosen} \vert + \vert \mathbb{O}_{orphaned} \vert = \vert
\mathbb{O}_{regarded} \vert $$

$$ \mathbb{O}_{chosen} \cap  \mathbb{O}_{orphaned} = \lbrace \rbrace  $$

and

$$ \vert \mathbb{O}_{chosen} \vert \leq \vert \mathbb{S} \vert$$

## Claim

We will show now that $\vert \mathbb{O}_{orphaned} \vert$ is always $0$, and
therefore it holds that:

$$ \vert \mathbb{O}_{chosen} \vert = \vert \mathbb{O}_{regarded} \vert$$

and

$$ \vert \mathbb{O}_{regarded} \vert \leq \vert \mathbb{S} \vert$$

This means that any object $o \in \mathbb{O}$, for which `findValidGroup()` is
called at least once, will eventually be assigned to a stakeholder and will be
part of the final solution, if a solution is found.

## Proof

Whenever we find a $valid$ stakeholder group $G = (O_G, S_G)$, we assign one
object $o_0 \in O_G$ to one stakeholder.

### Operating on the group objects

One recursive call of `processObjects()` operates on the objects of the group
without the chosen object: 

$$ O_G \setminus o_0 $$

For these objects, we already know that they will all be assigned to stakeholder
because they are in a $valid$ stakeholder group. When this recursive branch
returns, all objects $\in O_G$ have become a member of 

$$ \mathbb{O}_{chosen} $$

and therefore can never become a part of 

$$\mathbb{O}_{orphaned}$$

### Operating on the remaining objects

Another recursive call of `processObjects()` operates on the remaining
objects outside the group:

$$ \mathbb{O}_{remaining} = (\mathbb{O} \setminus \mathbb{O}_{discarded})
\setminus O_G $$ 

Here, we can imagine two ways how an already regarded object 

$$o_{regarded} \in \mathbb{O}_{remaining}, \in \mathbb{O}_{regarded}$$

could not become a member of

$$\mathbb{O}_{chosen}$$

First, 

when iterating over all objects in the recursive call of `processObjects()`,
we might find that all stakeholders have abandoned their interest in
$o_{regarded}$. In this case, we would eventually explicitly discard an already
regarded object.

Second,

when iterating over all objects in the recursive call of `processObjects()`, we
might just not see $o_{regarded}$ again before we find a solution to the
Stakeholder Object Assignment Problem. We will show that both cases cannot
occur.

### Case 1: Discard of an already regarded object

Whenever during the iteration over the objects in `processObjects()` we come to
an object $o_{current}$ and find a valid $valid$ stakeholder group $G = (O_G,
S_G)$ with $o_{current} \in O_G$, all stakeholders $S_G$ revoke their interest
in all objects $\in \mathbb{O}_{remaining}$. 

We assume that after the revocation of the interests, there was an object
$o_{orphaned}$ in which no more stakeholder is interested. This meant that the
only stakeholders interested in $o_{orphaned}$ were the stakeholders $S_G$. 

In this case though, we could have formed a $valid$ stakeholder group with the
same stakeholders earlier by just taking $o_{orphaned}$ instead of
$o_{current}$:

$$ G' = ((O_G \setminus \lbrace o_{current} \rbrace) \cup \lbrace o_{orphaned}
\rbrace, S_G) $$

We conclude that whenever we find a $valid$ stakeholder group and stakeholders
revoke their interest in the objects $\in \mathbb{O}_{remaining}$, for each
object, there is still at least one stakeholder interested in it.

The number of interests in an object $\in \mathbb{O}_{remaining}$ can never fall
to $0$. Therefore, it can never happen that we see an already regarded object
for which all stakeholders have abandoned their interest $\blacksquare$

### Case 2: Never seeing a regarded object again

As already stated above, for a particular recursive call of `processObjects()`,
we have no guarantee that we will see an object $\in \mathbb{O}_{regarded}$
again before we find a $valid$ stakeholder group and proceed to the next
recursion level. 

However, then we could still see this object again in a deeper recursion level
because if it does not become part of $valid$ stakeholder group, it remains in
$\mathbb{O}_{remaining}$.

 We have shown in the [considerations on the number of objects in a stakeholder
 group](NumberOfObjectsInStakeholderGroup.md), that whenever we call
 `findValidGroup()` with the objects $O$ and stakeholders $S$, we *always* find
 a $valid$ stakeholder group if it holds that $\vert O \vert = \vert S \vert$,
 i.e. the number of objects is equal to the number of stakeholders.
 
 Therefore, we can conclude that whenever we find a valid stakeholder group $G =
 (O_G, S_G)$, the number of objects within the stakeholder group $\vert O_G
 \vert$ and the number of regarded objects outside the stakeholder group
 $\mathbb{O}_{regarded} \setminus O_G$ cannot be larger than the total number of
 stakeholders in the specific call of `processObjects()`:

 $$ \vert \mathbb{O}_{regarded} \setminus O_G\vert + \vert O_G \vert \leq \vert S
 \vert $$

 Thus, we cannot find a solution where each stakeholder receives one object
 before looking at all objects in $\mathbb{O}_{regarded} \setminus
 \mathbb{O}_{chosen}$ again $\blacksquare$

 
