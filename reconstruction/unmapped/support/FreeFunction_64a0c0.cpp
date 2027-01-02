// Source exposure: mixed (pinned image listing and shared declarations with CrashLogger PDB, symbol, community and sibling names through Obj649e00.h, labelled there).
// Code origin: original reconstruction from the pinned image listing using shared declarations from Obj649e00.h.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x64a0c0 Function64a0c0
// Adapted bodies: none.
#include "FreeFunction_64a0c0.h"

// Finds the queued request matching handle, submits it to the service, maps the status code, and notifies any callback.
int Function64a0c0(Obj649e00* self, std::int64_t handle, Names649e00& names)
{
    int result = 3;
    unsigned index = BSTArrayBase::kNoIndex;
    for (unsigned i = 0; i < self->requests.QSize(); ++i)
    {
        if (self->requests[i].handle == handle)
        {
            index = i;
            break;
        }
    }

    if (index != BSTArrayBase::kNoIndex)
    {
        self->requests[index].done = true;
        switch (g_service3210eb0->Send(names, self->requests[index].data, self->requests[index].Text(),
            self->requests[index].First(), self->requests[index].Option()))
        {
            case 0:
                result = 0;
                break;
            case 1:
            case 2:
                result = 5;
                break;
            case 3:
                result = 6;
                break;
            case 4:
                result = 7;
                break;
            case 5:
                result = 8;
                break;
            case 6:
                result = 9;
                break;
            default:
                break;
        }

        if (self->callback)
        {
            const char* name = self->requests[index].Second();
            self->callback(result, name);
        }
    }

    return result;
}
