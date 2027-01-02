# 0x101d400 BSGraphics::State::CalculateCameraViewProj

<!-- tags: wall/register-schedule, construct/float, sibling/fo4 -->

- Function: 0x101d400 BSGraphics::State::CalculateCameraViewProj
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: float-codegen
- Best score: 451/451
- Attempts: one earlier give-up record

## What differed

The matrix products stood in another order, and about a quarter of the instructions differed.

## Spellings tried that did not help

Three forms of the orthographic projection times the view, in the earlier record.

## Spelling that fixed it

Write every element of both matrices as a plain assignment in the order of the Fallout 4 sibling: the view row by row, the projection column by column. The function is a `const` member of the merged `BSGraphics::State` and uses the recipe `o2-fpfast`.

```cpp
a_projection.r[0].m128_f32[0] = 2.0f / width;
a_projection.r[1].m128_f32[0] = 0.0f;
a_projection.r[2].m128_f32[0] = 0.0f;
a_projection.r[3].m128_f32[0] = -horizontalSum / width;
```
