// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1406a0000_7_o2.cpp:170
// Sibling source: fo4-private@1b765c70 src/Shared/AI/BGSNamedPackageData.cpp:121 (BGSPackageDataList::FindData, through the merged BGSPackageDataList_44ca00.cpp; the file itself was not opened)
// SPDX-License-Identifier: CC0-1.0
// 0x44c1c0 BGSPackageDataList::MoveTowardFront
// Adapted bodies: BGSPackageDataList::MoveTowardFront, with its inline steps FindData and SwapWithNext
#include "BGSPackageDataList_44c1c0.h"

// Moves one of a package's input values, together with its ID, one place toward the front of the list.
// Returns false if the value is already first or is not in the list.
bool BGSPackageDataList::MoveTowardFront(const IPackageData* a_data)
{
    const unsigned int index = FindData(a_data);
    if (index == 0) {
        return false;
    }
    if (!IsValidIndex(index)) {
        return false;
    }

    SwapWithNext(index - 1);
    return true;
}
