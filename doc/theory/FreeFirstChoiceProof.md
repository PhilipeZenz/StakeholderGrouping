# Mathematical proof of the Free-First-Choice property of a valid stakeholder group

This document contains the mathematical proof of the Free-First-Choice property
of a valid stakeholder group as appendix to the general description of [the
concept of stakeholder groups](StakeholderGroups.md).

## Definition of a stakeholder group

In general, a stakeholder group $G = (O, S)$ is a tuple that contains:

1. a set of objects $O$, where $\vert O \vert > 0$
2. a set of stakeholders $S$, where $\vert S \vert > 0$

A stakeholder group must meet two conditions:

1. Any of the stakeholders $S$ must have an interest in at least one object $o
   \in O$.
   
   $$\forall s \in S: I(s) \cap O \neq \lbrace \rbrace  $$

2. There must be no object $o$ in which no stakeholder $s \in  S$ is interested.

   $$\forall o \in O: \exists s \in S : o \in I(s)$$

**Note**: In the description of [the concept of stakeholder
groups](StakeholderGroups.md), we have given a third condition which is that no
stakeholder outside the group shall have an interest in an object inside the
group. This condition is required for the correctness of the Stakeholder
Grouping algorithm. It is not required though for concept of a stakeholder group
itself. In this document, we will regard a stakeholder group as the
highest-level unit that is not embedded in a specific context.

## Definition of a $valid$ stakeholder group

We call a stakeholder group $valid$ if it meets two additional conditions:

 1. The group must be $complete$, i.e., the number of objects inside the group
    must be greater or equal to the number of stakeholders inside the group:

$$ \vert O \vert \geq \vert S \vert $$

 2. The group must be $minimal$, i.e., there must be no $valid$ group among the
    objects and stakeholders of the group that has fewer objects:

$$ \nexists G_{sub} (O_{sub}, S_{sub}) : O_{sub} \subset O
	\text{, } S_{sub} \subset S \text{, } G_{sub} \text { is valid} $$

### Examples

The stakeholder groups with the following interest matrices are $incomplete$:

$$ \begin{array}{r|cc} \ s_1 & o_A & o_B \\
\ s_2 & o_A & o_B \\
\ s_3 & o_A & o_B \\
\end{array} \qquad \begin{array}{r|c} \ s_1 & o_A \\
\ s_2 & o_A \\
\end{array} \qquad $$

The following stakeholder groups are $not$ $minimal$:

$$ \begin{array}{r|ccc} \ s_1 & o_A & \color{red}{o_B} & \color{red}{o_C}\\
\ s_2 & o_A & \color{red}{o_B} & \color{red}{o_C} \\
\ s_3 & o_A &\\
\end{array} \qquad \begin{array}{r|ccc} \ s_1 & o_A & \color{red}{o_B} & \color{orange}{o_C}\\
\ s_2 & o_A \\
\ s_3 & o_A \\
\end{array} \qquad \begin{array}{r|cc} \ s_1 & o_A & \color{red}{o_B}\\
\ s_2 & o_A \\
\end{array} \qquad $$

The following stakeholder groups are $valid$:

$$ \begin{array}{r|ccc} \ s_1 & o_A & o_B & o_C\\
\ s_2 & o_A & o_B & o_C \\
\ s_3 & o_A & o_B \\
\end{array} \qquad \begin{array}{r|cc} \ s_1 & o_A & o_B\\
\ s_2 & o_A & o_B\\
\end{array} \qquad \begin{array}{r|c} \ s_1 & o_A \\
\end{array} \qquad $$

## The Free-First-Choice-Property

We will prove that for a $valid$ stakeholder group $G = (O, S)$, the following
sentence is true:

>Given, **one** arbitrary stakeholder $s_0 \in S$ chooses one of the objects
>$o_0 \in O$ within the group according to his interests, i.e. $o_0 \in
>I(s_0)$:
>
>No matter which stakeholder $s_0$ chooses and which object $o_0$ is chosen,
>there is always still a way for all the remaining stakeholders $S \setminus
>\lbrace s_0\rbrace$ to get one object $o \in O \setminus \lbrace o_0\rbrace$ according to their
>interests while no object is chosen more than once.

We call this property of a $valid$ stakeholder group the *Free-First-Choice*
property.

## Hall's marriage theorem

Our proof is based on *Hall's marriage theorem*. Adapted a stakeholder group $G
= (O, S$), Hall's marriage theorem says that a complete matching, i.e., a
distribution where each stakeholder $s \in S$ can get one object $o \in O$,
exists *exactly* whenever for all subsets of stakeholders $S_{sub} \subseteq S$,
the number of objects $\vert O_{sub} \vert, O_{sub} \subseteq O$ available to these
stakeholders is at least the number of stakeholders:

$$ \text{matching exists} \Longleftrightarrow \forall S_{sub} \subseteq S: \vert
S_{sub} \vert \leq \vert O_{sub} \vert = \vert I(S_{sub}) \vert $$

For the following $not$ $minimal$ stakeholder group, for example, Hall's
marriage theorem holds:

$$ \begin{array}{r|ccc} \ s_1 & o_A & o_B & o_C\\
\ s_2 & o_A & o_B & o_C \\
\ s_3 & o_A &\\
\end{array} $$

$$ \vert \lbrace s_1, s_2\rbrace  \vert = 2 \leq 3 =  \vert  \lbrace o_A, o_B, o_C\rbrace  \vert $$

