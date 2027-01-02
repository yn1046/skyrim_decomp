# 0x2044e0 Obj2044e0::Function2044e0

<!-- tags: wall/register-schedule -->

- Function: 0x2044e0 Obj2044e0::Function2044e0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 261/990 (aligned_matching_bytes)
- Attempts: 2

## What differed

The prologue saves an additional argument and the pending array append and release sequences differ.

## Spellings tried that did not help

Tested two shared array implementations with a scratch table for duplicate IDs and a second pass for unresolved references.

## Spelling that fixed it

Unsolved. The shared array checks allocation results and may keep the two input objects live across different calls.
