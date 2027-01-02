// Source exposure: mixed (the pinned image listing and its run-time type information; community declarations; through the included merged headers also CrashLogger PDB names, 2013 map names, FO4 PDB hints and sibling sources; a sibling symbol map).
// Code origin: original reconstruction from the pinned image listing over the included headers, except the bodies listed under Adapted bodies; names as labelled in the header.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// 0x14bdbe0 BSScript::Internal::VirtualMachine_14bdbe0::CallPropertyAccessor
// CI hash: 0x14bdbe0 ?CallPropertyAccessor@VirtualMachine_14bdbe0@Internal@BSScript@@QEAA_N_NAEBV?$BSTSmartPointer@VObject@BSScript@@@@AEBVBSFixedString@@AEBVIFunctionArguments@3@PEAVVariable@3@@Z
// 0x14bcd00 BSScript::Internal::VirtualMachine_14bdbe0::Add
// CI hash: 0x14bcd00 ?Add@VirtualMachine_14bdbe0@Internal@BSScript@@QEAAXIIPEAVVariable@3@AEAV?$BSTSmartPointer@VStack@BSScript@@@@@Z
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTScatterTable.h:228 (BSTScatterTable::GetNewEntry, through bsscript/BSTHashMap_14b0e40.h)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_005e0000_o2.cpp:27019 (AutoMemContext::AutoMemContext, through bscore/AutoMemContext.h; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_142742870.cpp:230 resembles RawFuncCallQuery::operator new (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Adapted bodies: Register, the constructors of RawFuncCallQuery and ArgumentArray, ArgumentArray::Reserve and Add from merged units of this repository, in the header and named there.
// Adapted bodies, run from the included headers: BSTSmartPointer, BSIntrusiveRefCounted::IncRef and DecRef, BSSpinLock::Unlock, BSSpinLockGuard, BSTArray data, size and clear (bsscript/BSTHashMap_14b0e40.h) and the constructor and destructor of Variable (bsscript/ObjectTypeInfo_1492e00.h) from CharmedBaryon/CommonLibSSE-NG@b93280e (MIT); BSTScatterTable::SetAtImpl, HashOf and ConstructEntry (bsscript/BSTHashMap_14b0e40.h) from merged units of this repository; BSTScatterTable::GetNewEntry (bsscript/BSTHashMap_14b0e40.h) from fo4-private@1b765c70 src/BSCore/BSTScatterTable.h:228 (author-permission); BSTHashMap::Lookup (bsscript/BSTHashMap_14ca280.h) from the merged unmapped/support/Map5414f0.cpp (MIT); AutoMemContext::AutoMemContext (bscore/AutoMemContext.h) after momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_005e0000_o2.cpp:27019 (CC0-1.0).
// BSTScatterTable::GetNewEntry: SIBLING(fo4-private@1b765c70, author-permission); declared in the included bsscript/BSTHashMap_14b0e40.h
// The constructor of AutoMemContext: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0); from the included bscore/AutoMemContext.h
#include "VirtualMachine_14bdbe0.h"

namespace BSScript
{
namespace Internal
{
// Queues a call of the read or write function of a property on a new stack; returns whether that worked. A failure is logged and the stack is removed again.
bool VirtualMachine_14bdbe0::CallPropertyAccessor(bool a_isGetter, const BSTSmartPointer<Object>& a_obj, const BSFixedString& a_propertyName, const IFunctionArguments& a_args, Variable* a_value)
{
    bool queued = false;
    if (a_obj) {
        BSTSmartPointer<ObjectTypeInfo> type;
        type = a_obj->type;
        AutoMemContext context(kScriptGeneralContext);
        BSScrapArray<Variable> args;
        if (a_args(args)) {
            const Variable self = Function14c9aa0(a_obj, this);
            BSTSmartPointer<IFuncCallQuery> query(new RawFuncCallQuery(
                a_isGetter ? IFuncCallQuery::CallType::kGetter : IFuncCallQuery::CallType::kSetter,
                type, a_propertyName, self, args));
            BSTSmartPointer<Stack> stack;
            Register(0, a_value, stack);
            queued = stack && QueueFunctionCall(stack.get(), query);
            if (!queued) {
                char message[kMessageSize];
                const char* const typeName = type->name.value;
                const char* const propertyName = a_propertyName.value;
                FormatString(message, sizeof(message), accessorFailedFormat, a_isGetter ? getterWord : setterWord,
                    propertyName, typeName);
                errorLogger->PostError(message, ErrorLogger::Severity::kError);
                RemoveStack(stack.get());
            }
        }
    }
    return queued;
}
}
}
