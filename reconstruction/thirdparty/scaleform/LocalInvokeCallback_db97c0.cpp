// Source exposure: mixed (the pinned image listing; CrashLogger PDB names; CommonLibSSE-NG declarations; an FO4 sibling body named below by the origin check, not opened).
// Code origin: original reconstruction from the pinned image listing; the script call and the function reference follow the merged thirdparty/scaleform/ScriptCall_d364b0.h (CC0-1.0).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142060000_5_o2.cpp:185 resembles GASRefCountBase::AddRef (found by the origin check; not opened while drafting; nothing was adapted from it; CC0-1.0)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-noeh.json
// 0xdb97c0 LocalInvokeCallback::Invoke
// Adapted bodies: the inline functions of the header, from ScriptCall_d364b0.h, GASObject_d14b40.h (MIT) and GASFnCall_d0c840.h (MIT) in thirdparty/scaleform
// result: GUESS(low)
#include "LocalInvokeCallback_db97c0.h"

// Calls the function for one object with the arguments of the broadcast. What it returns is not used.
void LocalInvokeCallback::Invoke(GASEnvironment* a_environment, GASObjectInterface* a_thisObject, const FunctionReference& a_function)
{
    GASValue result;
    a_function.Invoke(ScriptCall(&result, a_thisObject, a_environment, argCount, firstArg));
}
