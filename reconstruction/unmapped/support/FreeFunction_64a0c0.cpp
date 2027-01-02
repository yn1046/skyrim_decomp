// Source exposure: binary-analysis (the pinned image listing only).
// Code origin: original reconstruction from the pinned image listing
// SPDX-License-Identifier: CC0-1.0
// 0x64a0c0 Function64a0c0
// Adapted bodies: none
#include "FreeFunction_64a0c0.h"

// Finds an item by key, submits its data to the manager, maps the status code, and notifies any callback.
std::uint32_t Function64a0c0(Owner_64a0c0* self, std::uint64_t key, void* arg2)
{
    std::uint32_t result = 3;
    std::uint32_t found = static_cast<std::uint32_t>(-1);
    for (std::uint32_t i = 0; i < self->items.size; ++i)
    {
        if (self->items[i].key60 == key)
        {
            found = i;
            break;
        }
    }

    if (found != static_cast<std::uint32_t>(-1))
    {
        self->items[found].flag78 = true;

        Temp_64a0c0 temp;
        CopyField_ce7ac0(&temp, &self->items[found].data48);

        Item_64a0c0& item = self->items[found];
        bool flag = item.flag79;
        const char* name = item.name00.c_str();
        switch (Submit_608d30(g_manager_3210eb0, arg2, &item.data20, &temp, name, flag))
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
            std::uint32_t status = result;
            const char* cbName = self->items[found].name10.c_str();
            self->callback->Notify(&status, &cbName);
        }
    }

    return result;
}
