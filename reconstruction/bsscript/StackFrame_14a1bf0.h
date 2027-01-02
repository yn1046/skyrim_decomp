// Source exposure: mixed (the Fallout 4 sibling; community headers; CrashLogger PDB names; the Fallout 3 sibling and the FO4 PDB through the included headers; the pinned image listing).
// Code origin: adapted from the sibling bodies named below; layouts and offsets are checked against the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: StackFrame::Clear, Stack::GetPageForFrame, Stack::GetStackFrameVariable, PageList::GetData, PageList::operator[] and NoneVariable, from the first file below; StackFrame::PreSave and MemoryPage::Contains, from the second
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142700000_9_f4.cpp:238
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142700000_1_f4.cpp:240
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142700000_4_o2.cpp:50 resembles Stack::GetPageForFrame (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// StackFrame::Clear, StackFrame::PreSave, Stack::GetPageForFrame, Stack::GetStackFrameVariable, Contains, GetIsStatic: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// IFunction, IFunction::GetName, IFunction::GetObjectTypeName, IFunction::GetStateName, IFunction::GetReturnType, IFunction::GetParamCount, IFunction::GetParam, IFunction::GetStackFrameSize, IFunction::GetIsNative: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); slot signatures reduced
// StackFrame, parent, previousFrame, owningFunction, owningObjectType, instructionPointer, self, size, Stack, policy, profilePolicy, pages, frames, top, returnValue, MemoryPage, pageSize, buf, MemoryPageData, page: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial views
// StackFrame::instructionsValid: CRASHLOGGER_PDB(59818@2026.10.24)
// Stack::PreSave: GUESS(low); named after StackFrame::PreSave, which it calls for each frame
// PageList, PageList::GetCount, PageList::GetData, PageList::operator[], MemoryPage::GetSize, capacity, isLocal, heapPages, localPages, count, freeBytes, NoneVariable, none, kScriptContext, unk04, unk68, unk5C, a_address, a_saveLoad, a_machine, found, offset, firstPage, lastPage, context, i: GUESS(low)
// IVirtualMachine, a_index, a_frame, a_pageHint: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// AutoMemContext, BSFixedString, BSIntrusiveRefCounted, BSTSmartPointer, IVMSaveLoadInterface, ObjectTypeInfo, Variable: from the included headers, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "../bscore/AutoMemContext.h"
#include "IFuncCallQuery_14dd760.h"

namespace BSScript
{
    class IVirtualMachine;
    class Stack;

    // The memory context that the script machine allocates in.
    constexpr std::uint32_t kScriptContext = 0x14;

    // The value of a variable that holds nothing.
    inline const Variable& NoneVariable()  // callee at 0x9f1e30
    {
        static Variable none;
        return none;
    }

    // A function of a script. Partial view: the slots after the last one called are left out.
    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IFunction();                                       // 00
        virtual const BSFixedString& GetName() const = 0;           // 01
        virtual const BSFixedString& GetObjectTypeName() const = 0;  // 02
        virtual const BSFixedString& GetStateName() const = 0;      // 03
        virtual void                 GetReturnType() const = 0;     // 04
        virtual void                 GetParamCount() const = 0;     // 05
        virtual void                 GetParam() const = 0;          // 06
        virtual void                 GetStackFrameSize() const = 0;  // 07
        virtual void                 GetIsNative() const = 0;       // 08
        virtual bool                 GetIsStatic() const = 0;       // 09
    };

    // One block of stack memory; its bytes follow the size.
    struct MemoryPage
    {
        std::uint32_t GetSize() const { return pageSize; }

        // Whether an address lies in the bytes of this page.
        bool Contains(const void* a_address) const
        {
            return static_cast<const char*>(a_address) >= buf && static_cast<const char*>(a_address) < buf + pageSize;
        }

        std::uint32_t pageSize;  // 00
        char          buf[1];    // 04
    };

    struct MemoryPageData
    {
        MemoryPage*   page;       // 00
        std::uint32_t freeBytes;  // 08
    };

    // The pages of a stack: up to three in place, more of them in a heap block.
    struct PageList
    {
        const MemoryPageData* GetData() const { return isLocal ? localPages : heapPages; }
        const MemoryPageData& operator[](std::uint32_t a_index) const { return GetData()[a_index]; }
        std::uint32_t         GetCount() const { return count; }

        std::uint32_t capacity : 31;  // 00
        std::uint32_t isLocal : 1;    // 00, the top bit
        union
        {
            MemoryPageData* heapPages;
            MemoryPageData  localPages[3];
        };                    // 08
        std::uint32_t count;  // 38
    };
    static_assert(sizeof(PageList) == 0x40, "PageList size");

    // One call that a script thread is in. Its variables follow it in the memory of the stack.
    class StackFrame
    {
    public:
        // Lets go of the function and its type and sets the object and all variables to none.
        void Clear();  // compared: 0x14a1bf0

        // Enters the texts that this call uses into the string table before a save.
        void PreSave(IVMSaveLoadInterface& a_saveLoad, IVirtualMachine& a_machine) const;

        Stack&                          parent;              // 00
        StackFrame*                     previousFrame;       // 08
        BSTSmartPointer<IFunction>      owningFunction;      // 10
        BSTSmartPointer<ObjectTypeInfo> owningObjectType;    // 18
        std::uint32_t                   instructionPointer;  // 20
        Variable                        self;                // 28
        std::uint32_t                   size;                // 38, the number of variables
        bool                            instructionsValid;   // 3C
    };
    static_assert(offsetof(StackFrame, self) == 0x28, "StackFrame::self offset");
    static_assert(sizeof(StackFrame) == 0x40, "StackFrame size");

    // The calls that a script thread is in. Partial view: the members after the return value are left out.
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        // Gives the number of the page that holds a frame, or the number of pages when none does.
        std::uint32_t GetPageForFrame(const StackFrame* a_frame) const
        {
            std::uint32_t page = 0;
            bool          found = false;
            while (page < pages.GetCount() && !found) {
                found = pages[page].page->Contains(a_frame);
                if (!found) {
                    ++page;
                }
            }
            return page;
        }

        // Gives a variable of a frame. The hint is the page of the frame; a wrong one costs a search.
        Variable& GetStackFrameVariable(const StackFrame* a_frame, std::uint32_t a_index, std::uint32_t a_pageHint) const
        {
            std::uint32_t page = a_pageHint;
            if (page >= pages.GetCount() || !pages[page].page->Contains(a_frame)) {
                page = GetPageForFrame(a_frame);
            }

            const MemoryPage* firstPage = pages[page].page;
            std::uint32_t     offset = static_cast<std::uint32_t>(reinterpret_cast<const char*>(a_frame + 1) - firstPage->buf) +
                                   a_index * static_cast<std::uint32_t>(sizeof(Variable));
            // The variables go on at the start of the next page when they do not fit.
            while (offset + sizeof(Variable) > pages[page].page->GetSize()) {
                const std::uint32_t pageSize = pages[page].page->GetSize();
                offset += pages[page].freeBytes - pageSize;
                ++page;
            }

            MemoryPage* lastPage = pages[page].page;
            return *reinterpret_cast<Variable*>(lastPage->buf + offset);
        }

        // Enters the texts that the return value and all calls use into the string table before a save.
        void PreSave(IVMSaveLoadInterface& a_saveLoad, IVirtualMachine& a_machine) const;  // compared: 0x149edc0

        std::uint32_t unk04;          // 04
        void*         policy;         // 08
        void*         profilePolicy;  // 10
        PageList      pages;          // 18
        std::uint32_t frames;         // 58
        std::uint32_t unk5C;          // 5C
        StackFrame*   top;            // 60
        std::uint64_t unk68;          // 68
        Variable      returnValue;    // 70
    };
    static_assert(offsetof(Stack, pages) == 0x18, "Stack::pages offset");
    static_assert(offsetof(Stack, top) == 0x60, "Stack::top offset");
    static_assert(offsetof(Stack, returnValue) == 0x70, "Stack::returnValue offset");
}
