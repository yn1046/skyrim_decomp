# 0x7dbe30 Obj7dbe30::Function7dbe30

<!-- tags: construct/loop -->

- Function: 0x7dbe30 Obj7dbe30::Function7dbe30
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 340/1180 (aligned_matching_bytes)
- Attempts: 5

## What differed

The loop saves fewer registers and vector normalization and the lock scope differ. A scalar constant is unbound.

## Spellings tried that did not help

Compared world guard scopes, cached the shape, and tested scalar and broadcast normalization with the shared vector type.

## Spelling that fixed it

Unsolved. The world guard and vector conversion helpers may have more state. The simpler scalar draft avoids an unnecessary vector broadcast.
