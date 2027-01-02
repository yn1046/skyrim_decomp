# 0x15f2370 UI_Button3::ctor

<!-- tags: wall/inlining, construct/constructor, abi/exception -->

- Function: 0x15f2370 UI_Button3::ctor
- Label: EXE_RTTI
- Outcome: fixed
- Cause: inlining
- Best score: 33.33% in the best earlier record
- Attempts: 2 earlier give-up records, then 11 measured versions

## What differed

The clean-up states of the constructor were missing, and with them 16 bytes of the stack frame. After that, only the
place of the store to `enabled` was wrong.

## Spellings tried that did not help

- A constructor without parameters, or without the id.
- Passing the id on to the base class. The original always passes 0.
- `label` and `icon` in the initializer list: the tests and calls of the helper then stay in the code.

## Spelling that fixed it

End the constructor with the inline helper that other members use for the same state. It tests `label` and `icon`. Both are
set to null in the constructor body, so the compiler drops the tests and the calls but keeps their clean-up states.

```cpp
label = nullptr;
// ...
ShowReady();
```
