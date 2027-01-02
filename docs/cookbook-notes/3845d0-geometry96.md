# 0x3845d0 Obj3845d0::Function3845d0

<!-- tags: wall/register-schedule -->

- Function: 0x3845d0 Obj3845d0::Function3845d0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 375/1170 (aligned_matching_bytes)
- Attempts: 5

## What differed

The compiler keeps different handle slots and includes additional length checks and copy calls for the fallback labels.

## Spellings tried that did not help

Cached the log pointer and both target IDs, tried fixed-size copying, then used the shared string setter.

## Spelling that fixed it

Unsolved. The original setter may rely on visible string literals to fold its length and overlap checks.
