// Source exposure: mixed (community declarations and sibling names through the included headers, labelled there; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing, using bsscript/ObjectTypeInfo_1492e00.h and bsscript/ObjectTypeInfo_1495210.h.
// SPDX-License-Identifier: CC0-1.0
// Function14925b0, FindUserFlag_14925b0, a_type, a_funcName, a_flagName, a_requireLinkedValid, a_name, result, func, hasFunc, info, found, flags, mask, flag, index: GUESS(low)
// BSScript, ObjectTypeInfo, GlobalFuncInfo, UserFlagInfo, IFunction, BSTSmartPointer, SearchUnlinkedFunctions, BSFixedString, IsLinked, FindGlobalFunction, linkedValid, kNotLinked, IsLinkedValid, GetUserFlags, GetUserFlagIter, value, reset: from bsscript/ObjectTypeInfo_1495210.h and included headers, labelled there
#pragma once

#include "bsscript/ObjectTypeInfo_1492e00.h"
#include "bsscript/ObjectTypeInfo_1495210.h"

const BSScript::ObjectTypeInfo::UserFlagInfo* FindUserFlag_14925b0(
    const BSScript::ObjectTypeInfo* a_type, const char* a_name);  // callee at 0x1496840

bool Function14925b0(
    const BSScript::ObjectTypeInfo* a_type,
    const BSFixedString& a_funcName,
    const BSFixedString& a_flagName,
    bool a_requireLinkedValid);  // compared: 0x14925b0
