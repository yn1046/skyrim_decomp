# 0xea02a0 Scaleform::Render::GlyphQueue::TrySlot

<!-- tags: wall/register-schedule, wall/inlining, construct/loop -->

- Function: 0xea02a0 Scaleform::Render::GlyphQueue::TrySlot
- Label: GUESS(low)
- Outcome: fixed
- Cause: register-allocation
- Best score: 622/622
- Attempts: one earlier give-up record

## What differed

The list head and the width sat in each other's registers. The loop contains the whole body of the merged `packGlyph` (0xea0f60), which the compiler expands there by itself.

## Spellings tried that did not help

- Five loop forms around the expanded body.
- One `root->w = w` after the two branches of the split: 21 register differences. `packGlyph` alone is exact with that spelling, so its own match does not show the difference.

## Spelling that fixed it

Define `TrySlot` in the unit of `packGlyph`, call it normally, and set the width of the root in each branch.

```cpp
if (atLeft) {
    newSlot = initNewSlot(slot->pBand, root->x, splitWidth);
    InsertSlotBefore(slot, newSlot);
    slot->x = static_cast<unsigned short>(slot->x + splitWidth);
    root->x = slot->x;
    root->w = static_cast<unsigned short>(w);
} else {
    newSlot = initNewSlot(slot->pBand, root->x + w, splitWidth);
    InsertSlotAfter(slot, newSlot);
    root->w = static_cast<unsigned short>(w);
}
```
