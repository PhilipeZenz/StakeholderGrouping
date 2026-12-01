# Mathematical Definition of the Stakeholder Object Assignment Problem

This document contains the mathematical definition of the Stakeholder Object
Assignment Problem, the mathematical problem that is solved by the Stakeholder
Grouping algorithm.

## Preconditions

First, we have a set of objects $\mathbb{O}$. 

Each object $o \in \mathbb{O}$ is assigned a rating $r(o)$.

The ratings $r(o)$ may be elements of any totally ordered commutative semigroup
$(M, +, \leq)$, where 

 * the addition is associative and commutative, 
 * $\leq$ is a total order and 
 * the addition is compatible with the ordering relation:

$$ \forall a, b, c \in M: a \leq b \Rightarrow a + c \leq b + c $$


Second, we have a set of stakeholders $\mathbb{S}$. 

Each stakeholder $s \in \mathbb{S}$ has a set of interests $I(s)$ in one or more
of the objects:

$$ \forall s \in \mathbb{S}: I(s) \subseteq \mathbb{O} \text{ and } \vert I(s)
\vert \neq 0 $$

>**Note**: Throughout this entire documentation, $\mathbb{O}$ refers to *all*
>objects in the Stakeholder Object Assignment Problem while $O$ may refer to any
>subset of $\mathbb{O}$. In the same way, $\mathbb{S}$ refers to *all* objects
>in the Stakeholder Object Assignment Problem while $S$ may refer to any subset
>of $\mathbb{S}$

## Question

The question addressed by the Stakeholder Object Assignment Problem is:

How can each stakeholder $s \in \mathbb{S}$ choose *exactly one* object $o \in
\mathbb{O}$ so that the sum of the ratings of all chosen objects is maximized,
and no object is chosen more than once?

For the mathematical definition of the question, we define the function

$$ choice(s) $$

as **decision variable** which returns the object that the stakeholder $s \in
\mathbb{S}$ chooses.

Therefore, it must hold that 

$$ \forall s \in \mathbb{S}: choice(s) \in \mathbb{O} $$

Using the definition of the $choice$ function, we formulate the Stakeholder
Object Assignment Problem as an **optimization problem** where the following
**objective function** shall be maximized:

$$ max \sum_{x = 1}^{\vert \mathbb{S} \vert} {r(choice(s_x))} $$

With the constraint that each stakeholder chooses a different object, i.e., as
many different objects must be chosen as there are stakeholders:

$$ \vert \bigcup_{x=1}^{\vert \mathbb{S} \vert} (choice(s_x)) \vert = \vert
\mathbb{S} \vert $$ 

And the constraint that each stakeholder choses an object according to his
interests:

$$ \forall s \in \mathbb{S} : choice(s) \in I(s) $$