# 0x56b160 CombatMathUtilities::CalculateSupport

<!-- tags: wall/register-schedule, construct/float, sibling/fo4 -->

- Function: 0x56b160 CombatMathUtilities::CalculateSupport
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: float-codegen
- Best score: 434/434
- Attempts: one earlier give-up record

## What differed

The draft was 23 bytes shorter and used one float register less. It kept both support points in named locals before the subtraction.

## Spellings tried that did not help

Changing the template in `Sphere_56ba40.h` makes this function exact, but it breaks five merged functions that use the same header (0x56b450, 0x56c160, 0x56cbd0, 0x56d290, 0x56daa0).

## Spelling that fixed it

Name only the first support point and use the second one directly in the subtraction, as the template beside the matched intersection test in `Sphere_566800` already did. That template moved into the shared header, and the new unit instantiates it for two spheres.

```cpp
NiPoint3 support1 = CalculateSupport(a_shape1, a_direction);
return support1 - CalculateSupport(a_shape2, -a_direction);
```
