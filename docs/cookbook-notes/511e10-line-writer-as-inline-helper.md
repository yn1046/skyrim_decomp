# 0x511e10 EntryTable4294b0::ForEach for the distant terrain

<!-- tags: wall/inlining, wall/control-flow, construct/destructor -->

- Function: 0x511e10 EntryTable4294b0<DistantTerrainDatabase>::ForEach<DistantTerrainModelPrinter>
- Label: GUESS(low)
- Outcome: fixed
- Cause: inlining
- Best score: 442/442
- Attempts: about 45 spellings in the three earlier give-up records

## What differed

The drafts dropped the null test when the handle of an entry is released, and the handles sat one stack slot apart.

## Spellings tried that did not help

- The function that appends to the release queue as a plain declaration, or with its body in the same unit.

## Spelling that fixed it

Instantiate the merged walk of unmapped/support/FreeFunction_4294b0.h with a database class for the terrain chunks. Its `Push`
calls the merged member of the queue, and the printer hands the chunk to an inline helper that writes the line.

```cpp
void operator()(const EntryHandle4294b0<DistantTerrainDatabase>& a_handle) const { WriteModelLine(report, a_handle.entry->data); }
```
