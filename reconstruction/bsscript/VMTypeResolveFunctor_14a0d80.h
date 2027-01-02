// Source exposure: mixed (community declarations and CrashLogger PDB names; the pinned image listing; through the included merged headers also 2013 map names, FO4 PDB hints and sibling sources; the executable's run-time type information).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: TypeInfo constructors (src/RE/T/TypeInfo.cpp:8 to :154) from CharmedBaryon/CommonLibSSE-NG@b93280e (MIT), through bsscript/ObjectTypeInfo_1492e00.h; BSTSmartPointer constructor, destructor and operator bool (include/RE/B/BSTSmartPointer.h) and BSIntrusiveRefCounted::DecRef (include/RE/B/BSIntrusiveRefCounted.h:19) from the same, through bsscript/BSTHashMap_14b0e40.h; the constructor of BSFixedStringCS from a text, from the merged bscore/BSFixedStringCS_14dd760.h.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141000000_d_f4.cpp:36 resembles BSIntrusiveRefCounted::DecRef (found by the origin check after drafting; not opened while drafting; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142790000_4_f4.cpp:215 (BSFixedStringCS; names only; CC0-1.0)
// BSScript::VMTypeResolveFunctor: EXE_RTTI; there in an anonymous namespace
// Func1: CRASHLOGGER_PDB(59818@2026.10.24); there BSScript__anonymous_namespace__VMTypeResolveFunctor::Func1
// IVirtualMachine, GetScriptObjectType1, TypeInfo, ObjectTypeInfo, BSTSmartPointer: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); from the included headers
// BSFixedStringCS: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the included bscore/BSFixedStringCS_14dd760.h
// vm, a_name, a_typeOut, a_elementName, a_object, a_isArray: GUESS(low)
// Function14ad440, g_defaultName_17f95a0, g_stringName1b24740, g_intName1a70130, g_floatName1b24748, g_boolName1b24750: GUESS(low)
// noneName, stringName, intName, floatName, boolName, typeName, resolved, isArray, MakeObjectType: GUESS(low)
#pragma once

#include <cstdint>

#include "bscore/BSFixedStringCS_14dd760.h"
#include "bsscript/VirtualMachine_14b0e40.h"

extern const char g_defaultName_17f95a0[];   // data at 0x17f95a0
extern const char g_stringName1b24740[];  // data at 0x1b24740
extern const char g_intName1a70130[];    // data at 0x1a70130
extern const char g_floatName1b24748[];  // data at 0x1b24748
extern const char g_boolName1b24750[];   // data at 0x1b24750

// The merged unmapped/support/FreeFunction_14ad440.h declares this with a stand-in for the string class.
// Removes a trailing pair of brackets from a type name and tells whether there was one.
bool Function14ad440(const BSFixedString& a_name, BSFixedString& a_elementName);  // callee at 0x14ad440

namespace BSScript
{
    class VMTypeResolveFunctor
    {
    public:
        virtual ~VMTypeResolveFunctor();
        virtual bool Func1(const BSFixedString& a_name, TypeInfo& a_typeOut);  // compared: 0x14a0d80

        IVirtualMachine* vm;  // 08
    };
}
