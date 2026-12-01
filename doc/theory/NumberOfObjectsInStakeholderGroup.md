# Considerations on the number of objects in a stakeholder group

In this document, we will show that in the Stakeholder Grouping algorithm, for
any stakeholder group $G = (O_G, S_G)$ we find, the number of objects is never
greater than the number of stakeholders.

$$\vert O_G \vert \leq \vert S_G \vert$$

This also means that any stakeholder group we find cannot have more objects than
the total number of all stakeholders.

$$\vert O_G \vert \leq \vert \mathbb{S} \vert$$

This relationship comes about because as soon as we call `findValidGroup()` with 

 * a set of objects $O$ and 
 * a set of stakeholder $S$
 
where the number of objects is equal to the number of stakeholders,

$$\vert O \vert = \vert S \vert$$

we will **always** find a $valid$ stakeholder group

$$G = (O_G, S_G) \text{ with } O_G \in O_{in} \text{ and } S_G \in S_{in}$$

Because in `processObjects()`, we raise the number of objects in $O$ only by $1$
every time before we call `findValidGroup()`, can never find a stakeholder group
where the number of objects exceeds the number of stakeholders.

For the call to `findValidGroup()` with a set of objects $O$ and a set of
stakeholders $S$, this means that in all cases,

$$ \vert O \vert \leq \vert S \vert \text{ when calling } findValidGroup(O, S) $$

## Proof

We will show that whenever we call `findValidGroup()` with

 * a set of objects $O$ and 
 * a set of stakeholder $S$
 
where the number of objects is equal to the number of stakeholders,

$$ \vert O \vert = \vert S \vert $$

we will **always** find a $valid$ stakeholder group.

$$ G_{valid} = (O_G, S_G) \text{ with } O_G \in O_{in} \text{ and } S_G \in
S_{in}$$

Since it holds that the number of objects $\vert O \vert$ is equal to the number
of stakeholders $\vert S \vert$, there is a $complete$ stakeholder group:

$$G = (O, S)$$

We have to look at two cases:
 
  1. If the $G$ is also $minimal$, $G$ itself is $valid$.  $G_{valid}$
     = $G$ 
  2. If the $G$ is not $minimal$, a $valid$ subgroup $G_{valid}$ must exist
    among $O$ and $S$ because else, $G$ was $minimal$.

In both cases, there is a $valid$ among the objects and stakeholders $O$ and $S$
$\blacksquare$
