// Source exposure: mixed (the Fallout 4 sibling; community headers; CrashLogger PDB names; the Fallout 3 sibling and the FO4 PDB through the included headers; the pinned image listing).
// Code origin: declarations after the sibling file named below and the community headers; layouts are checked against the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142700000_1_f4.cpp:240
// UnlinkedTypes::Function, returnTypeName, docString, isNative, isGlobal, isPropertyFunction, userFlags, paramNameArray, paramTypeArray, localNameArray, localTypeArray, instructionStream: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); as in bsscript/Function_14da610.h, whose BSFixedString cannot be included together with bscore/BSFixedString.h
// UnlinkedTypes::Function::AddToStringTable: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// StringArray, StringArray::size, InstructionStream: STANDIN GUESS(low); only what their destructors need; the full classes are in bscore/BSTArray_ce0a20.h and bsscript/InstructionStream_14d7570.h
// UnlinkFunction14a1a00, a_function, a_type, a_machine, a_unlinked, a_table, heap, buffer, allocSize, unk00, unk12, unk14, unk1C: GUESS(low)
// Stack, StackFrame, IFunction, IVirtualMachine: from bsscript/StackFrame_14a1bf0.h, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "StackFrame_14a1bf0.h"

namespace BSScript
{
    namespace UnlinkedTypes
    {
        // A list of strings on a scrap heap.
        class StringArray
        {
        public:
            ~StringArray();  // callee at 0x3ba870

            void*         heap;       // 00
            void*         buffer;     // 08
            std::uint32_t allocSize;  // 10
            std::uint32_t unk14;      // 14
            std::uint32_t size;       // 18
        };
        static_assert(sizeof(StringArray) == 0x20, "StringArray size");

        // The instructions of a function. Partial view: nothing here reads them.
        class InstructionStream
        {
        public:
            ~InstructionStream();  // callee at 0x14d7400

            std::uint64_t unk00[9];  // 00
        };

        // A function of a script as its file holds it, before the types in it are looked up.
        class Function
        {
        public:
            Function();  // callee at 0x14a1170

            // Enters every string that the function uses into the table.
            void AddToStringTable(WritableStringTable* a_table) const;  // callee at 0x14da610

            BSFixedString     returnTypeName;      // 00
            BSFixedString     docString;           // 08
            bool              isNative;            // 10
            bool              isGlobal;            // 11
            std::uint16_t     unk12;               // 12
            std::uint32_t     isPropertyFunction;  // 14
            std::uint32_t     userFlags;           // 18
            std::uint32_t     unk1C;               // 1C
            StringArray       paramNameArray;      // 20
            StringArray       paramTypeArray;      // 40
            StringArray       localNameArray;      // 60
            StringArray       localTypeArray;      // 80
            InstructionStream instructionStream;   // A0
        };
        static_assert(offsetof(Function, instructionStream) == 0xA0, "Function::instructionStream offset");
    }

    // Turns a function of a type back into the form its file had; false when its class is not found.
    bool UnlinkFunction14a1a00(const BSTSmartPointer<IFunction>& a_function, const BSTSmartPointer<ObjectTypeInfo>& a_type, IVirtualMachine& a_machine, UnlinkedTypes::Function& a_unlinked);  // callee at 0x14a1a00
}
