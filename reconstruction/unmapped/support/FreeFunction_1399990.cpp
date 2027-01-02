// Source exposure: mixed (the pinned image listing; CrashLogger PDB names and sibling FixedVector through FixedVector_139be60.h; FreeFunction_139adf0.h).
// Code origin: original reconstruction from the pinned image listing over the included headers.
// SPDX-License-Identifier: CC0-1.0
// 0x1399990 Function1399990
// Adapted bodies: none.
#include "FreeFunction_1399990.h"

// Removes a_key from the matching (a_type, a_sub) entry, notifies the active session if empty, and erases the entry.
void Function1399990(
    Owner_1399990* a_self,
    std::uint16_t  a_type,
    std::uint16_t  a_code,
    std::uint16_t  a_sub,
    std::uint64_t  a_key)
{
    if (!LogFilter_1399990(g_logChannel_20d5020, 0)) {
        if (LogConsoleEn_1399990() && LogVerbosity_1399990(g_logChannel_20d5020) <= 0) {
            LogConsole_12f8170(0, g_logFmt_1b00a10, GetName_1308740(a_self->unk00), a_type, a_sub);
        }
        if (LogSinkEn_1399990(0, g_logChannel_20d5020)) {
            LogSink_12f81e0(0, g_logFmt_1b00a10, GetName_1308740(a_self->unk00), a_type, a_sub);
        }
    }

    LockGuard139adf0 lock(&a_self->mutex30);

    const std::pair<std::uint16_t, std::uint16_t> key(a_type, a_sub);
    Item139b980* const it = FindEntry_138ab20(&a_self->entries38, key);
    if (it != a_self->entries38.end()) {
        RemoveByKey_1399800(it, a_key);
        if (it->payload.count == 0) {
            {
                const std::shared_ptr<Session_1399c90> session = std::atomic_load(&a_self->session20);
                if (session && session->conn30 && !session->conn30->IsClosed() && !session->flag49.load()) {
                    const std::uint16_t value = a_sub;
                    session->Send(Packet_1399c90(a_type, a_code, &value, &value + 1));
                }
            }
            a_self->entries38.erase(it);
            Compact_138dc70(&a_self->entries38);
        }
    }
}
