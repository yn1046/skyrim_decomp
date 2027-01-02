# 0x195c90 Obj195c90::Function195c90

<!-- tags: wall/register-schedule -->

- Function: 0x195c90 Obj195c90::Function195c90
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 287/979 (aligned_matching_bytes)
- Attempts: 2

## What differed

The allocation paths are larger and existing job assignment has additional reference management.

## Spellings tried that did not help

Used the shared write guard, a typed bucket lookup, and context-specific jobs with two polymorphic bases.

## Spelling that fixed it

Unsolved. Shared pointer assignment may introduce checks that a specialized lookup and allocation helper elides.
