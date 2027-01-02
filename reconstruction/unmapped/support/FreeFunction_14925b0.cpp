// Source exposure: mixed (community declarations and sibling names through the included headers, labelled there; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing, using bsscript/ObjectTypeInfo_1492e00.h and bsscript/ObjectTypeInfo_1495210.h.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// 0x14925b0 Function14925b0
// Adapted bodies: none.
#include "FreeFunction_14925b0.h"

// Checks whether the named static function carries the given user flag.
bool Function14925b0(
    const BSScript::ObjectTypeInfo* a_type,
    const BSFixedString& a_funcName,
    const BSFixedString& a_flagName,
    bool a_requireLinkedValid)
{
    bool result = false;
    BSTSmartPointer<BSScript::IFunction> func;

    bool hasFunc = false;
    if (a_type->IsLinked(a_requireLinkedValid)) {
        const BSScript::ObjectTypeInfo::GlobalFuncInfo* info = a_type->FindGlobalFunction(a_funcName.value);
        if (info) {
            func = info->func;
            hasFunc = true;
        }
    } else if (a_type->linkedValid == BSScript::ObjectTypeInfo::kNotLinked && !a_requireLinkedValid) {
        BSScript::IFunction* found = BSScript::SearchUnlinkedFunctions(*a_type, true, nullptr, a_funcName);
        if (found) {
            func.reset(found);
            hasFunc = true;
        }
    }

    if (hasFunc) {
        const std::uint32_t flags = func->GetUserFlags();
        if (flags != 0) {
            std::uint32_t mask = 0;
            if (a_type->IsLinkedValid()) {
                const BSScript::ObjectTypeInfo::UserFlagInfo* flag = FindUserFlag_14925b0(a_type, a_flagName.value);
                if (flag) {
                    const int index = static_cast<int>(flag - a_type->GetUserFlagIter());
                    mask = static_cast<std::uint32_t>(1 << index);
                }
            }
            result = (flags & mask) != 0;
        }
    }

    return result;
}
