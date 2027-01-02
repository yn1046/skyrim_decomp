# 0x25a640 Obj25a640::Function25a640

<!-- tags: wall/register-schedule -->

- Function: 0x25a640 Obj25a640::Function25a640
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 252/1001 (aligned_matching_bytes)
- Attempts: 4

## What differed

The compiler keeps the rectangle corners live across the crossing checks and allocates a different frame.

## Spellings tried that did not help

Compared nonadjacent edges with an explicit closing edge and used separate scans of the cached polygon bounds.

## Spelling that fixed it

Unsolved. The closed boundary loop likely has a different lifetime for the next pair of vertices.
