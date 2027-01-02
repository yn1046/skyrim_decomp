# 0xb11580 hkbHandIkModifier::Activate

<!-- tags: wall/register-schedule, wall/inlining, construct/loop -->

- Function: 0xb11580 hkbHandIkModifier::Activate
- Label: GUESS(low)
- Outcome: fixed
- Cause: register-allocation
- Best score: 404/404
- Attempts: one earlier give-up record

## What differed

Four register uses in the header of the last loop, where the number of hands is read again.

## Spellings tried that did not help

The earlier record lists two ways to clear the array, elements built in place or by a member, destructor loops and a base class.

## Spelling that fixed it

The resize reaches the working array through a reference, and the loop uses the member directly. The merged `0xafac10` resizes an array of the same kind, so both functions now share the inlined `ResizeElements`, whose parameter is that reference.

```cpp
ResizeElements(internalHandsData, hands._size);
ClearWords(internalHandsData._data, hands._size * sizeof(InternalHandData));
```
