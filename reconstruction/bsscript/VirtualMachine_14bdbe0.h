// Source exposure: mixed (the pinned image listing and its run-time type information; community declarations; through the included merged headers also CrashLogger PDB names, 2013 map names, FO4 PDB hints and sibling sources; a sibling symbol map).
// Code origin: original reconstruction from the pinned image listing over the included headers, except the bodies listed under Adapted bodies; names as labelled below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: Register from this repository, copied from the merged unmapped/support/ScriptStackRegistry14bcb20.cpp (MIT) onto the members of the included VirtualMachine; the constructors of RawFuncCallQuery and ArgumentArray and ArgumentArray::Reserve and Add from this repository, copied from the merged unmapped/support/RawFuncCallQuery_14c65a0.h and .cpp (CC0-1.0) onto the included classes.
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTScatterTable.h:228 (BSTScatterTable::GetNewEntry, through bsscript/BSTHashMap_14b0e40.h)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_005e0000_o2.cpp:27019 (AutoMemContext::AutoMemContext, through bscore/AutoMemContext.h; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_142742870.cpp:230 resembles RawFuncCallQuery::operator new (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Adapted bodies, run from the included headers: BSTSmartPointer, BSIntrusiveRefCounted::IncRef and DecRef, BSSpinLock::Unlock, BSSpinLockGuard, BSTArray data, size and clear (bsscript/BSTHashMap_14b0e40.h) and the constructor and destructor of Variable (bsscript/ObjectTypeInfo_1492e00.h) from CharmedBaryon/CommonLibSSE-NG@b93280e (MIT); BSTScatterTable::SetAtImpl, HashOf and ConstructEntry (bsscript/BSTHashMap_14b0e40.h) from merged units of this repository; BSTScatterTable::GetNewEntry (bsscript/BSTHashMap_14b0e40.h) from fo4-private@1b765c70 src/BSCore/BSTScatterTable.h:228 (author-permission); BSTHashMap::Lookup (bsscript/BSTHashMap_14ca280.h) from the merged unmapped/support/Map5414f0.cpp (MIT); AutoMemContext::AutoMemContext (bscore/AutoMemContext.h) after momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_005e0000_o2.cpp:27019 (CC0-1.0).
// BSTScatterTable::GetNewEntry: SIBLING(fo4-private@1b765c70, author-permission); declared in the included bsscript/BSTHashMap_14b0e40.h
// The constructor of AutoMemContext: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0); from the included bscore/AutoMemContext.h
// BSScript::Internal::RawFuncCallQuery: EXE_RTTI
// VirtualMachine_14bdbe0: GUESS(low) STANDIN; the VirtualMachine of the included header with members that it does not declare
// CallPropertyAccessor, QueueFunctionCall, RemoveStack, NewStack, NewStack::NewStack: GUESS(low)
// Register, Add, g_idWarning14bcb20: GUESS(low); as in the merged unmapped/support/ScriptStackRegistry14bcb20.h
// ArgumentStorage, ArgumentCount, ArgumentCount::IAllocatorFunctor, ArgumentCount::size, ArgumentStorage::data, ArgumentStorage::capacity, ArgumentArray, ArgumentArray::Reserve, ArgumentArray::Add: GUESS(low) STANDIN
// InitialReserve: CRASHLOGGER_PDB(59818@2026.10.24); there BSTArrayBase::InitialReserve
// ArgumentCount::AddUninitialized: SYMBOLS(tesv-2013-map); as BSTArrayBase::AddUninitialized in the included bsscript/BSTHashMap_14b0e40.h
// Function14c9aa0, a_object, a_unused: GUESS(low); as in the merged bsscript/FreeFunction_14c9aa0.h
// IFuncCallQuery: from bsscript/CodeTasklet_14d16e0.h, labelled there
// IFunctionArguments, IFunctionArguments::operator(): COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// callType, objType, name, self, args: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); members of RawFuncCallQuery
// a_callType, a_obj, a_propertyName: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); parameters
// getterWord, setterWord, accessorFailedFormat, kMessageSize: GUESS(low)
// a_isGetter, a_args, a_value, a_kind, a_id, a_stack, a_query, a_type, a_name, a_self, a_functor, a_count, a_capacity, a_elemSize, a_item, a_policy, a_profile, a_size: GUESS(low); parameters
// guard, existing, message, context, previous, functor, argument, end, index: GUESS(low); locals
// BSFixedStringCS: from the merged bscore/BSFixedStringCS_14dd760.h, labelled there
#pragma once

#include <cstddef>
#include <cstdint>
#include <new>

#include "bscore/BSFixedStringCS_14dd760.h"
#include "bsscript/BSTHashMap_14ca280.h"
#include "bsscript/CodeTasklet_14d16e0.h"
#include "bsscript/VirtualMachine_14b0e40.h"

// The two words that name the accessor in the message, and the message itself.
extern const char getterWord[];            // data at 0x1b2ab7c
extern const char setterWord[];            // data at 0x1b2ab84
extern const char accessorFailedFormat[];  // data at 0x1b2ae60
// The message for a stack number that is taken already.
extern const char g_idWarning14bcb20[];  // data at 0x1b2ad58

// The room given to a message.
constexpr std::size_t kMessageSize = 0x400;

namespace BSScript
{
    // Fills an array with the arguments of a script call.
    // NOTE: the merged bsscript/IFunctionArguments.h cannot be included: the array header it brings defines BSTArrayHeapAllocator again
    // (compiled together).
    class IFunctionArguments
    {
    public:
        virtual ~IFunctionArguments();                                     // 00, callee at 0x1496cd0
        virtual bool operator()(BSScrapArray<Variable>& a_args) const = 0;  // 01
    };
}

// Makes a script value that holds the object; the second argument is not read.
BSScript::Variable Function14c9aa0(const BSTSmartPointer<BSScript::Object>& a_object, void* a_unused);  // callee at 0x14c9aa0

namespace BSScript
{
    namespace Internal
    {
        // The heap block of the copied arguments.
        // NOTE: the included BSTArrayHeapAllocator declares neither its constructor nor its destructor, which the query calls.
        class ArgumentStorage
        {
        public:
            ArgumentStorage();   // callee at 0xce0cb0
            ~ArgumentStorage();  // callee at 0xce0f30

            void*         data;      // 00
            std::uint32_t capacity;  // 08
        };

        // The number of the copied arguments.
        // NOTE: the included BSTArrayBase does not declare InitialReserve.
        class ArgumentCount
        {
        public:
            using IAllocatorFunctor = BSTArrayBase::IAllocatorFunctor;

            ArgumentCount();   // callee at 0xce0970
            ~ArgumentCount();  // callee at 0xce0ca0

            bool InitialReserve(const IAllocatorFunctor& a_functor, std::uint32_t a_count, std::uint32_t a_elemSize);                // callee at 0xce09f0
            std::uint32_t AddUninitialized(const IAllocatorFunctor& a_functor, std::uint32_t a_capacity, std::uint32_t a_elemSize);  // callee at 0xce0a20

            std::uint32_t size;  // 00
        };

        // The arguments of a call, copied from the scratch array of the caller to the heap.
        class ArgumentArray : public ArgumentStorage, public ArgumentCount
        {
        public:
            explicit ArgumentArray(const BSScrapArray<Variable>& a_args)
            {
                Reserve(a_args.size());
                if (a_args.size() != 0) {
                    const Variable*       argument = a_args.data();
                    const Variable* const end = argument + a_args.size();
                    for (; argument != end; ++argument) {
                        Add(*argument);
                    }
                }
            }

            // Takes the room for a number of arguments.
            void Reserve(std::uint32_t a_count)
            {
                BSTArrayAllocatorFunctor<ArgumentStorage> functor(this);
                InitialReserve(functor, a_count, sizeof(Variable));
            }

            // Appends a copy of an argument; without room the array stays as it is.
            void Add(const Variable& a_item)
            {
                const std::uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<ArgumentStorage>(this), capacity, sizeof(Variable));
                if (index != 0xFFFFFFFF) {
                    new (static_cast<Variable*>(data) + index) Variable(a_item);
                }
            }
        };
        static_assert(sizeof(ArgumentArray) == 0x18, "ArgumentArray size");

        // A call of one function by name that holds all parts of the call itself.
        // NOTE: the merged bsscript/RawFuncCallQuery_14c8a10.h has the class without this constructor and with the shared array, which has no
        // step to copy a scratch array.
        class RawFuncCallQuery : public IFuncCallQuery
        {
        public:
            RawFuncCallQuery(CallType a_callType, const BSTSmartPointer<ObjectTypeInfo>& a_type, const BSFixedString& a_name, const Variable& a_self, const BSScrapArray<Variable>& a_args);

            bool GetFunctionCallInfo(CallType& a_callType, BSTSmartPointer<ObjectTypeInfo>& a_type, BSFixedString& a_name, Variable& a_self, BSScrapArray<Variable>& a_args) override;  // 01

            static void* operator new(std::size_t a_size) { return MemoryManager::Instance().Allocate(a_size, 0, false); }

            CallType callType;                        // 10
            BSTSmartPointer<ObjectTypeInfo> objType;  // 18
            BSFixedStringCS name;                     // 20
            Variable self;                            // 28
            ArgumentArray args;                       // 38
        };
        static_assert(offsetof(RawFuncCallQuery, objType) == 0x18, "RawFuncCallQuery::objType offset");
        static_assert(offsetof(RawFuncCallQuery, args) == 0x38, "RawFuncCallQuery::args offset");
        static_assert(sizeof(RawFuncCallQuery) == 0x50, "RawFuncCallQuery size");

        // Copies the parts of the call.
        // noinline: own body at 0x14c65a0, compared by the merged unit unmapped/support/RawFuncCallQuery_14c65a0.cpp; the image calls it out of line
        __declspec(noinline) inline RawFuncCallQuery::RawFuncCallQuery(CallType a_callType, const BSTSmartPointer<ObjectTypeInfo>& a_type, const BSFixedString& a_name, const Variable& a_self, const BSScrapArray<Variable>& a_args) :
            callType(a_callType),
            objType(a_type),
            name(a_name),
            self(a_self),
            args(a_args)
        {
        }

        // A script thread with the constructor that the included header does not declare.
        class NewStack : public Stack
        {
        public:
            NewStack(IMemoryPagePolicy* a_policy, IProfilePolicy* a_profile, VMStackID a_id, std::uint32_t a_kind, Variable* a_value);  // callee at 0x149e2a0

            static void* operator new(std::size_t a_size) { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        };
        static_assert(sizeof(NewStack) == sizeof(Stack), "the view adds no members");

        // The script machine with the calls used here, which the included header does not declare. It adds no members.
        class VirtualMachine_14bdbe0 : public VirtualMachine
        {
        public:
            // Runs the read or write function of a property of an object.
            bool CallPropertyAccessor(bool a_isGetter, const BSTSmartPointer<Object>& a_obj, const BSFixedString& a_propertyName, const IFunctionArguments& a_args, Variable* a_value);  // compared: 0x14bdbe0

            void Register(std::uint32_t a_kind, Variable* a_value, BSTSmartPointer<Stack>& a_stack);
            void Add(VMStackID a_id, std::uint32_t a_kind, Variable* a_value, BSTSmartPointer<Stack>& a_stack);  // compared: 0x14bcd00
            bool QueueFunctionCall(Stack* a_stack, const BSTSmartPointer<IFuncCallQuery>& a_query);              // callee at 0x14b98f0
            void RemoveStack(Stack* a_stack);                                                                    // callee at 0x14bcf80
        };
        static_assert(sizeof(VirtualMachine_14bdbe0) == sizeof(VirtualMachine), "the view adds no members");

        // Makes a stack for a number that no running stack has, hands it out and enters it among the running ones. A number that is taken changes nothing.
        // noinline: own body at 0x14bcd00, compared in VirtualMachine_14bdbe0.cpp; the image calls it out of line
        __declspec(noinline) inline void VirtualMachine_14bdbe0::Add(VMStackID a_id, std::uint32_t a_kind, Variable* a_value, BSTSmartPointer<Stack>& a_stack)
        {
            BSSpinLockGuard guard(runningStacksLock);
            BSTSmartPointer<Stack> existing;
            if (!allRunningStacks.Lookup(a_id, existing) || !existing) {
                AutoMemContext context(kScriptGeneralContext);
                a_stack = BSTSmartPointer<Stack>(new NewStack(memoryPagePolicy, profilePolicy, a_id, a_kind, a_value));
                NoOpPreviousValueFunctor<BSTSmartPointer<Stack>> previous;
                allRunningStacks.SetAtImpl(a_id, a_stack, previous);
            }
        }

        // Makes a stack under the next number, then moves that number on past those that are taken and warns about each.
        // noinline: own body at 0x14bcb20, compared by the merged unit unmapped/support/ScriptStackRegistry14bcb20.cpp; the image calls it out of line
        __declspec(noinline) inline void VirtualMachine_14bdbe0::Register(std::uint32_t a_kind, Variable* a_value, BSTSmartPointer<Stack>& a_stack)
        {
            BSSpinLockGuard guard(runningStacksLock);
            Add(nextStackID, a_kind, a_value, a_stack);
            ++nextStackID;
            BSTSmartPointer<Stack> existing;
            while (allRunningStacks.Lookup(nextStackID, existing) && existing) {
                char message[kMessageSize];
                FormatString(message, sizeof(message), g_idWarning14bcb20, nextStackID);
                errorLogger->PostError(message, ErrorLogger::Severity::kWarning);
                ++nextStackID;
            }
        }
    }
}
