# 0xd9e820 GFxEditTextCharacter::View_OnLineFormat

<!-- tags: wall/register-schedule, abi/virtual, construct/float, sibling/fo4 -->

- Function: 0xd9e820 GFxEditTextCharacter::View_OnLineFormat
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: register-allocation
- Best score: 262/262
- Attempts: more than 100 forms in the three earlier give-up records

## What differed

The function had the right size. Only the register for the scale factor used by both the fixed and variable widths differed.

## Spellings tried that did not help

- The listener override, a shared translator descriptor, separate twip conversion and a descriptor factory returning by value.
- A member of the listener that finds the text field with a `static_cast`: 282 bytes instead of 262.

## Spelling that fixed it

Override the function in `GFxEditTextCharacter`, the class that derives from the listener, so that the compiler adjusts the object
pointer itself. Convert every width with one small helper that divides.

```cpp
inline float TwipsToPixels(float a_twips) { return a_twips / 20.0f; }
```
