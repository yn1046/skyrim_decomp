# 0x104be80 bhkWorld::PickObject

<!-- tags: construct/float -->

- Function: 0x104be80 bhkWorld::PickObject
- Label: GUESS(low)
- Outcome: fixed
- Cause: float-codegen
- Best score: 1067/1067 (aligned_matching_bytes)
- Attempts: 6

## What differed

The hit fraction and shape keys agree. Copying the normal as a structure changes the vector copy and a saved local.

## Spellings tried that did not help

Used the shared ray casters and timer, scoped the read lock, and copied the closest or first sorted hit from the requested collector.

## Spelling that fixed it

Copy the hit normal as a four-lane vector. Use a constant magnitude mask and the floating point settings of the world step.
