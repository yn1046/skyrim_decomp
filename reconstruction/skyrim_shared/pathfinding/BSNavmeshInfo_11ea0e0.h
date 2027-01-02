// Source exposure: mixed (community declarations, CrashLogger PDB names and run-time type information names; sibling symbol map names; sibling names and sibling bodies of momusdigital/f4_decomp, and names of fo4-private, through merged headers among them bscore/BSTArray_3c39c0.h; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the member names follow the merged NavMeshInfo4c28c0.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: BSTSmartPointer's members and BSTSmartPointerIntrusiveRefCount's, as in the merged Pathing_11bf0c0.h (CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/B/BSTSmartPointer.h, MIT); BSTArray::DestructItems and Clear, which the unit runs through the merged bscore/BSTArray_3c39c0.h.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140148c40.cpp:136 BSTArray::DestructItems, BSTArray::Clear (CC0-1.0)
// BSNavmeshInfo, BSPathingDoor, BSPathingCell: SYMBOLS(tesv-2013-map) STANDIN; partial views
// BSTSmartPointer, _ptr, a_rhs, a_ptr, BSIntrusiveRefCounted, _refCount, BSTSmartPointerIntrusiveRefCount, Acquire, Release: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN; partial views
// navMeshID, approxLocation, connectedDoorsArray, adjacentMeshesArray, connectedDoorCount, adjacentMeshCount, preferredPercent, navMesh, bounds, pathingCell, preferredStartIndex, uiFlags: as in NavMeshInfo4c28c0.h, labelled there
// BSPathingStreamRead: EXE_RTTI STANDIN; a partial view
// ReadFloat, ReadDouble, ReadUInt, ReadUShort, ReadBool, FromBSNavmeshBounds: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in merged headers
// BSNavmeshBounds: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN; a partial view
// BoundingBoxMin, BoundingBoxMax, pTriangles, pVertices, uiNumTriangles, uiNumVertices, NavMeshBoundsTriangle: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged BSCompressedNavmeshBounds_11ecc00.h
// BSCompressedNavmeshBounds, NiPoint3: from unmapped/support/BSCompressedNavmeshBounds_11ecb00.h and gamebryo/nimain/NiPoint3_331c458.h, labelled there
// BSTArray::DestructItems, BSTArray::Clear: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); bodies run through the merged bscore/BSTArray_3c39c0.h
// ReadInt64, ReadInt, ReadNavMeshID, ReadPathingCell11b8ac0, ReadIndexArray11eae60, StoredObjectArrayLoader_79b0c0, Load, Read, a_value, a_navMeshID, a_stream, a_array, a_cell, value, old, held, unk<offset>, Unk_<slot>: GUESS(low)
// BSScrapArray: from bscore/BSTArray_3c39c0.h, labelled there
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bscore/memorymanager_memory.h:50 resembles operatornew (found by the similarity check after the draft; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_00540000_o2.cpp:6447 resembles operatornew (found by the similarity check after the draft; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1400872f0.cpp:10 resembles operatornew (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1403fcc20.cpp:89 resembles BSTSmartPointerIntrusiveRefCount::Acquire (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140dc0000_9_f4.cpp:40 resembles BSTSmartPointerIntrusiveRefCount::Release (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141290000_d_f4.cpp:160 resembles BSTSmartPointer::~BSTSmartPointer (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142520000_7_f4_mbstarray.cpp:110 resembles BSTSmartPointer::operator= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

#include "../../bscore/BSTArray_3c39c0.h"
#include "../../bscore/MemoryManager.h"
#include "../../unmapped/support/BSCompressedNavmeshBounds_11ecb00.h"
#include "../../unmapped/support/FreeFunction_10c240.h"

// Game code takes its memory from the engine's own manager.
inline void* operator new(std::size_t a_size)
{
    return MemoryManager::Instance().Allocate(a_size, 0, false);
}

// The same for arrays.
inline void* operator new[](std::size_t a_size)
{
    return MemoryManager::Instance().Allocate(a_size, 0, false);
}

class BSNavmesh;

// The count that shared pathing objects carry as a base class.
struct BSIntrusiveRefCounted
{
    std::uint32_t _refCount;  // 00
};

// How a smart pointer counts the holders of its object, as in the merged Pathing_11bf0c0.h; that header cannot follow the standard headers.
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    // Adds one holder.
    static void Acquire(T* a_ptr)
    {
        // the count is shared between threads
        _InterlockedIncrement(reinterpret_cast<long*>(&a_ptr->_refCount));
    }

    // Takes one holder off; the last one deletes the object.
    static void Release(T* a_ptr)
    {
        // the count is shared between threads
        if (_InterlockedDecrement(reinterpret_cast<long*>(&a_ptr->_refCount)) == 0) {
            delete a_ptr;
        }
    }
};

// Holds one reference to a shared object, as in the merged Pathing_11bf0c0.h.
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // Holds nothing yet.
    BSTSmartPointer() : _ptr(nullptr) {}

    // Gives the reference back.
    ~BSTSmartPointer()
    {
        T* const held = _ptr;
        if (held) {
            RefManager<T>::Release(held);
        }
    }

    // Shares the other pointer's object and gives the old one back.
    BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
    {
        T* const old = _ptr;
        T* const value = a_rhs._ptr;
        if (value != old) {
            if (value) {
                RefManager<T>::Acquire(value);
            }
            _ptr = value;
            if (old) {
                RefManager<T>::Release(old);
            }
        }
        return *this;
    }

    T* _ptr;  // 00
};

// The cell that a mesh belongs to for the path search.
class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();  // 00
};

// A door that the path search can go through.
class BSPathingDoor : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingDoor();  // 00
};

// The stream that the stored pathing data is read from.
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();                                  // 00
    virtual bool ReadFloat(float& a_value);                          // 01
    virtual bool ReadDouble(double& a_value);                        // 02
    virtual bool ReadInt64(std::int64_t& a_value);                   // 03
    virtual bool ReadUInt(std::uint32_t& a_value);                   // 04
    virtual bool ReadInt(std::int32_t& a_value);                     // 05
    virtual bool ReadUShort(std::uint16_t& a_value);                 // 06
    virtual void Unk_07();                                           // 07
    virtual void Unk_08();                                           // 08
    virtual void Unk_09();                                           // 09
    virtual bool ReadBool(bool& a_value);                            // 0A
    virtual void Unk_0B();                                           // 0B
    virtual bool ReadNavMeshID(std::uint32_t& a_navMeshID);          // 0C
};

struct StoredObjectArrayLoader_79b0c0
{
    // The merged bscore/StoredObjectArrayLoader_79b0c0.h has this as a template over its own stream and array.
    static bool Load(BSPathingStreamRead& a_stream, BSScrapArray<BSTSmartPointer<BSPathingDoor>>& a_array);  // callee at 0x11eb1f0
};

bool ReadPathingCell11b8ac0(BSPathingStreamRead& a_stream, BSTSmartPointer<BSPathingCell>& a_cell);  // callee at 0x11b8ac0
bool ReadIndexArray11eae60(BSPathingStreamRead& a_stream, BSScrapArray<std::uint32_t>& a_array);     // callee at 0x11eae60

// The outline of a mesh with full-size coordinates; the members are those of the merged BSCompressedNavmeshBounds_11ecc00.h.
struct BSNavmeshBounds
{
    struct NavMeshBoundsTriangle;

    BSNavmeshBounds();                         // callee at 0x11ebd20
    ~BSNavmeshBounds();                        // callee at 0x11ebd60
    void Read(BSPathingStreamRead& a_stream);  // callee at 0x11ebe20

    NiPoint3               BoundingBoxMin;  // 00
    NiPoint3               BoundingBoxMax;  // 0C
    NavMeshBoundsTriangle* pTriangles;      // 18
    NiPoint3*              pVertices;       // 20
    std::uint16_t          uiNumTriangles;  // 28
    std::uint16_t          uiNumVertices;   // 2A
};
static_assert(sizeof(BSNavmeshBounds) == 0x30, "BSNavmeshBounds size");

// What the path search knows about one navigation mesh without loading it.
class BSNavmeshInfo
{
public:
    // Reads the entry from the stored data.
    void Load(BSPathingStreamRead& a_stream);  // compared: 0x11ea0e0

    std::uint32_t                   navMeshID;            // 00
    NiPoint3                        approxLocation;       // 04
    BSTSmartPointer<BSPathingDoor>* connectedDoorsArray;  // 10
    std::uint32_t*                  adjacentMeshesArray;  // 18
    std::uint16_t                   connectedDoorCount;   // 20
    std::uint16_t                   adjacentMeshCount;    // 22
    float                           preferredPercent;     // 24
    BSNavmesh*                      navMesh;              // 28
    BSCompressedNavmeshBounds*      bounds;               // 30
    BSTSmartPointer<BSPathingCell>  pathingCell;          // 38
    std::uint16_t                   preferredStartIndex;  // 40
    std::uint8_t                    uiFlags;              // 42
};
static_assert(offsetof(BSNavmeshInfo, connectedDoorsArray) == 0x10, "BSNavmeshInfo::connectedDoorsArray offset");
static_assert(offsetof(BSNavmeshInfo, uiFlags) == 0x42, "BSNavmeshInfo::uiFlags offset");
static_assert(sizeof(BSNavmeshInfo) == 0x48, "BSNavmeshInfo size");
