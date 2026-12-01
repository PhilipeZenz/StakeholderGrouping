# Brute Force (reference implementation)

The Brute Force approach solves the stakeholder object assignment problem by
iterating over all possible orders of stakeholders, letting each stakeholder
choose the remaining object with the highest rating and choosing the
distribution where the total rating is maximized.

```
bestTotalRating = 0
bestAssignment

currentTotalRating = 0
currentAssignment

for permutation : all permutations of stakeholders

	for stakeholder : permutation

		if ( all objects within stakeholders interest already taken )
			continue with next permutation

		currentAssignment[stakeholder] = best available object for stakeholder
		currentTotalRating += rating ( best available object for stakeholder ) 

		objectToChoose <- best remaining objects within stakeholders interest

	if (currentTotalRating > bestTotalRating)
		bestTotalRating = currentTotalRating;
		bestAssignment = currentAssignment
```