// Source exposure: mixed (the pinned image listing; the public Fallout 4 sibling decompilation; community declarations through the included header; 2013 map names).
// Code origin: the exchange follows the public Fallout 4 sibling cited below, checked against the pinned image listing; names as labelled below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142780000_e_f4.cpp:412 (adapted: the member by member exchange; CC0-1.0)
// ScriptProperty14db4f0, Swap, a_other, access, typeName, readFunction, writeFunction, variableName, docString, userFlags: GUESS(low) STANDIN
// BSFixedStringCI_14db4f0: SYMBOLS(tesv-2013-map) STANDIN; the name BSFixedStringCI, as in the merged BSTHashMapBase_14aea00.h
// BSFixedString: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); declared in the included header
// ClassTypeLeaf17eed0, QClassType, ScriptProperty14db4f0::Clear14db3c0, kRead, kWrite, kReadWrite, a_size, a_block, a_rhs, heap, block: GUESS(low)
// The destructor has the body of the merged bsscript/NamedState_14a8510.cpp, whose owner has this layout. The operator new has the body of Type14a6a50::operator new in unmapped/support/FreeFunction_14a6a50.h.
#pragma once

#include <cstddef>
#include <cstdint>

#include "../bscore/BSFixedString.h"
#include "../unmapped/support/FreeFunction_14a6a50.h"

// Gives the string that stands for no text; declared as in BSTHashMap_14b0e40.h.
class ClassTypeLeaf17eed0
{
public:
    static const BSFixedString& QClassType();  // callee at 0x17eed0
};

// A pooled string compared without regard to case.
class BSFixedStringCI_14db4f0 : public BSFixedString
{
public:
    BSFixedStringCI_14db4f0(const BSFixedString& a_rhs) : BSFixedString(a_rhs) {}
};
static_assert(sizeof(BSFixedStringCI_14db4f0) == 0x8, "BSFixedStringCI_14db4f0 size");

// A property of a script class as it is read from a compiled script.
struct ScriptProperty14db4f0
{
    // A new property can be read and written.
    ScriptProperty14db4f0() :
        access(kReadWrite),
        typeName(ClassTypeLeaf17eed0::QClassType()),
        readFunction(nullptr),
        writeFunction(nullptr),
        variableName(ClassTypeLeaf17eed0::QClassType()),
        docString(ClassTypeLeaf17eed0::QClassType()),
        userFlags(0)
    {}

    // Resets the names and frees the two functions. The image also has this body on its own, at 0x14a8510.
    ~ScriptProperty14db4f0() { Clear14db3c0(); }

    // A property on the heap stores the heap it came from in front of itself.
    static void* operator new(std::size_t a_size)
    {
        ScrapHeap*  heap = CurrentScrapHeap();
        ScrapHeap** block = static_cast<ScrapHeap**>(heap->Allocate(a_size + sizeof(ScrapHeap*), 8));
        if (block) {
            *block = heap;
            ++block;
        }
        return block;
    }
    static void operator delete(void* a_block);  // callee at 0x14a85b0

    void Clear14db3c0();  // callee at 0x14db3c0
    void Swap(ScriptProperty14db4f0& a_other);

    static constexpr std::uint32_t kRead = 1;
    static constexpr std::uint32_t kWrite = 2;
    static constexpr std::uint32_t kReadWrite = 3;

    std::uint32_t           access;         // 00
    BSFixedStringCI_14db4f0 typeName;       // 08
    Type14a6a50*            readFunction;   // 10
    Type14a6a50*            writeFunction;  // 18
    BSFixedStringCI_14db4f0 variableName;   // 20
    BSFixedString           docString;      // 28
    std::uint32_t           userFlags;      // 30
};
static_assert(offsetof(ScriptProperty14db4f0, variableName) == 0x20, "ScriptProperty14db4f0::variableName offset");
static_assert(offsetof(ScriptProperty14db4f0, userFlags) == 0x30, "ScriptProperty14db4f0::userFlags offset");
