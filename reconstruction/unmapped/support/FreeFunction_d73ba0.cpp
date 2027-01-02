// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; it follows the merged sister function in FreeFunction_d73ab0.cpp.
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: Functiond73ba0 follows Functiond73ab0 of unmapped/support/FreeFunction_d73ab0.cpp (CC0-1.0)
// 0xd73ba0 Functiond73ba0
// name, request, element, rest: GUESS(low)
#include "FreeFunction_d73ba0.h"

// Asks the owner's resolver for the first part of a colon-separated path. The element found gets the rest of the path, if
// there is one, and is attached. Without an owner, a resolver or an element nothing happens.
void Functiond73ba0(Binding_d73ab0* a_binding, const StringView_d73ab0& a_path)
{
    const StringView_d73ab0 name = a_path.GetNextToken(':');
    if (a_binding->owner && a_binding->owner->resolver) {
        // BUG: the empty value is gone once the request is made, and the request keeps its address.
        NameRequestd73ba0     request(a_binding->owner, name, FormatValued73ba0());
        Element_d73ab0* const element = a_binding->owner->resolver->Resolve(request);
        if (element) {
            const StringView_d73ab0 rest = StringView_d73ab0(a_path).TrimLeft(name.size + 1);
            if (rest.size) {
                element->SetPath(rest);
            }
            a_binding->owner->Attach(a_binding, element, true);
        }
    }
}
