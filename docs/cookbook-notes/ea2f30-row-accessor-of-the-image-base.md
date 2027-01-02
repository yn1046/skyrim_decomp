# 0xea2f30 GlyphCache::strengthenImage

<!-- tags: wall/register-schedule, construct/loop, sibling/fo4 -->

- Function: 0xea2f30 GlyphCache::strengthenImage
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: operand-order
- Best score: 429/432 aligned matching bytes before the fix
- Attempts: 2 earlier give-up records, then 13 measured versions

## What differed

The two additions for the address of a row stood in reverse order. Both earlier attempts had stopped at the same point.

## Spellings tried that did not help

- The address written out from the data pointer, the row and the pitch, on a flat image struct.
- A 64-bit offset, or the loop counters declared before the loops.
- `row[x]` instead of a walking pointer: much worse.
- The image and the pitch as separate parameters, as in Fallout 4: wrong arguments.

## Spelling that fixed it

The image is one object here. Its class has the pixels in a second base after the counted one, and the row comes from an
inline member of that base. The class and the member changed in the same step, so it is not known whether one of them alone
is enough.

```cpp
std::uint8_t* pixel = image->GetRow(top + row) + left;
```

The upper limit is an `if` of its own, not an `else if`.
