# 0x1082d70 bhkShape::SaveBinary

<!-- tags: method/diagnostic, wall/control-flow -->

- Function: 0x1082d70 bhkShape::SaveBinary
- Label: CRASHLOGGER_PDB(59818@2026.10.24)
- Outcome: fixed
- Cause: instruction-order
- Best score: 122/122
- Attempts: four earlier give-up records

## What differed

The candidate reused the material across the first change of the byte order, where the original reads it from memory again.

## Spellings tried that did not help

Store the material and swap it on both sides of the base save for files of the other byte order. Copying through the material enum and writing through a value object both tied the direct assignment.

## Spelling that fixed it

Swap the material in the settings record with the merged `ByteOrder::Swap`, which reads and writes the memory itself. The function
then still needs its last step, see 1082d70-stream-storage.md.

```cpp
ByteOrder::Swap(settings->materialID);
```
