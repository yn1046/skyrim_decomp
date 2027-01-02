# 0x223ff0 GetObjectCountInSceneGraph

<!-- tags: wall/control-flow, sibling/fo4, abi/virtual -->

- Function: 0x223ff0 GetObjectCountInSceneGraph
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: branch-layout
- Best score: 246/246
- Attempts: one earlier give-up record

## What differed

The Fallout 4 structure lacks a virtual call. With that call added, a jump and a register copy were still missing, and one register was saved too early.

## Spellings tried that did not help

- Keep the Fallout 4 order and adapt only the name tests.
- Add `AsTriShape() &&` to the name condition, as `0x226130` does, and still visit the children afterwards.
- Hold the name in a local, or join both name tests in one helper: each changes the registers.

## Spelling that fixed it

Skyrim counts only triangle shapes and looks for children only when the object is not one. A missing jump together with a register saved too early can mean that two blocks exclude each other instead of following each other.

```cpp
if (a_object->AsTriShape()) {
    // the two name tests
} else if (NiNode* node = a_object->AsNode()) {
    // the children
}
```
