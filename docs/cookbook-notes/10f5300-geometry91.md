# 0x10f5300 Obj10f5300::Function10f5300

<!-- tags: construct/loop -->

- Function: 0x10f5300 Obj10f5300::Function10f5300
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 848/1058 (aligned_matching_bytes)
- Attempts: 7

## What differed

Triangle generation agrees. Both vertex loops store the position directly, and the face count and mode use different saved locals.

## Spellings tried that did not help

Used the shared mesh lists, two inline array growth paths, a pointer map for solid hulls and an index fan for a plane.

## Spelling that fixed it

Unsolved. Both cases may use an inline position accessor which constructs a vector at the destination and returns it by reference.
