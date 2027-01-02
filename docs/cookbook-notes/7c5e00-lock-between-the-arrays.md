# 0x7c5e00 DetectionManager::DetectionManager

<!-- tags: construct/constructor, wall/layout, sibling/fo4 -->

- Function: 0x7c5e00 DetectionManager::DetectionManager
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: struct-layout
- Best score: 216/216
- Attempts: one earlier give-up record

## What differed

The registers, and the member behind the first array.

## Spellings tried that did not help

- A pointer behind the first array.
- An array constructor that also appends that many default elements.

## Spelling that fixed it

Follow the sibling: the member behind the first array is a `BSSpinLock`. The first array reserves no room, the last one room for
128 items.
