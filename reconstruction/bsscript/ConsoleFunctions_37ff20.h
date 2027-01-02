// Source exposure: mixed (community declarations; CrashLogger PDB names; a name of a 2013 map; the pinned image listing; sibling sources (fo4-private) through the merged bscore/BSTArray_ce0a20.h; the executable's run-time type information).
// Code origin: original reconstruction from the pinned image listing; the array class follows reconstruction/bscore/BSTArray_ce0a20.h
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: LicenseRef-Author-Permission
// Adapted bodies: BSTArray::Add after BSTArray::AddUnchecked and the destructor of BSTArrayAllocatorFunctor from the merged bscore/BSTArray_ce0a20.h (fo4-private@1b765c70 src/BSCore/BSTArray.h:332, author-permission); BSTArray::Clear after the clear of skyrim/interface/FreeFunction_90c750.h; BSTArray::~BSTArray as in the merged bscore/BSTArray.h (after CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/B/BSTArray.h:427, MIT).
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1403cae20.cpp:125 resembles BSTArray::~BSTArray (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141dc0000_5_f4_mbstarray.cpp:29 resembles BSTArray::Add (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142810000_0_o2.cpp:351 resembles BSTArray::Clear (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// ConsoleFunctions: GUESS(low); a container for console command handlers, as in the merged bsscript/ConsoleFunctions_37fdb0.h
// ConsoleFunctions::BuildBNetModArchive: CRASHLOGGER_PDB(59818@2026.10.24); there ConsoleFunc::handler::BuildBNetModArchive
// SCRIPT_PARAMETER, ScriptData, ScriptLocals, TESObjectREFR, Script, Script::ParseParameters, BSFixedString: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN; partial views
// a_paramInfo, a_scriptData, a_thisObj, a_containingObj, a_scriptObj, a_locals, a_opcodeOffsetPtr: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSTArray, BSTArrayBase, BSTArrayHeapAllocator, BSTArrayAllocatorFunctor: EXE_RTTI
// IAllocatorFunctor, Allocate, Reallocate, Deallocate, BSSystemFileStorage: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN
// BSSystemFileStorage::IsGood: CRASHLOGGER_PDB(59818@2026.10.24)
// Functionec2170, Functionec2170::first, Functionec2170::second: GUESS(low); the merged unmapped/support/Functionec2170_ec2170.h takes a plain text there, but the function copies a pooled string twice
// Functionec2310, FormatString, g_format18432c4: GUESS(low); the first two as the merged units name them
// AddUninitialized, BSTArray::Add: SIBLING(fo4-private@1b765c70, author-permission); Add is AddUnchecked of the merged bscore/BSTArray_ce0a20.h
// BSFixedString::data: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSTArray::Clear: SYMBOLS(tesv-2013-map); as in the merged bscore/BSTArray_ce0a20.h
// Free, iSize, iAllocSize, pBuffer, pAllocator, unk00, a_text, a_rhs, a_name, a_path, a_mode, a_open: GUESS(low)
// a_allocator, a_allocSize, a_itemSize, a_count, a_newCount, a_frontCount, a_shift, a_backCount, a_item, a_storage, a_files, a_buffer, a_size, a_format, count, item, index, i: GUESS(low)
// thirdFile, secondFile, firstFile, archiveName, files, path, file: GUESS(low)
// BSStorage, BSSystemFile: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN; as in the merged bssystem/BSSystemFileStorage_ec3260.h
// swapBytes, buffer, bWriteToBuffer, unk30, unk31, goodForRead: CRASHLOGGER_PDB(59818@2026.10.24); as in the same header
// WriteBuffer, _refCount, BSSystemFileStorage::file, flags, unknown04, handle: GUESS(low); as in the same header
#pragma once

#include <cstddef>
#include <cstdint>
#include <new>
#include <utility>

struct SCRIPT_PARAMETER;
class ScriptData;
class ScriptLocals;
class TESObjectREFR;

extern const char g_format18432c4[];  // data at 0x18432c4

// noexcept: as the merged bsscript/BSTHashMap_14b0e40.h declares it. The file list is still to be cleaned up at the call, the later calls that
// can throw have entries of their own, and a formatter into a fixed buffer cannot throw.
int FormatString(char* a_buffer, std::size_t a_size, const char* a_format, ...) noexcept;  // callee at 0x118990

// A pooled string; only what this command does with one.
class BSFixedString
{
public:
    BSFixedString(const char* a_text);          // callee at 0xeb0f90
    BSFixedString(const BSFixedString& a_rhs);  // callee at 0xeb1040
    BSFixedString(BSFixedString&& a_rhs);       // callee at 0xeb1090
    ~BSFixedString();                           // callee at 0xeb1100

    const char* data;  // 00
};

// Two copies of one name.
struct Functionec2170
{
    Functionec2170(const BSFixedString& a_name);  // callee at 0xec2170

    BSFixedString first;   // 00
    BSFixedString second;  // 08
};
static_assert(sizeof(Functionec2170) == 0x10, "Functionec2170 size");

class BSTArrayBase
{
public:
    // How the shared work reaches the storage of the array it is done for.
    class IAllocatorFunctor
    {
    public:
        virtual bool Allocate(std::uint32_t a_count, std::uint32_t a_itemSize) const = 0;
        virtual bool Reallocate(std::uint32_t a_newCount, std::uint32_t a_frontCount, std::uint32_t a_shift, std::uint32_t a_backCount, std::uint32_t a_itemSize) const = 0;
        virtual void Deallocate() const = 0;
        // Holds nothing to release.
        virtual ~IAllocatorFunctor() {}
    };

    BSTArrayBase();   // callee at 0xce0970
    ~BSTArrayBase();  // callee at 0xce0ca0

    // Counts one more element, which is not built yet, and returns its index.
    std::uint32_t AddUninitialized(const IAllocatorFunctor& a_allocator, std::uint32_t a_allocSize, std::uint32_t a_itemSize);  // callee at 0xce0a20

    std::uint32_t iSize;  // 00
};

// A block of the game's heap.
class BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator();   // callee at 0xce0cb0
    ~BSTArrayHeapAllocator();  // callee at 0xce0f30

    void Free();  // callee at 0xce0ed0

    void* pBuffer;             // 00
    std::uint32_t iAllocSize;  // 08
};
static_assert(sizeof(BSTArrayHeapAllocator) == 0x10, "BSTArrayHeapAllocator size");

// Forwards the calls of the shared work to one storage.
template <class A>
class BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
{
public:
    explicit BSTArrayAllocatorFunctor(A* a_allocator) : pAllocator(a_allocator) {}
    ~BSTArrayAllocatorFunctor() override {}

    bool Allocate(std::uint32_t a_count, std::uint32_t a_itemSize) const override;
    bool Reallocate(std::uint32_t a_newCount, std::uint32_t a_frontCount, std::uint32_t a_shift, std::uint32_t a_backCount, std::uint32_t a_itemSize) const override;
    void Deallocate() const override;

    A* pAllocator;  // 08
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(); }

    // Appends an element taken over from a temporary; the index is not checked.
    void Add(T&& a_item)
    {
        const std::uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), iAllocSize, sizeof(T));
        new (static_cast<T*>(pBuffer) + index) T(std::move(a_item));
    }

    // Destroys the elements and gives the storage back.
    void Clear()
    {
        if (pBuffer) {
            const std::uint32_t count = iSize;
            T* item = static_cast<T*>(pBuffer);
            for (std::uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            Free();
            iSize = 0;
        }
    }
};
static_assert(sizeof(BSTArray<Functionec2170>) == 0x18, "BSTArray size");

