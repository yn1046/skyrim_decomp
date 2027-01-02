# 0xbd89b0 hkArray<hkaSkeleton::Bone>::~hkArray

<!-- tags: abi/exception, construct/destructor -->

- Function: 0xbd89b0 hkArray<hkaSkeleton::Bone>::~hkArray
- Label: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
- Outcome: fixed
- Cause: other
- Best score: 138/138
- Attempts: two earlier give-up records

## What differed

All instructions agreed. The exception data has one clean-up state without an action; the drafts had none, or one that terminates.

## Spellings tried that did not help

- An owning array template, a base class or a member whose destructor cleans up again.
- An empty destructor on the element, and a release helper that calls a function that cannot throw.
- The older compiler.

## Spelling that fixed it

Give the element type its own inline `operator delete` and instantiate the merged `hkArray`. The explicit destructor call of an
element leaves no code for it, but probably the state.

```cpp
static void operator delete(void* a_ptr, std::size_t a_size) { hkMemoryRouter::FreeBlock(a_ptr, a_size); }
```
