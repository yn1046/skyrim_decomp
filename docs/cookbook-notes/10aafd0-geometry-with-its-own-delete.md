# 0x10aafd0 hkArray<hkGeometry>::~hkArray

<!-- tags: abi/exception, construct/destructor, sibling/fo4 -->

- Function: 0x10aafd0 hkArray<hkGeometry>::~hkArray
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: other
- Best score: 138/138
- Attempts: two earlier give-up records

## What differed

All instructions agreed, but the exception data has exactly one clean-up state, and that state has no action.

## Spellings tried that did not help

- A helper that clears and releases and cannot throw: one state, but it terminates.
- An empty base, member or local destructor, and a split array base: another number of states.
- An `operator delete` that is only declared.

## Spelling that fixed it

Give `hkGeometry` an inline `operator delete` that returns the block to the heap of the thread, as for 0xbd89b0. If the array
destructor of a Havok type lacks one empty state, look whether the class of the elements has its own `operator delete`.

```cpp
static void operator delete(void* a_ptr, std::size_t a_size) { hkMemoryRouter::FreeBlock(a_ptr, a_size); }
```
