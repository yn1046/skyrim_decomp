# 0x1c9d00 Obj1c9d00::~Obj1c9d00

<!-- tags: abi/exception -->

- Function: 0x1c9d00 Obj1c9d00::~Obj1c9d00
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 931/992 (aligned_matching_bytes)
- Attempts: 5

## What differed

The scalar delete and the first bucket search differ, and the exception cleanup table does not match.

## Spellings tried that did not help

Used a real destructor with scoped allocation contexts, heap release by value and separate list and map teardown.

## Spelling that fixed it

Unsolved. The null handling in the two container loops likely changes code positions within the cleanup ranges.
