# 0x9217e0 Obj9217e0::Function9217e0

<!-- tags: wall/register-schedule -->

- Function: 0x9217e0 Obj9217e0::Function9217e0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 730/1173 (aligned_matching_bytes)
- Attempts: 5

## What differed

The row and player pointers occupy different registers and the array append ends differently.

## Spellings tried that did not help

Used the shared inventory, scatter table and array, then tested output reference lookup, row setup and an explicit rating floor.

## Spelling that fixed it

Unsolved. The original row construction may hold the allocator temporary for a different scope.
