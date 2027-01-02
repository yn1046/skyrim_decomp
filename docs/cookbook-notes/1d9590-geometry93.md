# 0x1d9590 Obj1d9590::Function1d9590

<!-- tags: wall/inlining -->

- Function: 0x1d9590 Obj1d9590::Function1d9590
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 401/1037 (aligned_matching_bytes)
- Attempts: 4

## What differed

The initial form switch and graph checks differ and the controller paths use fewer instructions.

## Spellings tried that did not help

Used runtime type traversal, paired controller discovery and a shared fallback when either controller is missing.

## Spelling that fixed it

Unsolved. The optimizer may have collapsed several switch cases and selected a different type check boundary.
