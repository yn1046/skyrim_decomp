# 0xa4a050 Obja4a050::Functiona4a050

<!-- tags: wall/register-schedule -->

- Function: 0xa4a050 Obja4a050::Functiona4a050
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 506/913 (aligned_matching_bytes)
- Attempts: 4

## What differed

Parameter allocation and stack slots differ across node setup and the two error notifications.

## Spellings tried that did not help

Corrected the extra object layout, shared failure handling and resolved the handle through a counted return.

## Spelling that fixed it

Unsolved. The ownership of returned references may change temporary lifetime and exception cleanup.
