# 0x32be90 BGSStandardSoundDef::LoadSound

<!-- tags: construct/switch, construct/serialization, abi/exception, sibling/fo4 -->

- Function: 0x32be90 BGSStandardSoundDef::LoadSound
- Label: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
- Outcome: fixed
- Cause: instruction-order
- Best score: 816/816
- Attempts: one earlier give-up record

## What differed

The size and the exception data were equal. The instructions stood in another order.

## Spellings tried that did not help

The earlier record names a summed size, an inline member that loads, a nested struct, and a helper that reads the chunk.

## Spelling that fixed it

Append the file ID through the merged array's `AddUninitialized` and construct it in place with the copy constructor of `BSResource::ID`, which copies its three hashes one by one. Put the case for the file path before the case for the conditions: the instructions are the same either way, but this order decides the order of the exception clean-up.

```cpp
case kANAM: {
    char fileName[kMaxPathLength];
    if (a_mod->ReadData(fileName, sizeof(fileName))) {
        const BSResource::PreparedName path(fileName, g_soundFolder1806250);
        AppendSoundFile(soundFiles, BSResource::ID(path.pName));
    }
    break;
}
case kCTDA:
```
