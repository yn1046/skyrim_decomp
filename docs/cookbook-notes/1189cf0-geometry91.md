# 0x1189cf0 Obj1189cf0::Function1189cf0

<!-- tags: wall/register-schedule -->

- Function: 0x1189cf0 Obj1189cf0::Function1189cf0
- Label: GUESS(low)
- Outcome: unsolved
- Cause: register-allocation
- Best score: 935/1026 (aligned_matching_bytes)
- Attempts: 4

## What differed

Indexing the layouts by format fixes the initial difference. Each corner then keeps its horizontal position and packed color in opposite temporaries.

## Spellings tried that did not help

Expanded each bitmap into six textured vertices, tried a layout lookup keyed by format, and varied the color argument of the corner setter.

## Spelling that fixed it

Unsolved. The vertex setter may accept a packed color object and a pair of texture coordinates with a different value lifetime.