$$ \vert \lbrace s_1, s_3\rbrace  \vert = 2 \leq 3 =  \vert  \lbrace o_A, o_B, o_C\rbrace  \vert $$

$$ \vert \lbrace s_3\rbrace  \vert = 1 \leq 1 =  \vert  \lbrace o_A\rbrace \vert $$

$$ \text{etc.} $$
 
For the following $not$ $minimal$ stakeholder group, for example, Hall's
marriage theorem does not apply:

$$ \begin{array}{r|ccc} \ s_1 & o_A & o_B & o_C\\
\ s_2 & o_A \\
\ s_3 & o_A \\
\end{array} $$

$$ \vert \lbrace s_2, s_3 \rbrace  \vert = 2 \not\leq 1 =  \vert \lbrace o_A \rbrace \vert $$

## Proof

The proof for the Free-First-Choice property has two parts:

1. By showing that *Hall's marriage theorem* always holds for a $valid$
stakeholder group, we prove that a complete matching is possible for $valid$
stakeholder group, in general.
2. By showing that *Hall's marriage theorem* still holds for a $valid$
   stakeholder group when one arbitrary stakeholder $s_0$ choses one object
   $o_0$ according to his interests, we eventually prove the Free-First-Choice
   property.

### Part 1

To prove that *Hall's marriage theorem* holds for a $valid$ stakeholder group $G
= (O, S)$, we must look at all possible subsets $S_{sub} \subseteq S$.

For the case that $S_{sub} = S$ and therefore $O_{sub} = O$, it is always given
that $\vert S_{sub} \vert \leq \vert O_{sub} \vert$ because this is just the
definition of a $complete$ stakeholder group.

Now, we assume, that in a $valid$ stakeholder group $G = (O, S)$, there was a
subset of stakeholders $S_{sub} \neq S$ where for the resulting subset of
objects $O_{sub}$, Hall's marriage theorem is violated, i.e.:

$$\vert S_{sub} \vert \gt \vert O_{sub} \vert$$

In general, none of the stakeholders $s_{sub} \in S_{sub}$ has an interest in
the remaining objects $O_{remaining} = O \setminus O_{sub}$. Therefore, the
remaining stakeholders $S_{remaining} = S \setminus S_{sub}$ must have an
interest in the objects $O_{remaining}$, because there must be no object in a
stakeholder group in which no stakeholder is interested.

We know that:

$$ \vert S_{sub} \vert + \vert S_{remaining} \vert = \vert S \vert $$

Also, we know that:

$$ \vert O_{sub} \vert + \vert O_{remaining} \vert = \vert O
\vert $$

Because we regard a $complete$ stakeholder group, we also know that:

$$ \vert S \vert \leq \vert O \vert $$

It follows that:

$$ \vert S_{sub} \vert + \vert S_{remaining} \vert \leq \vert O_{sub} \vert + \vert
O_{remaining} \vert $$

Because $\vert S_{sub} \vert \gt \vert O_{sub} \vert$, we conclude that:

$$ \vert S_{remaining} \vert \lt \vert O_{remaining} \vert $$

We observe, that there is a $complete$ stakeholder group $G_{remaining} =
(O_{remaining}, S_{remaining})$.

 * If $G_{remaining}$ was a $minimal$ stakeholder group, it was also a $valid$
   stakeholder group.
 * If $G_{remaining}$ was not a $minimal$ stakeholder group, it instead
   contained a $valid$ stakeholder group.

In both cases, if there was a subset of stakeholders $S_{sub}$ for which Hall's
theorem was violated, this meant that the original stakeholder group $G$ was not
$valid$ because it was not $minimal$ and instead contained a $valid$ stakeholder
group.

### Part 2

Until here, we have proved that for a $valid$ stakeholder group, there is always
the possibility for a complete matching where each stakeholder can receive one
object according to his interests. We have not yet shown though that this is
also the case if any first stakeholder chooses freely.

Again, we look at subsets of the stakeholders in a group and examine the special
case that after choosing a real subset of stakeholders $S_{sub} \subset S$, the
number of objects $\vert O_{sub} \vert$ is equal to the number of stakeholders.

$$\vert S_{sub} \vert = \vert O_{sub} \vert$$

With the same argumentation as above, this brings us to the conclusion, that

$$\vert S_{remaining} \vert \leq \vert O_{remaining} \vert$$

Again, there is a $complete$ stakeholder group $G_{remaining} = (O_{remaining},
S_{remaining})$ that is either $valid$ or contains a $valid$ subgroup.

We see, that if for any subset of stakeholders $S_{sub} \subset S$ the number of
objects available to these stakeholders is lesser or equal to the number of
stakeholders, the original stakeholder group is not $valid$. Therefore, we
deduce that in a $valid$ stakeholder group, for any subset of stakeholders
$S_{sub} \subset S$, it holds that:

$$\vert S_{sub} \vert < \vert O_{sub} \vert$$

We remove now one arbitrary stakeholder $s_0 \in S$ and one arbitrary object
$o_0 \in O$ and look at all subgroups of the remaining stakeholders again.

If $o_0 \notin O_{sub}$, nothing is changed about the relation:

$$\vert S_{sub} \vert < \vert O_{sub} \vert$$

If $o_0 \in O_{sub}$, we have one object less:

$$\vert S_{sub} \vert \leq \vert O_{sub} \vert$$

In both cases, after removing one object and one stakeholder, the Hall's
marriage theorem still holds. Therefore, a complete matching is still possible
after one free first choice $\blacksquare$