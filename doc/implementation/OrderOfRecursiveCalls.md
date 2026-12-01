# Considerations on the order of recursive calls of `processObjects()`

As we have seen in the description of the [algorithm
flow](../theory/AlgorithmFlow.md), once a $valid$ stakeholder group $G = (O_G,
S_G)$ was found, `processObjects()` starts two recursive branches:

1. One branch operates on the remaining objects $O \setminus O_G$ and
   stakeholders $S \setminus S_G$ that are not part of the group.
1. The other branch operates on the objects $O_G \setminus {o_0}$ and
   stakeholders $S_G \setminus {s_0}$ within the found $valid$ stakeholder
   group, after one object $o_0 \in O_G$ has been assigned to one stakeholder
   $s_0 \in S_G$.

For the correctness of the Stakeholder Grouping algorithm, the order of these
two recursive calls does not matter. They could even be parallelized.

For the performance of the algorithm though, in an unparallelized
implementation, the order does matter. This is because:

1. For the objects $O_G$ and stakeholders $S_G$ that are part of a $valid$
   stakeholder group $G = (O_G, S_G)$, we already know that we will eventually
   assign one object to each stakeholder (see [the concept of stakeholder
   groups](../theory/StakeholderGroups.md)).
1. For the remaining stakeholders $S \setminus S_G$ instead, we do not know yet
   whether we will even find enough objects $\in (O \setminus O_G)$ for them.

This means that for the branch operating on the remaining objects and
stakeholders outside then $valid$ stakeholder group, we still may find out that
the Stakeholder Object Assignment Problem has no solution. If we did the
recursive call on the group's objects and stakeholder first, this would be a
waste of computation time if we found out then that no solution exists.
Therefore, it is better first to ensure that a solution exists by checking the
remaining objects and stakeholders outside the group and only if a solution
exists to calculate the exact assignment by evaluating the groups.
