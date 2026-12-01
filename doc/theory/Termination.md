# Termination of Stakeholder Grouping

In this section we will show that the Stakeholder Grouping algorithm *always*
terminates. To follow the considerations, an understanding of the [algorithm
flow](AlgorithmFlow.md) is required.

## `findValidGroup()`

First, we will show that the function `findValidGroup()` always terminates. The
function `findValidGroup()` is called by the main function `processObjects()`.
Therefore, the termination of `findValidGroup()` is a requirement for the
termination of `processObjects()`.

Whenever the function `findValidGroup()` is called with a set of objects $O$, a
set of stakeholders $S$ and the interests $I(o)$, we iterate over all objects $o
\in O$ and add them to $incomplete$ stakeholder groups until we find a $valid$
group.

```
Group findValidGroup ( objects, stakeholders, interests ) {

	imcompleteGroups <- A container where we store all not yet completed groups we found

	for object : objects.reverse ()

		if ( is most recent object )

			Group initialGroup ( 
				object, 
				interested stakeholders (object)
			)
			
			if ( initialGroup is complete )
				return initialGroup

			incompleteGroups.add ( initialGroup )

		for incompleteGroup : incompleteGroups <- By incompleteGroup.stakeholders.size 
		                                          ascending. We ignore groups that were
		                                          just added and already contain the object.

			Group extendedGroup ( 
				group.objects with object, 
				group.stakeholders with interested stakeholders (object) 
			)

			if ( extendedGroup is complete )
				return extendedGroup

			incompleteGroups.add( extendedGroup )

		
	

	return no result
}
```
### Case 1: Finding no $valid$ group

If we do not find a $valid$ stakeholder group, the outer loop of
`findValidGroup()` will terminate after seeing all objects $o \in O$. Since the
number of objects is finite and no new objects are added to $O$, under the
condition that the inner loop always terminates, we always come to the point
where all objects have been seen and the outer loop terminates.

The inner loop iterates over all incomplete groups that have been found so far.
During the loop, new groups can be added to the incomplete groups. Since these
new groups only become visible once the iteration ends, each iteration relies on
a stable and finite number of incomplete groups. Therefore, also the inner loop
always terminates.

### Case 2: Finding a $valid$ group

Once a $valid$ stakeholder group is found, `findValidGroup()` immediately
terminates and returns the group.

## `processObjects()`

Whenever the function `processObjects()` is called with a set of objects $O$, a
set of stakeholders $S$ and the interests $I(o)$, we iterate over all objects $o
\in O$ and search for a $valid$ stakeholder group.

```
bool processObjects ( objects, stakeholders, interests )

	for ( idx, object ) : objects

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
					group.stakeholders (without chosen stakeholder) ,
					interests
				)

			return true if no stakeholder remaining, else false

	return false
```

### Case 1: Finding no $valid$ group

If we do not find a $valid$ stakeholder group, after seeing all objects $o \in
O$, the algorithm terminates with the result that the Stakeholder Object
Assignment Problem cannot be solved. Since the number of objects is finite and
no new objects are added to $O$, the algorithm always terminates.

### Case 2: Finding a $valid$ group

If we find a $valid$ stakeholder group before seeing all objects $o \in O$,
recursive calls of `processObjects()` are started, if not all stakeholders have
received an object yet.

We always assign $1$ object to $1$ stakeholder when we find a $valid$
stakeholder group.

If we continue finding $valid$ groups in the recursive calls, we will eventually
come to the point where each stakeholder has received an object and therefore
will cease starting further recursive calls. The recursion depth is limited to
the number of stakeholders in the Stakeholder Object Assignment Problem which is
finite. For that reason, the algorithm cannot get stuck in endless recursive
calls.

If we do not find a $valid$ stakeholder group at some point, the recursive
branch terminates anyhow as we have seen in the description of case 1.

When the recursive calls have terminated, `processObjects` immediately returns.
