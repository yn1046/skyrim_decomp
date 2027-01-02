# 0x1082d70 bhkShape::SaveBinary

<!-- tags: wall/control-flow, construct/serialization, abi/virtual -->

- Function: 0x1082d70 bhkShape::SaveBinary
- Label: CRASHLOGGER_PDB(59818@2026.10.24)
- Outcome: fixed
- Cause: other
- Best score: 122/122
- Attempts: four earlier give-up records

## What differed

The drafts stopped after the second change of the byte order.

## Spellings tried that did not help

- A plain copy of the material around the two changes of the byte order.
- A copy through the enumeration of the material, or through a value object.
- A change of the byte order that does not read the material from memory again.

## Spelling that fixed it

Change the byte order with the merged `ByteOrder::Swap`, and end with the virtual call in slot 2B, which frees the settings if this
call created them.
