# 0x195830 QueueHead

<!-- tags: wall/layout, wall/inlining, construct/constructor -->

- Function: 0x195830 QueueHead
- Label: GUESS(low)
- Outcome: fixed
- Cause: prologue-epilogue
- Best score: 322/322
- Attempts: two earlier give-up records

## What differed

The earlier records suspected the signature of the `QueuedFile` constructor. The merged signature is right: the new object is a `QueuedHead`, whose constructor is inlined here. After that, every instruction and register agreed, but two stack positions were too low: one register save and the saved allocation context.

## Spellings tried that did not help

Creating a plain `QueuedFile` leaves out the stores of the derived class. The parameter orders (head, handle, priority, parent), (handle, priority, parent, head) and (handle, priority, head, parent) give wrong registers or a wrong order. Passing the handle by value gives the same code as by reference.

## Spelling that fixed it

After the loader, which the body does not use, the parameters are handle, head, priority, parent. The release of a task keeps the lowered count in a named local before it returns it, and the compiler then reserves the first stack slot for it.

```cpp
const long remaining = _InterlockedDecrement(reinterpret_cast<volatile long*>(&refCount));
return static_cast<std::uint32_t>(remaining);
```
