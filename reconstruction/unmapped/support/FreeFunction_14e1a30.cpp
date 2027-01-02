// Source exposure: mixed (the pinned image listing and its run-time type information; community declarations; CrashLogger PDB names; 2013 map names; through the included merged headers also FO4 PDB hints and sibling sources).
// Code origin: original reconstruction from the pinned image listing; declarations and container templates from the included headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x14e1a30 Function14e1a30
// CI hash: 0x14e1a30 ?Function14e1a30@@YA_NPEAVLinkerProcessor@BSScript@@AEBV?$BSTSmartPointer@VIFunction@BSScript@@@@PEAULinkedObject_14e1a30@@@Z
// Adapted bodies: none in this unit; container and smart-pointer bodies come from the included headers, labelled there.
// PostFormattedError, a_severity, a_format, a_arg1, a_arg2, a_arg3, added, funcName, stateName, stateMap, existing, stateFound, message, previous: GUESS(low)
#include "FreeFunction_14e1a30.h"

namespace
{
// Formats a three-string diagnostic message and posts it to a_linker's error handler.
inline void PostFormattedError(
    BSScript::LinkerProcessor*      a_linker,
    BSScript::ErrorLogger::Severity a_severity,
    const char*                     a_format,
    const char*                     a_arg1,
    const char*                     a_arg2,
    const char*                     a_arg3)
{
    char message[1024];
    FormatString(message, sizeof(message), a_format, a_arg1, a_arg2, a_arg3);
    a_linker->errorHandler->PostError(message, a_severity);
}
}  // namespace

// Validates a linked function against any existing entry in its state and stores it in a_dest.
bool Function14e1a30(
    BSScript::LinkerProcessor*                  a_linker,
    const BSTSmartPointer<BSScript::IFunction>& a_func,
    LinkedObject_14e1a30*                       a_dest)
{
    bool added = (a_func.get() != nullptr);
    if (added) {
        const BSFixedString& funcName = a_func->GetName();
        const BSFixedString& stateName = a_func->GetStateName();
        FunctionMap_14e1a30* stateMap = nullptr;
        BSTSmartPointer<BSScript::IFunction> existing;

        bool stateFound = true;
        if (stateName.value == emptyStateName33d3b50.value) {
            a_dest->emptyStateFunctions.Lookup(funcName, existing);
        } else {
            stateFound = a_dest->namedStates.Lookup(stateName, stateMap) && stateMap != nullptr;
            if (stateFound) {
                stateMap->Lookup(funcName, existing);
            }
        }

        if (stateFound) {
            if (existing) {
                if (!existing->GetIsNative()) {
                    PostFormattedError(a_linker, BSScript::ErrorLogger::Severity::kWarning, g_duplicateFmt1b2e670, funcName.value, stateName.value, a_dest->name.value);
                    added = false;
                } else if (existing->GetIsNative() && !a_func->GetIsNative()) {
                    PostFormattedError(a_linker, BSScript::ErrorLogger::Severity::kWarning, g_nativeOverrideFmt1b2e6e0, funcName.value, stateName.value, a_dest->name.value);
                } else if (existing->GetIsNative() && a_func->GetIsNative()) {
                    if (!a_linker->HaveSameSignature(a_func.get(), existing.get())) {
                        PostFormattedError(a_linker, BSScript::ErrorLogger::Severity::kError, g_nativeMismatchFmt1b2e750, funcName.value, stateName.value, a_dest->name.value);
                    } else {
                        added = false;
                    }
                }
            }
            if (added) {
                if (stateMap) {
                    NoOpPreviousValueFunctor<BSTSmartPointer<BSScript::IFunction>> previous;
                    stateMap->SetAtImpl(funcName, a_func, previous);
                } else {
                    NoOpPreviousValueFunctor<BSTSmartPointer<BSScript::IFunction>> previous;
                    a_dest->emptyStateFunctions.SetAtImpl(funcName, a_func, previous);
                }
            }
        } else {
            PostFormattedError(a_linker, BSScript::ErrorLogger::Severity::kWarning, g_missingStateFmt1b2e628, funcName.value, stateName.value, a_dest->name.value);
            added = false;
        }
    }
    return added;
}
