// Source exposure: mixed (community declarations and sibling names through skyrim_shared/refs/BSPointerHandleLookup.h, labelled there; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; pointer handle lookup from BSPointerHandleLookup.h.
// SPDX-License-Identifier: CC0-1.0
// 0xa67a50 Functiona67a50
// Adapted bodies: none
#include "FreeFunction_a67a50.h"

#include <cstring>

// Checks whether a_name matches the crosshair target's interaction category.
bool Functiona67a50(void*, const NameHolder_a67a50* a_name)
{
    bool result = false;

    const BSPointerHandle<Ref_a67a50>                           handle = g_crosshairPick31e0b70->targetHandle;
    BSPointerHandleSmartPointer<HandleManager17ebe0<Ref_a67a50>> target(handle);

    const char* const name = a_name->text;
    if (StrCompare15a990c(name, g_text19b2fe8) == 0)
    {
        result = true;
    }
    else if (target)
    {
        switch (static_cast<std::uint32_t>(target->baseForm->formType))
        {
        case 0x1C:
        case 0x1D:
            // literal: OBSERVED; compared inline
            result = std::strcmp(name, "Open") == 0;
            break;
        case 0x2B:
        {
            Actor_a67a50* const actor =
                (target->formType == 0x3E) ? static_cast<Actor_a67a50*>(target.get()) : nullptr;
            if (actor)
            {
                if ((actor->lifeStateFlags & 0x1E00000u) == 0x400000u)
                {
                    // literal: OBSERVED; compared inline
                    result = std::strcmp(name, "Open") == 0;
                }
                else
                {
                    // literal: OBSERVED; compared inline
                    result = std::strcmp(name, "Attack") == 0;
                }
            }
            break;
        }
        case 0x17:
        case 0x1A:
        case 0x1B:
        case 0x1E:
        case 0x1F:
        case 0x20:
        case 0x29:
        case 0x2A:
        case 0x2D:
        case 0x2E:
        case 0x34:
            result = StrCompare15a990c(name, g_text19b2ff8) == 0;
            break;
        default:
            break;
        }
    }
    else
    {
        result = _stricmp(name, g_text18c16cc) == 0;
    }

    return result;
}
