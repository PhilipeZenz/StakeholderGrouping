# Algorithm flow of Stakeholder Grouping

Stakeholder Grouping is composed of two functions:

1. `processObjects()` contains the main loop of the algorithm.
2. `findValidGroup()` is called by `processObjects()` to find $valid$
   [stakeholder groups](StakeholderGroups.md).

## Preconditions

Stakeholder grouping takes a set of objects $O$, a set of stakeholders $S$ and a
set of interests $I(o)$ as input. 

The following preconditions must be met:

1. The objects $O$ are sorted by their rating $r(o)$ in descending order.
2. The interests $I(o)$ are accessible by the object $o \in O$, i.e., we need to
   know for each object which stakeholders have an interest in this object. We
   do not need to know for each stakeholder in which objects he is interested.
   To meet this requirement, the interests $I(s)$ as defined in the Stakeholder
   Object Assignment Problem must be transformed.

## `processObjects()`

The outer function `processObjects()` takes a set of objects $O$, a set of
stakeholders $S$ and the interests $I(o)$ as input and iterates over all
objects:

1. We check whether at least one stakeholder $s \in S$ is interested the current
   object $o_{current}$, i.e. $I(o_{current}) \neq \lbrace \rbrace$. If not, we
   discard $o_{current}$ and proceed with the next object.

2. If instead at least one stakeholder is interested in $o_{current}$, we check
   whether among all non-discarded objects that we have already seen, a $valid$
   stakeholder group can be found that contains the object $o_{current}$. If no
   $valid$ stakeholder group is found, we proceed with the next object.

3. If instead a $valid$ stakeholder group $G = (O_G, S_G)$ was found, we
   1. assign one arbitrary object $o_0 \in O_G$ to one stakeholder $s_0 \in S_G$
      interested in this object $s_0 \in I(o_0)$. 

      This is possible due to the [Free-First-Choice
      property](FreeFirstChoiceProof.md) of a $valid$ stakeholder group.

   2. call `processObjects()` recursively on the objects and stakeholders
      outside the group $O \setminus O_G$ and $S \setminus S_G$. 

   3. call `processObjects()` recursively with the remaining objects and
      stakeholders inside the group $O_G \setminus {o_0}$ and $S_G \setminus
      {s_0}$. 

   4. return

We observe that Stakeholder Grouping uses a Divide and Conquer strategy where
once a $valid$ stakeholder group is found, the Stakeholder Object Assignment
Problem is split into two smaller sub-problems.

The following pseudocode describes this flow:

```
bool processObjects ( objects, stakeholders, interests )

	for ( idx, object ) : objects

		if ( no stakeholder is interested in object )
			discardObject()
			continue

		group = findValidGroup ( objects[0..idx], stakeholders, interests )
		
		if ( group found ) 

			assignObject ( 
				group.objects[0], 
				one stakeholder interested in group.objects[0] 
			)
			
			stakeholders.remove ( group.stakeholders )
			objects.remove ( group.object )

			if ( stakeholders.size > 1 )
				processObjects ( 
					objects, 
					stakeholders,
					interests
				)

			if ( group.stakeholders.size > 1 ) 
				processObjects ( 
					group.objects[1..n], 
					group.stakeholders, (without chosen stakeholder)
					interests
				)

			return true if no stakeholder remaining, else false

	return false
```

## `findValidGroup()`

The function `findValidGroup()` takes a set of objects $O$, a set of
stakeholders $S$ and the interests $I(o)$ as input and tries to find a $valid$
stakeholder group among these objects and stakeholders. 

Stakeholder groups are identified by examining all possible combinations of the
objects $O$. This is done by iterating over all objects $O$ and incrementally
adding them to initially $incomplete$ groups until we find a $complete$ group.

Only stakeholder groups that contain the most recent object within $O$, which is
$o_{current}$, are of interest. We can ignore all other groups because we had
found them already with the previous call from `processObjects()` to
`findValidGroup()`, if they existed. In the algorithm, this is achieved by
iterating over the objects $O$ in reverse order and creating an initial
stakeholder group only with $o_{current}$.

To ensure that we do not only find a $complete$, but also a $minimal$ and
therefore $valid$ stakeholder group, we look at stakeholders groups with fewer
stakeholders earlier. This way, whenever we find a $complete$ group, we know
that this group must be a $valid$ group. If the group contained a $valid$
subgroup with fewer stakeholders and therefore was not $minimal$, we had found
this subgroup before.

### Pruning

To avoid looking at $incomplete$ stakeholder groups of which we can already know
that they will never be completed, `findValidGroup()` uses pruning mechanisms to
exclude these stakeholder groups from any further computation. 

While these pruning mechanisms are not required for the correctness of the
Stakeholder Grouping algorithm, they make an essential contibution to the
performance of the algorithm and enable Stakeholder Grouping to solve the
Stakeholder Object Assignment Problem within agreeable time.

#### Exclusion of groups with too many stakeholders

The function `findValidGroup()` removes a stakeholder group $G = (O_G, S_G)$,
if, due to the current number of stakeholders in this group, the group can never
be completed. If the number of objects that a stakeholder group still needs to
become a $complete$ stakeholder group exceeds the number of remaining objects
$O_{remaining}$ that we have not looked at yet, we can never find enough objects
to complete the group.

$$ G = (O_G, S_G): \vert S_G \vert - \vert O_G \vert \gt \vert O_{remaining} \vert  \Rightarrow \text{remove G}$$

#### Exclusion of suboptimal groups

