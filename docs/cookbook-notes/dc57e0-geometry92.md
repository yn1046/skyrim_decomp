# 0xdc57e0 Objdc57e0::MoveFocus

<!-- tags: wall/register-schedule -->

- Function: 0xdc57e0 Objdc57e0::MoveFocus
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 848/1013 (aligned_matching_bytes)
- Attempts: 7

## What differed

At 848/1013 with exact size, the key and modifier use different registers throughout direction handling.

## Spellings tried that did not help

Used the existing focus proxy with a temporary owner and direction keys after external comparisons failed to inline.

## Spelling that fixed it

Unsolved. The key event and navigation record initializers likely group the modifier and controller writes differently.
