// Source exposure: mixed (community headers; CrashLogger layout; the Fallout 4 sibling decompilation; merged units; the pinned image listing).
// Code origin: the two inline bodies named below are adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0); FindData has the form of the merged BGSPackageDataList_44ca00.cpp, which is adapted from fo4-private@1b765c70 (author-permission); checked against the pinned image.
// Adapted bodies: BGSPackageDataList::FindData, BGSPackageDataList::SwapWithNext
// BGSPackageDataList: SIBLING(fo4-private@1b765c70, author-permission) CRASHLOGGER_PDB(59818@2026.10.24)
// BGSPackageDataList::InitItems, BGSPackageDataList::GetByUID, BGSPackageDataList::GetUIDForData, BGSPackageDataList::FindData: SIBLING(fo4-private@1b765c70, author-permission)
// BGSPackageDataList::MoveTowardFront: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); the bodies of FindData and SwapWithNext are steps of it
// BGSPackageDataList::IsValidIndex, BGSPackageDataList::SwapWithNext: GUESS(low); named after what they do
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1406a0000_7_o2.cpp:170
// Sibling source: fo4-private@1b765c70 src/Shared/AI/BGSNamedPackageData.cpp:121 (BGSPackageDataList::FindData, through the merged BGSPackageDataList_44ca00.cpp; the file itself was not opened)
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// IPackageData, IPackageData::InitPackage: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN OBSERVED; NG declares InitPackage without a parameter, the listing passes the owner form
// BGSPackageDataList::data, BGSPackageDataList::uids, BGSPackageDataList::dataSize, BGSPackageDataList::nextUID: CRASHLOGGER_PDB(59818@2026.10.24)
#pragma once

class TESForm;

class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void InitPackage(TESForm* a_owner);  // 01
};

// The input values of a package, in order, each with an ID that is unique in the list.
class BGSPackageDataList
{
public:
    void InitItems(TESForm* a_owner);
    IPackageData* GetByUID(unsigned char a_uid) const;
    unsigned char GetUIDForData(const IPackageData* a_data) const;

    // Swaps a value with the one before it. Returns false if it is already first or not in the list.
    bool MoveTowardFront(const IPackageData* a_data);  // compared: 0x44c1c0

    // Returns whether the list holds a value at this index.
    bool IsValidIndex(unsigned int a_index) const { return a_index < dataSize; }

    // Returns the index of a value, or an invalid index if it is not in the list.
    // BGSPackageDataList_44ca00.cpp has the same body as a function of its own.
    unsigned int FindData(const IPackageData* a_data) const
    {
        unsigned int found = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < dataSize; ++i) {
            if (data[i] == a_data) {
                found = i;
                i = dataSize;  // ends the search
            }
        }
        return found;
    }

    // Swaps the value at an index, and its ID, with the next one. The caller makes sure that there is a next one.
    // The function at 0x44c260, which moves a value toward the end, has the same check and swap.
    void SwapWithNext(unsigned int a_index)
    {
        if (IsValidIndex(a_index)) {
            unsigned int next = a_index + 1;
            IPackageData* movedData = data[a_index];
            data[a_index] = data[next];
            data[next] = movedData;

            unsigned char& nextUid = uids[next];
            unsigned char& uid = uids[a_index];
            unsigned char movedUid = nextUid;
            nextUid = uid;
            uid = movedUid;
        }
    }

    IPackageData** data;      // 00
    unsigned char* uids;      // 08
    unsigned short dataSize;  // 10
    unsigned char nextUID;    // 12
    unsigned char pad13;      // 13
    unsigned int pad14;       // 14
};
static_assert(sizeof(BGSPackageDataList) == 0x18, "BGSPackageDataList size");
