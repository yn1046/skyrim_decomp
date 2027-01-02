# 0x61e9e0 Obj61e9e0::Function61e9e0

<!-- tags: wall/register-schedule -->

- Function: 0x61e9e0 Obj61e9e0::Function61e9e0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 1026/1104 (aligned_matching_bytes)
- Attempts: 4

## What differed

The player statistics load is scheduled later, and the time and image temporaries occupy different stack slots with fewer pointer stores.

## Spellings tried that did not help

Used the shared save buffer, a signature writer, local and UTC file times and a counted preview image.

## Spelling that fixed it

Unsolved. The preview image copy constructor may differ from the shared smart pointer, shifting the lifetime and placement of nearby locals.
