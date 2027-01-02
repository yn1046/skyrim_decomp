# 0x77fe30 Obj77fe30::Function77fe30

<!-- tags: construct/loop -->

- Function: 0x77fe30 Obj77fe30::Function77fe30
- Label: GUESS(low)
- Outcome: unsolved
- Cause: other
- Best score: 523/1020 (aligned_matching_bytes)
- Attempts: 6

## What differed

The compiler uses additional reference cleanup on loop exits and different temporaries around the actor filter.

## Spellings tried that did not help

Tried scoped handle resolution, cached actor pointers and separate exits for the notification paths.

## Spelling that fixed it

Unsolved. The lifetime of returned smart pointers and copies across the notification branches may cause extra cleanup.
