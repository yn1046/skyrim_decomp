# 0xd64200 Objd64200::Functiond64200

<!-- tags: construct/float -->

- Function: 0xd64200 Objd64200::Functiond64200
- Label: GUESS(low)
- Outcome: unsolved
- Cause: float-codegen
- Best score: 598/1010 (aligned_matching_bytes)
- Attempts: 4

## What differed

The temporary masks and matrices occupy separate space. The flag checks and the point passed to the bounds check also differ.

## Spellings tried that did not help

Used the shared two and three dimensional matrices, a rectangle containment test, a mask list and a reverse walk over children.

## Spelling that fixed it

Unsolved. An array with a separate allocation policy may share storage with the temporary transform after its last use.
