// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-gs.json
// Source exposure: mixed (the pinned image listing; UniquePtr.h, StdAllocator.h).
// Code origin: original reconstruction from the pinned image listing over the included headers.
// SPDX-License-Identifier: CC0-1.0
// Function1469e20, Text_1469e20, PendingBase_1469e20, Pending_1469e20, Callback_1469e20, Peer_1469e20, Progress_1469e20, Job_1469e20, Receiver_1469e20, Result_1469e20, g_logChannel_20d5020, g_fmtAbort_1b1d360, g_fmtError_1b1d3a8, LogFilter_1469e20, LogConsoleEn_1469e20, LogVerbosity_1469e20, LogSinkEn_1469e20, LogConsole_12f8170, LogSink_12f81e0, ErrorCodeToString_1326980, StopJob_146ced0, Continue_1464840: GUESS(low) STANDIN
// bnet::UniquePtr, bnet::impl::StdAllocator: declared and labelled in the included headers
#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "StdAllocator.h"
#include "UniquePtr.h"

extern std::uint32_t g_logChannel_20d5020;
extern const char   g_fmtAbort_1b1d360[];
extern const char   g_fmtError_1b1d3a8[];

bool        LogFilter_1469e20(unsigned int a_channel, int a_level);            // callee at 0x128c360
bool        LogConsoleEn_1469e20();                                            // callee at 0x128c380
int         LogVerbosity_1469e20(unsigned int a_channel);                      // callee at 0x128c340
bool        LogSinkEn_1469e20(int a_level, unsigned int a_channel);            // callee at 0x128c1a0
void        LogConsole_12f8170(int a_level, const char* a_fmt, ...);           // callee at 0x12f8170
void        LogSink_12f81e0(int a_level, const char* a_fmt, ...);              // callee at 0x12f81e0
const char* ErrorCodeToString_1326980(std::uint64_t a_code);                   // callee at 0x1326980

struct Text_1469e20
{
    explicit Text_1469e20(const char* a_text);      // callee at 0x1390280
    // noexcept: (1) local Text_1469e20 cleanup is live at this call; (2) Callback_1469e20::Invoke has an EH entry after it; (3) merged 0x14627a0 (FreeFunction_14627a0.h) is noexcept with a terminate state.
    Text_1469e20& operator=(Text_1469e20&& a_rhs) noexcept;  // callee at 0x14627a0

    const char* c_str() const
    {
        return heap.capacity() > 0 ? heap.data() : local;
    }

    std::vector<char, bnet::impl::StdAllocator<char>> heap;         // 000
    std::size_t                                       length;       // 018
    char                                              local[0x200]; // 020
};
static_assert(sizeof(Text_1469e20) == 0x220, "Text_1469e20 size");

struct PendingBase_1469e20
{
    std::uint8_t  unk00[0x108];  // 000
    std::uint64_t code108;       // 108
    Text_1469e20  text110;       // 110
};

struct Pending_1469e20 : PendingBase_1469e20
{
};
static_assert(offsetof(Pending_1469e20, code108) == 0x108, "Pending_1469e20::code108 offset");
static_assert(offsetof(Pending_1469e20, text110) == 0x110, "Pending_1469e20::text110 offset");

struct Callback_1469e20
{
    void Invoke(bnet::UniquePtr<PendingBase_1469e20>&& a_pending);  // callee at 0x12dd9e0

    std::uint64_t unk00;  // 00
};

struct Peer_1469e20
{
    virtual ~Peer_1469e20();  // 00
    virtual void Slot01();    // 01
    virtual void Slot02();    // 02
    virtual void Slot03();    // 03
    virtual void Slot04();    // 04 (+0x20)
};

struct Progress_1469e20
{
    void Update(std::uint64_t a_bytes);  // callee at 0x146e500
};

struct Job_1469e20
{
    std::uint8_t      unk00[0x180];             // 0000
    std::uint64_t     id180;                    // 0180
    std::uint8_t      unk188[0x50];             // 0188
    Progress_1469e20  progress1D8;              // 01D8
    std::uint8_t      unk1D9[0x11F8 - 0x1D9];   // 01D9
    std::uint64_t     bytes11F8;                // 11F8
    std::uint8_t      unk1200[0x2222 - 0x1200]; // 1200
    std::atomic<bool> terminating2222;          // 2222
    std::uint8_t      unk2223[0x5D];            // 2223
    Peer_1469e20*     peer2280;                 // 2280
};
static_assert(offsetof(Job_1469e20, id180) == 0x180, "Job_1469e20::id180 offset");
static_assert(offsetof(Job_1469e20, progress1D8) == 0x1D8, "Job_1469e20::progress1D8 offset");
static_assert(offsetof(Job_1469e20, bytes11F8) == 0x11F8, "Job_1469e20::bytes11F8 offset");
static_assert(offsetof(Job_1469e20, terminating2222) == 0x2222, "Job_1469e20::terminating2222 offset");
static_assert(offsetof(Job_1469e20, peer2280) == 0x2280, "Job_1469e20::peer2280 offset");

void StopJob_146ced0(Job_1469e20* a_job);  // callee at 0x146ced0

struct Receiver_1469e20
{
    std::uint8_t                     unk00[0x40];  // 00
    Job_1469e20*                     job40;        // 40
    std::uint8_t                     unk48[0x10];  // 48
    Callback_1469e20                 callback58;   // 58
    bnet::UniquePtr<Pending_1469e20> pending60;    // 60
};
static_assert(offsetof(Receiver_1469e20, job40) == 0x40, "Receiver_1469e20::job40 offset");
static_assert(offsetof(Receiver_1469e20, callback58) == 0x58, "Receiver_1469e20::callback58 offset");
static_assert(offsetof(Receiver_1469e20, pending60) == 0x60, "Receiver_1469e20::pending60 offset");

void Continue_1464840(Receiver_1469e20* a_self);  // callee at 0x1464840

struct Result_1469e20
{
    std::uint64_t unk00[2];  // 00
    std::uint64_t bytes10;   // 10
    std::uint64_t code18;    // 18
    Text_1469e20  detail20;  // 20
};
static_assert(offsetof(Result_1469e20, bytes10) == 0x10, "Result_1469e20::bytes10 offset");
static_assert(offsetof(Result_1469e20, code18) == 0x18, "Result_1469e20::code18 offset");
static_assert(offsetof(Result_1469e20, detail20) == 0x20, "Result_1469e20::detail20 offset");

void Function1469e20(Receiver_1469e20* a_self, const Result_1469e20* a_result);  // compared: 0x1469e20
