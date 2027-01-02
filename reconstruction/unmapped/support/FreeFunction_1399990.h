// Source exposure: mixed (the pinned image listing; CrashLogger PDB names and sibling FixedVector through FixedVector_139be60.h; FreeFunction_139adf0.h).
// Code origin: original reconstruction from the pinned image listing over the included headers.
// SPDX-License-Identifier: CC0-1.0
// Function1399990, Owner_1399990, g_logChannel_20d5020, g_logFmt_1b00a10, LogFilter_1399990, LogConsoleEn_1399990, LogVerbosity_1399990, LogSinkEn_1399990, GetName_1308740, LogConsole_12f8170, LogSink_12f81e0, FindEntry_138ab20, RemoveByKey_1399800, Compact_138dc70: GUESS(low) STANDIN
// Items139be60, Item139b980, Session_1399c90, Packet_1399c90, Lock139adf0, LockGuard139adf0: declared and labelled in the included headers
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <utility>

#include "FixedVector_139be60.h"
#include "FreeFunction_1399c90.h"
#include "FreeFunction_139adf0.h"

extern std::uint32_t g_logChannel_20d5020;
extern const char   g_logFmt_1b00a10[];

bool         LogFilter_1399990(unsigned int a_channel, int a_level);                                         // callee at 0x128c360
bool         LogConsoleEn_1399990();                                                                         // callee at 0x128c380
int          LogVerbosity_1399990(unsigned int a_channel);                                                   // callee at 0x128c340
bool         LogSinkEn_1399990(int a_level, unsigned int a_channel);                                         // callee at 0x128c1a0
const char*  GetName_1308740(void* a_obj);                                                                   // callee at 0x1308740
void         LogConsole_12f8170(int a_level, const char* a_fmt, const char* a_name, int a_type, int a_sub);  // callee at 0x12f8170
void         LogSink_12f81e0(int a_level, const char* a_fmt, const char* a_name, int a_type, int a_sub);     // callee at 0x12f81e0
Item139b980* FindEntry_138ab20(Items139be60* a_entries, const std::pair<std::uint16_t, std::uint16_t>& a_key);  // callee at 0x138ab20
void         RemoveByKey_1399800(Item139b980* a_entry, std::uint64_t a_key);                                 // callee at 0x1399800
void         Compact_138dc70(Items139be60* a_entries);                                                       // callee at 0x138dc70

struct Owner_1399990
{
    void*                            unk00;      // 00
    std::uint64_t                    unk08[3];   // 08
    std::shared_ptr<Session_1399c90> session20;  // 20
    Lock139adf0                      mutex30;    // 30
    Items139be60                     entries38;  // 38
};
static_assert(offsetof(Owner_1399990, session20) == 0x20, "Owner_1399990::session20 offset");
static_assert(offsetof(Owner_1399990, mutex30) == 0x30, "Owner_1399990::mutex30 offset");
static_assert(offsetof(Owner_1399990, entries38) == 0x38, "Owner_1399990::entries38 offset");

void Function1399990(
    Owner_1399990* a_self,
    std::uint16_t  a_type,
    std::uint16_t  a_code,
    std::uint16_t  a_sub,
    std::uint64_t  a_key);  // compared: 0x1399990
