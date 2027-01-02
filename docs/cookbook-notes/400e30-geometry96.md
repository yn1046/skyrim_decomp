# 0x400e30 Obj400e30::Function400e30

<!-- tags: wall/register-schedule -->

- Function: 0x400e30 Obj400e30::Function400e30
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 239/1169 (aligned_matching_bytes)
- Attempts: 3

## What differed

The frame pointer, vector saves and switch layout differ. The comparison also reports inconsistent function sizes.

## Spellings tried that did not help

Modeled six box faces with shared heap, context and bounds types, then tried a cursor and allocator helper.

## Spelling that fixed it

Unsolved. The compiler may need different vector lifetimes and a separate constructor for the physics settings.
