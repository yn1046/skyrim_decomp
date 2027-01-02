# 0x1ddaf0 TESActorBaseData::LoadGame

<!-- tags: wall/inlining, construct/serialization, sibling/fo4 -->

- Function: 0x1ddaf0 TESActorBaseData::LoadGame
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: inlining
- Best score: 717/717
- Attempts: 3 forms in the earlier give-up record; the later session started from the sibling's structure

## What differed

The registers of the object and the buffer, the memory context and the test of the flag.

## Spellings tried that did not help

- The flag as a named local, room added to the list first, and entries stored by index.
- The two change calls without the null test on the actor base: 699 bytes instead of 717.

## Spelling that fixed it

Follow the sibling, and record or take back the change of sex through the merged members 0x1dd990 and 0x1dd9c0. Both are inlined
here with their whole bodies, the null test on the actor base included.

```cpp
if (!gBGSSaveLoadGame->GetChange(form, kGenderChange)) {
    Function1dd990(kGenderChange);
} else {
    Function1dd9c0(kGenderChange);
}
```