struct WriteBuffer;

// Something that is read from or written to. The members are those of bssystem/BSSystemFileStorage_ec3260.h, whose constructor has a flag as its
// last parameter; this command passes the number 2.
class BSStorage
{
public:
    virtual ~BSStorage();  // 00

    std::uint32_t _refCount;       // 08
    bool          swapBytes;       // 0C
    WriteBuffer*  buffer;          // 10
    bool          bWriteToBuffer;  // 18
};
static_assert(sizeof(BSStorage) == 0x20, "BSStorage size");

// A file of the system.
struct BSSystemFile
{
    std::uint32_t flags;      // 00
    std::uint32_t unknown04;  // 04
    void*         handle;     // 08
};
static_assert(sizeof(BSSystemFile) == 0x10, "BSSystemFile size");

// A file of the system that is read and written as a storage, reduced to the calls this command makes.
class BSSystemFileStorage : public BSStorage
{
public:
    BSSystemFileStorage(const char* a_path, std::uint32_t a_mode, std::uint32_t a_open);  // callee at 0xec3260
    ~BSSystemFileStorage() override;                                                    // callee at 0xec32f0

    bool IsGood();  // callee at 0xec3320

    BSSystemFile file;         // 20
    bool         unk30;        // 30
    bool         unk31;        // 31
    bool         goodForRead;  // 32
};
static_assert(sizeof(BSSystemFileStorage) == 0x38, "BSSystemFileStorage size");

std::uint32_t Functionec2310(BSSystemFileStorage& a_storage, const BSTArray<Functionec2170>& a_files);  // callee at 0xec2310

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* a_paramInfo, ScriptData* a_scriptData, std::uint32_t& a_opcodeOffsetPtr,
                                TESObjectREFR* a_thisObj, TESObjectREFR* a_containingObj, Script* a_scriptObj,
                                ScriptLocals* a_locals, ...);  // callee at 0x344ca0
};

class ConsoleFunctions
{
public:
    static bool BuildBNetModArchive(const SCRIPT_PARAMETER* a_paramInfo, ScriptData* a_scriptData, TESObjectREFR* a_thisObj,
                                    TESObjectREFR* a_containingObj, Script* a_scriptObj, ScriptLocals* a_locals, double&,
                                    std::uint32_t& a_opcodeOffsetPtr);
};
