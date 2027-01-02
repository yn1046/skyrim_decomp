# 0x506370 EntryTable4294b0<ObjectBlockDatabase>::ForEach<ObjectBlockPrinter>

<!-- tags: abi/exception, wall/callee, construct/loop -->

- Function: 0x506370 EntryTable4294b0<ObjectBlockDatabase>::ForEach<ObjectBlockPrinter>
- Label: GUESS(low)
- Outcome: fixed
- Cause: other
- Best score: 442/442
- Attempts: two earlier give-up records

## What differed

The code agreed, but the exception data had another state for the call of 0x509820: the original compiler knew that this call cannot throw.

## Spellings tried that did not help

- The callee only declared: 444 bytes instead of 442.
- The callee declared `noexcept`: it compares equal, but no clean-up is live at the call, so nothing in the image supports the word.
- The callee's body in the unit without `noinline`: the call is expanded in place.

## Spelling that fixed it

Let the compiler see the merged body of 0x509820 and keep it out of line, as the image calls it at its own address. It then works out by itself that the call cannot throw. The walk is the merged template of 0x4294b0 with a visitor for the blocks.

```cpp
// noinline: own body at 0x509820, compared by the merged unit unmapped/support/Obj509820.cpp; the image calls it out of line
__declspec(noinline) inline void Obj509820::Push(Queue509820* a_queues, Node509820* a_node, std::uint32_t a_which)
```
