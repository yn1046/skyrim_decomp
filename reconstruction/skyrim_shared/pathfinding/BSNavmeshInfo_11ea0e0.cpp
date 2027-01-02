// Source exposure: mixed (community declarations, CrashLogger PDB names and run-time type information names; sibling symbol map names; sibling names and sibling bodies of momusdigital/f4_decomp, through merged headers among them bscore/BSTArray_3c39c0.h; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x11ea0e0 BSNavmeshInfo::Load
// CI hash: 0x11ea0e0 ?Load@BSNavmeshInfo@@QEAAXAEAVBSPathingStreamRead@@@Z
// Adapted bodies: BSTSmartPointer's members and BSTSmartPointerIntrusiveRefCount's, as in the merged Pathing_11bf0c0.h (CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/B/BSTSmartPointer.h, MIT); BSTArray::DestructItems and Clear, which the unit runs through the merged bscore/BSTArray_3c39c0.h.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140148c40.cpp:136 BSTArray::DestructItems, BSTArray::Clear (CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bscore/memorymanager_memory.h:50 resembles operatornew (found by the similarity check after the draft; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_00540000_o2.cpp:6447 resembles operatornew (found by the similarity check after the draft; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1400872f0.cpp:10 resembles operatornew (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1403fcc20.cpp:89 resembles BSTSmartPointerIntrusiveRefCount::Acquire (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140dc0000_9_f4.cpp:40 resembles BSTSmartPointerIntrusiveRefCount::Release (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141290000_d_f4.cpp:160 resembles BSTSmartPointer::~BSTSmartPointer (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142520000_7_f4_mbstarray.cpp:110 resembles BSTSmartPointer::operator= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// BSTArray::DestructItems, BSTArray::Clear: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); bodies run through the merged bscore/BSTArray_3c39c0.h
#include "BSNavmeshInfo_11ea0e0.h"

// Reads the entry: its number and place, the neighbouring meshes, the doors, the packed outline and the cell.
void BSNavmeshInfo::Load(BSPathingStreamRead& a_stream)
{
    a_stream.ReadNavMeshID(navMeshID);

    std::uint32_t flags = 0;
    a_stream.ReadUInt(flags);
    uiFlags = static_cast<std::uint8_t>(flags);

    a_stream.ReadFloat(approxLocation.x);
    a_stream.ReadFloat(approxLocation.y);
    a_stream.ReadFloat(approxLocation.z);

    float percent = 0.0f;
    a_stream.ReadFloat(percent);
    preferredPercent = percent;

    BSScrapArray<std::uint32_t> preferred;
    ReadIndexArray11eae60(a_stream, preferred);
    BSScrapArray<std::uint32_t> others;
    ReadIndexArray11eae60(a_stream, others);

    adjacentMeshCount = static_cast<std::uint16_t>(preferred.QSize()) + static_cast<std::uint16_t>(others.QSize());
    preferredStartIndex = static_cast<std::uint16_t>(preferred.QSize());
    if (adjacentMeshCount != 0) {
        adjacentMeshesArray = new std::uint32_t[adjacentMeshCount];
        if (preferred.QSize() != 0) {
            Function10c240(adjacentMeshesArray, adjacentMeshCount * sizeof(std::uint32_t), preferred.QBuffer(),
                preferred.QSize() * sizeof(std::uint32_t));
        }
        if (others.QSize() != 0) {
            Function10c240(adjacentMeshesArray + preferredStartIndex,
                (adjacentMeshCount - preferredStartIndex) * sizeof(std::uint32_t), others.QBuffer(),
                others.QSize() * sizeof(std::uint32_t));
        }
    }

    BSScrapArray<BSTSmartPointer<BSPathingDoor>> doors;
    StoredObjectArrayLoader_79b0c0::Load(a_stream, doors);
    connectedDoorCount = static_cast<std::uint16_t>(doors.QSize());
    if (connectedDoorCount != 0) {
        connectedDoorsArray = new BSTSmartPointer<BSPathingDoor>[doors.QSize()];
        for (std::uint32_t i = 0; i < doors.QSize(); ++i) {
            const BSTSmartPointer<BSPathingDoor>& door = doors[i];
            connectedDoorsArray[i] = door;
        }
    }

    bool hasBounds = false;
    a_stream.ReadBool(hasBounds);
    if (hasBounds) {
        BSNavmeshBounds fullBounds;
        fullBounds.Read(a_stream);
        bounds = new BSCompressedNavmeshBounds;
        bounds->FromBSNavmeshBounds(fullBounds);
    } else {
        bounds = nullptr;
    }

    ReadPathingCell11b8ac0(a_stream, pathingCell);
}
