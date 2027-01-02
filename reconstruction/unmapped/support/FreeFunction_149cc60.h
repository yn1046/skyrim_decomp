// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142700000_1_f4.cpp:80
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142700000_4_o2.cpp:50
// PreSave, GetPageForFrame, GetStackFrameVariable: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// returnTypeName, docString, isNative, isGlobal, isPropertyFunction, userFlags, paramNameArray, paramTypeArray, localNameArray, localTypeArray, instructionStream: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// InstructionStream, scrapHeap, instructionCount, argumentCount, localVarBitCount, memberVarBitCount, scrapBuffer, baseInstruction, currentInstruction, head, current, tail: as in the merged bsscript/InstructionStream_14d7570.h
// BuildUnlinkedFunction, UnlinkedFunction, StringArray, CollectStrings, a_frame, a_saveLoad, a_vm, a_function, a_type, a_unlinked, a_table: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

#include "bsscript/VirtualMachine_14b9dc0.h"
#include "bsscript/WritableStringTable_14ab620.h"

namespace BSScript
{
    // Looks through the pages from the first one on.
    inline std::uint32_t Stack::GetPageForFrame(const StackFrame* a_frame) const
    {
        std::uint32_t page = 0;
        bool found = false;
        while (page < pages.size() && !found) {
            found = pages[page].page->IsInRange(a_frame);
            if (!found) {
                ++page;
            }
        }
        return page;
    }

    // The variables of a frame stand behind it. Those that do not fit in its page go on in the next one.
    // The hint saves the search for the page of the frame; a wrong hint only costs that search.
    inline Variable& Stack::GetStackFrameVariable(const StackFrame* a_frame, std::uint32_t a_index, std::uint32_t a_pageHint)
    {
        std::uint32_t page = a_pageHint;
        if (page >= pages.size() || !pages[page].page->IsInRange(a_frame)) {
            page = GetPageForFrame(a_frame);
        }
        std::uint32_t offset = static_cast<std::uint32_t>(reinterpret_cast<const char*>(a_frame + 1) - pages[page].page->buf + a_index * sizeof(Variable));
        while (offset + sizeof(Variable) > pages[page].page->pageSize) {
            const std::uint32_t pageSize = pages[page].page->pageSize;
            offset += pages[page].availableMemoryInBytes - pageSize;
            ++page;
        }
        return *reinterpret_cast<Variable*>(pages[page].page->buf + offset);
    }

    // A script function in the form it has before linking, where types are given by name.
    class UnlinkedFunction
    {
    public:
        // Names of variables, or of their types.
        struct StringArray : BSScrapArray<BSFixedString>
        {
            ~StringArray();  // callee at 0x3ba870
        };

        // The byte code of the function, with the arguments chained up behind it.
        struct InstructionStream
        {
            ~InstructionStream();  // callee at 0x14d7400

            ScrapHeap* scrapHeap;             // 00
            std::uint32_t instructionCount;   // 08
            std::uint32_t argumentCount;      // 0C
            std::uint32_t localVarBitCount;   // 10
            std::uint32_t memberVarBitCount;  // 14
            void* scrapBuffer;                // 18
            void* baseInstruction;            // 20
            void* currentInstruction;         // 28
            void* head;                       // 30
            void* current;                    // 38
            void* tail;                       // 40
        };

        UnlinkedFunction();  // callee at 0x14a1170

        // Enters every string that the function uses into the table.
        void CollectStrings(WritableStringTable& a_table) const;  // callee at 0x14da610

        NonNullString returnTypeName;         // 00
        BSFixedString docString;              // 08
        bool isNative;                        // 10
        bool isGlobal;                        // 11
        std::uint32_t isPropertyFunction;     // 14
        std::uint32_t userFlags;              // 18
        StringArray paramNameArray;           // 20
        StringArray paramTypeArray;           // 40
        StringArray localNameArray;           // 60
        StringArray localTypeArray;           // 80
        InstructionStream instructionStream;  // A0
    };
    static_assert(sizeof(UnlinkedFunction) == 0xE8, "UnlinkedFunction size");

    // Describes a linked function in its unlinked form again; false when the class that declares it is not found.
    bool BuildUnlinkedFunction(const BSTSmartPointer<IFunction>& a_function, const BSTSmartPointer<ObjectTypeInfo>& a_type, const IVirtualMachine& a_vm, UnlinkedFunction& a_unlinked);  // callee at 0x14a1a00

    // Enters the strings of a stack frame into the string table of a save.
    void PreSave(const StackFrame& a_frame, IVMSaveLoadInterface& a_saveLoad, const IVirtualMachine& a_vm);  // compared: 0x149cc60
}
