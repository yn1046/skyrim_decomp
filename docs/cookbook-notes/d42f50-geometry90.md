# 0xd42f50 Objd42f50::Functiond42f50

<!-- tags: wall/register-schedule -->

- Function: 0xd42f50 Objd42f50::Functiond42f50
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 233/1010 (aligned_matching_bytes)
- Attempts: 10

## What differed

The path lengths and capacities are loaded repeatedly while climbing the tree. The duplicate check and final insertion have similar structure.

## Spellings tried that did not help

Built two ancestor arrays on the movie heap and compared their roots and first differing depths, with separate and shared path lengths.

## Spelling that fixed it

Unsolved. The arrays may use separate storage and size policies which keep the capacities available across append operations.
