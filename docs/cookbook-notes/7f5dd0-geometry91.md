# 0x7f5dd0 Obj7f5dd0::Function7f5dd0

<!-- tags: wall/inlining -->

- Function: 0x7f5dd0 Obj7f5dd0::Function7f5dd0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 268/991 (aligned_matching_bytes)
- Attempts: 5

## What differed

The compiler reserves more temporary storage in the inverse branch and schedules matrix operations differently.

## Spellings tried that did not help

Inverted the parent transform by reference, split the world transform into fields and copied each translation component.

## Spelling that fixed it

Unsolved. Value initialization of the fallback transform and the transpose copy may account for the longer frame.
