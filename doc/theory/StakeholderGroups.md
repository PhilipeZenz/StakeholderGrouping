# The concept of stakeholder groups

This document gives a brief overview over the concept of a **stakeholder group**
on which the Stakeholder Grouping algorithm is based. Understanding the
properties of a stakeholder group is essential for understanding the Stakeholder
Grouping algorithm.

## Definition

We assume that in the context of the Stakeholder Object Assignment Problem, 

 * $\mathbb{O}$ is the set of *all* objects
 * $\mathbb{S}$ is the set of *all* stakeholders

A stakeholder group $G = (O, S)$ is a tuple that contains:

 * a subset of all objects $O \subseteq \mathbb{O}$ with at least one object
   $(\vert O \vert > 0)$
 * a subset of all stakeholders $S \subseteq \mathbb{S}$ with at least one
   stakeholder $(\vert S \vert > 0)$

For the Stakeholder Grouping algorithm, we require a stakeholder group to
contain exactly these stakeholders $S$ who are interested in the objects $O$.
This means that neither there can be a stakeholder outside the group that has an
interest in an object inside the group,

$$ \forall s \in \mathbb S, s \notin S: I(s) \cap O = \lbrace \rbrace $$

nor there can be a stakeholder inside the group that has no interest in any of
the objects inside the group.



$$ \forall s \in \mathbb S, s \in S: I(s) \cap O \neq \lbrace \rbrace $$

Due to that condition the subset of objects $O \subset \mathbb{O}$ chosen for a
stakeholder group defines exactly which stakeholders $S \subset \mathbb{S}$ will
be part of the group.

## $Valid$ Stakeholder Groups

We call a stakeholder group $valid$ if it meets two additional conditions:

 1. The group must be $complete$, i.e., the number of objects inside the group
    must be greater or equal to the number of stakeholders inside the group:

$$ \vert O \vert \geq \vert S \vert $$

 2. The group must be $minimal$, i.e., there must be no $valid$ group among the
    objects and stakeholders of the group that has fewer objects:

$$ \nexists G_{sub} (O_{sub}, S_{sub}) : O_{sub} \subset O
	\text{, } S_{sub} \subset S \text{, } G_{sub} \text { is valid} $$

### Examples

$$ \begin{array}{r|cc} \ s_1 & o_A & o_B \\
G_{incomplete} = \ s_2 & o_A & o_B \\
                 \ s_3 & o_A &\\
\end{array} \qquad \begin{array}{r|ccc} \ s_1 & o_A & \color{red}{o_B} & \color{red}{o_C} \\
G_{not minimal} = \ s_2 & o_A & \color{red}{o_B} & \color{red}{o_C} \\
                 \ s_3 & o_A &\\
\end{array} \qquad \begin{array}{r|cc} \ s_1 & o_A & o_B & o_C \\
G_{valid} = \ s_2 & o_A & o_B & o_C \\
            \ s_3 & o_A & o_B\\
\end{array} \qquad $$

## The Free-First-Choice property

A $valid$ stakeholder group has the following property:

>Given, **one** arbitrary stakeholder $s_0 \in S$ chooses one of the objects
>$o_0 \in O$ within the group according to his interests, i.e. $o_0 \in
>I(s_0)$:
>
>No matter which stakeholder $s_0$ chooses and which object $o_0$ is chosen,
>there is always still a way for all the remaining stakeholders $S \setminus
>\lbrace s_0\rbrace$ to get one object $o \in O \setminus \lbrace o_0\rbrace$ according to their
>interests while no object is chosen more than once.

[Mathematical proof for the Free-First-Choice property of a valid stakeholder
group](FreeFirstChoiceProof.md)


Based on the Free-First-Choice property, the Stakeholder Grouping algorithm
works by identifying stakeholder groups among all objects $\mathbb{O}$ and all
stakeholders $\mathbb{S}$. Whenever a $valid$ stakeholder group is found, one
object can be safely assigned to one stakeholder without the risk that due to
this choice, another stakeholder will not be able to get an object at all.
