# 0x7d9460 AnimationStreamLoadGame::ReadID

<!-- tags: wall/layout, construct/serialization, sibling/fo4 -->

- Function: 0x7d9460 AnimationStreamLoadGame::ReadID
- Label: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
- Outcome: fixed
- Cause: struct-layout
- Best score: 148/148
- Attempts: one earlier give-up record

## What differed

The original packs the file and extension hashes into one register and unpacks them when it stores them. The `BSResource::ID` of `bssystem/ID_bea4f0.h` has three plain members and cannot express that.

## Spellings tried that did not help

- 28 hand-written forms with that `ID`, in the earlier record.
- `FileID` on its own with the folder in a local: 141 bytes instead of 148.
- Changing that `ID` itself so that it derives from `FileID`: exact here, but it breaks the merged 0xfd3e10.
- The `ID` of the sound definitions, which derives from `FileID`, with an assignment that copies the three hashes one by one: 137 bytes.

## Spelling that fixed it

Use the `ID` of the sound definitions in `skyrim_shared/audio/BGSStandardSoundDef_32c330.h`. Its assignment now takes over the folder and then the two hashes of the file as one number, as in the sibling. Its copy constructor copies the hashes one by one, which the sound file list of 0x32be90 needs.

```cpp
ID& operator=(const ID& a_other)
{
    uiDir = a_other.uiDir;
    setFileID(a_other.fileID());
    return *this;
}

a_value = BSResource::ID(file, ext, dir);
```
