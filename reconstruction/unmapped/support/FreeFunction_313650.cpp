// Source exposure: binary-analysis (the pinned image listing only).
// Code origin: original reconstruction from the pinned image listing
// SPDX-License-Identifier: CC0-1.0
// 0x313650 Function313650
// Adapted bodies: none
#include "FreeFunction_313650.h"

// Visits every matching reference inside one bucket's reference array.
static inline VisitResult_313650 VisitBucket_313650(RefArray_313650* arr, Visitor_313650* visitor)
{
    VisitResult_313650 result = VisitResult_313650::kContinue;
    if (arr != nullptr)
    {
        const std::uint32_t count = arr->size;
        for (std::uint32_t i = 0; i < count; ++i)
        {
            RefPtr_313650 ref = arr->data[i];
            if (ref.ptr != nullptr && (ref.ptr->formFlags & 0x820) == 0)
            {
                if (ref.ptr->CheckA_2e66b0() || ref.ptr->CheckB_2e66e0())
                {
                    if (!visitor->target->Accept(ref.ptr))
                    {
                        result = VisitResult_313650::kStop;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

// Iterates each bucket's reference array and invokes the visitor on matching references.
VisitResult_313650 Function313650(RefMap_313650* map, Visitor_313650* visitor)
{
    RefMap_313650::Iterator it = map->begin();
    const RefMap_313650::Iterator endIt = map->end();
    VisitResult_313650 result = VisitResult_313650::kContinue;
    for (; it != endIt && result == VisitResult_313650::kContinue; it.Advance())
    {
        result = VisitBucket_313650(it->value, visitor);
    }

    return result;
}
