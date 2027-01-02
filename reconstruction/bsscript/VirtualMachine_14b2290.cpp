// Source exposure: mixed (the pinned image listing and its run-time type information; community declarations; CrashLogger PDB names; 2013 map names; through the included merged headers also FO4 PDB hints and sibling sources).
// Code origin: original reconstruction; names as labelled in the headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// 0x14b2290 BSScript::Internal::VirtualMachine::SetCallableFromTasklets1
// CI hash: 0x14b2290 ?SetCallableFromTasklets1@VirtualMachine@Internal@BSScript@@UEAAXPEBD00_N@Z
// Adapted bodies: through the included headers BSTSmartPointer (:8, :13, :42, :59, :66, :107, :113, :166 and :178 of include/RE/B/BSTSmartPointer.h; an assignment and a reset share the new object before the old one is let go); BSIntrusiveRefCounted::IncRef and DecRef (include/RE/B/BSIntrusiveRefCounted.h:13 and :19); BSSpinLock::Unlock, BSSpinLockGuard (src/RE/B/BSAtomic.cpp:54, :103 and :109); BSTScatterTable::do_find (include/RE/B/BSTHashMap.h:432) from CharmedBaryon/CommonLibSSE-NG@b93280e (MIT).
#include "VirtualMachine_14b2290.h"

namespace BSScript
{
namespace Internal
{
// Says whether a function of a linked script class, in one of its states, may be called from tasklets.
void VirtualMachine::SetCallableFromTasklets1(const char* a_className, const char* a_stateName, const char* a_fnName, bool a_callable)
{
    NonNullString className(a_className);
    NonNullString stateName;
    if (a_stateName && *a_stateName) {
        // The shared NonNullString has no assignment of its own from a plain text.
        stateName.BSFixedString::operator=(a_stateName);
    } else {
        stateName = emptyStateName33d3aa8;
    }
    BSTSmartPointer<ObjectTypeInfo> type;
    BSSpinLockGuard guard(typeInfoLock);
    if (auto entry = objectTypeMap.do_find(className)) {
        type = entry->value;
    }
    if (type) {
        BSTSmartPointer<IFunction> function;
        NonNullString fnName(a_fnName);
        if ((stateName.value == emptyStateName33d3aa8.value && type->GetFunction(fnName, function, false) && function) ||
            (type->GetMemberFunction(stateName, fnName, function, false) && function)) {
            function->SetCallableFromTasklets(a_callable);
        } else {
            char message[0x400];
            if (stateName.value == emptyStateName33d3aa8.value) {
                FormatString(message, sizeof(message), g_noFunctionText1b2a430, a_fnName, a_className);
                errorLogger->PostError(message, ErrorLogger::Severity::kError);
            } else {
                FormatString(message, sizeof(message), g_noStateFunctionText1b2a4b0, a_fnName, a_stateName, a_className);
                errorLogger->PostError(message, ErrorLogger::Severity::kError);
            }
        }
    } else {
        char message[0x400];
        if (stateName.value == emptyStateName33d3aa8.value) {
            FormatString(message, sizeof(message), g_noTypeText1b2a520, a_className, a_fnName);
            errorLogger->PostError(message, ErrorLogger::Severity::kError);
        } else {
            FormatString(message, sizeof(message), g_noTypeStateText1b2a590, a_className, a_fnName, a_stateName);
            errorLogger->PostError(message, ErrorLogger::Severity::kError);
        }
    }
}
}
}
