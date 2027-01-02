# 0x149cc60 BSScript::PreSave

<!-- tags: wall/layout, wall/register-schedule, construct/serialization, sibling/fo4 -->

- Function: 0x149cc60 BSScript::PreSave
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: struct-layout
- Best score: 759/759
- Attempts: no earlier record

## What differed

Two loads of the page record were swapped, and ten registers with them.

## Spellings tried that did not help

- A page record that holds its page through a plain pointer.

## Spelling that fixed it

Give each page record of the script stack a `BSTAutoPointer` to its page, as the allocator that owns the pages has it. The walk over the variables of the frame stays as in the sibling.

```cpp
const std::uint32_t framePage = a_frame.parent->GetPageForFrame(&a_frame);
for (std::uint32_t i = 0; i < a_frame.size; ++i) {
    a_frame.parent->GetStackFrameVariable(&a_frame, i, framePage).PreSave(a_saveLoad);
}
```