When after adding an object to a stakeholder group, the resulting extended group
contains the same stakeholders as the original group, the extended group
represents an explicit optimization of the original group. We know that, if the
original group can be completed, the extended group will be completed before
because it contains the same number of stakeholders but one object more and
therefore is closer to its completion. Therefore, if an extended group
represents an explicit optimization of an original group, the original group is
removed from further computation.

$$ G = (O_G, S_G), G' = (O_{G'}, S_{G'}) : S_G = S_{G'}, O_{G'} \subset O_G \Rightarrow \text{remove G}$$

```
Group findValidGroup ( objects, stakeholders, interests ) {

	imcompleteGroups <- A container where we store all not yet completed groups we found

	numRemainingObjects <- objects.size

	for object : objects.reverse ()

		if ( is most recent object )

			Group initialGroup ( 
				object, 
				interested stakeholders (object)
			)
			
			if ( initialGroup is complete )
				return initialGroup

			if ( initialGroup cannot be completed )
				return no result

			incompleteGroups.add ( initialGroup )

		numRemainingObjects -= 1

		for incompleteGroup : incompleteGroups <- By incompleteGroup.stakeholders.size 
		                                          ascending. We ignore groups that were
		                                          just added and already contain the object.

			if ( incompleteGroup cannot be completed )
				incompleteGroups.remove ( incompleteGroup )
				continue
			
			Group extendedGroup ( 
				group.objects with object, 
				group.stakeholders with interested stakeholders (object) 
			)

			if ( extendedGroup is complete )
				return extendedGroup

			if ( extendedGroup cannot be completed )
				continue

			incompleteGroups.add( extendedGroup )

			if ( extendedGroup is optimization of incompleteGroup )
				incompleteGroups.remove ( incompleteGroup )

		}
	}

	return no result
}
```

## Example

**Note**: More examples are found in the [traces/examples
](../../traces/examples/) directory.

```
Objects:
0 => 1.000   1 => 0.940   2 => 0.120   3 => 1.000   4 => 0.230   
5 => 0.400   6 => 0.390   7 => 0.670   8 => 0.940   9 => 0.850


Stakeholders:
0 => 9 (0.850) 4 (0.230) 3 (1.000) 8 (0.940)
1 => 7 (0.670) 6 (0.390) 8 (0.940) 0 (1.000) 4 (0.230) 9 (0.850)
2 => 8 (0.940) 7 (0.670) 2 (0.120) 0 (1.000) 6 (0.390)
3 => 5 (0.400) 7 (0.670) 3 (1.000)
4 => 1 (0.940) 3 (1.000) 2 (0.120) 8 (0.940) 5 (0.400) 0 (1.000)

------------------------------
Object(s) to process:
0 3 1 8 9 7 5 6 4 2 

Searching group ...    (new object was added)
0 =>   
1 => 0 
2 => 0 
3 =>   
4 => 0 

No group found!        (9 objects remaining)

Searching group ...    (new object was added)
0 =>   3 
1 => 0   
2 => 0   
3 =>   3 
4 => 0 3 

No group found!        (8 objects remaining)

Searching group ...    (new object was added)
0 =>   3   
1 => 0     
2 => 0     
3 =>   3   
4 => 0 3 1 

Group found:
4 => 1 

Choose:
4 => 1                 (5 stakeholders remaining)

======> (remaining objects)

        Object(s) to process:
        3 0 8 9 7 5 6 4 2 

        Searching group ...    (new object was added)
        0 => 3 
        1 =>   
        2 =>   
        3 => 3 

        No group found!        (8 objects remaining)

        Searching group ...    (new object was added)
        0 => 3   
        1 =>   0 
        2 =>   0 
        3 => 3   

        No group found!        (7 objects remaining)

        Searching group ...    (new object was added)
        0 => 3   8 
        1 =>   0 8 
        2 =>   0 8 
        3 => 3     

        No group found!        (6 objects remaining)

        Searching group ...    (new object was added)
        0 => 3   8 9 
        1 =>   0 8 9 
        2 =>   0 8   
        3 => 3       

        Group found:
        0 => 9   8 
        1 => 9 0 8 
        2 =>   0 8 

        Choose:
        0 => 9                 (6 stakeholders remaining)

        ======> (remaining objects)

                Object(s) to process:
                3 7 5 6 4 2 

                Searching group ...    (new object was added)
                3 => 3 

                Group found:
                3 => 3 

                Choose:
                3 => 3                 (1 stakeholders remaining)

        <=====
                               (0 stakeholders remaining)

        ======> (group)

                Object(s) to process:
                0 8 

                Searching group ...    (new object was added)
                1 => 0 
                2 => 0 

                No group found!        (1 objects remaining)

                Searching group ...    (new object was added)
                1 => 0 8 
                2 => 0 8 

                Group found:
                1 => 0 8 
                2 => 0 8 

                Choose:
                1 => 0                 (3 stakeholders remaining)

                ======> (group)

                        Object(s) to process:
                        8 

                        Searching group ...    (new object was added)
                        2 => 8 

                        Group found:
                        2 => 8 

                        Choose:
                        2 => 8                 (1 stakeholders remaining)

                <=====
                                       (0 stakeholders remaining)

        <=====
                               (0 stakeholders remaining)

<=====
                       (0 stakeholders remaining)

------------------------------
Chosen objects:
0 => 9 (0.850)
1 => 0 (1.000)
2 => 8 (0.940)
3 => 3 (1.000)
4 => 1 (0.940)
```