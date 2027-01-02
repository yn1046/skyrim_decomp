# 0x4b6b90 Obj4b6b90::Function4b6b90

<!-- tags: construct/float -->

- Function: 0x4b6b90 Obj4b6b90::Function4b6b90
- Label: GUESS(low)
- Outcome: unsolved
- Cause: float-codegen
- Best score: 213/806 (aligned_matching_bytes)
- Attempts: 6

## What differed

One extra floating temporary is saved and rotation products are issued in a different order.

## Spellings tried that did not help

Initialized both points componentwise, normalized the cross product and factored shared rotation terms.

## Spelling that fixed it

Unsolved. The lifetime of the transformed normal across the normalization branch may increase register pressure.
