# 0xd57620 GASMovieClipProto::globalToLocal

<!-- tags: wall/callee, construct/float -->

- Function: 0xd57620 GASMovieClipProto::globalToLocal
- Label: GUESS(low)
- Outcome: fixed
- Cause: other
- Best score: 563/563
- Attempts: no compared draft in the earlier give-up record

## What differed

The earlier record found a stack check but no exception handling, and no recipe that fits both.

## Spellings tried that did not help

- None are recorded; the earlier session only read the function.

## Spelling that fixed it

Use the recipe msvc-19.16.27054-o2-gs-noeh. The callee at 0xd03ee0 maps a point through the inverse of a matrix, so the function
converts from the stage to the clip and not the other way round.

```cpp
GMatrix2D worldMatrix;
a_sprite->GetWorldMatrix(&worldMatrix);
*a_point = worldMatrix.TransformByInverse(*a_point);
```
