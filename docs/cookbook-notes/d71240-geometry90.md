# 0xd71240 Scaleform::LongFormatter::Convert

<!-- tags: wall/inlining -->

- Function: 0xd71240 Scaleform::LongFormatter::Convert
- Label: GUESS(low)
- Outcome: fixed
- Cause: other
- Best score: 974/974 (aligned_matching_bytes)
- Attempts: 4

## What differed

The right aligned branch selected the fill character before reserving a position in the buffer.

## Spellings tried that did not help

Adapted the sibling integer formatter with separate decimal sign handling, optional digit grouping and two alignment paths.

## Spelling that fixed it

Choose the destination first, then select the decimal space or prefix and update the start pointer before writing.
