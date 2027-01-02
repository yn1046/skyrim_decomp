// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries and type names through the included headers).
// Code origin: original reconstruction from the pinned image listing; header-parser layout follows unmapped/support/Owner13435c0_13435c0.h and unmapped/support/FreeFunction_13dfd20.h.
// SPDX-License-Identifier: CC0-1.0
// Connection_1375500, HeaderSub_1375500, NameProvider_1375500, HeaderParser_1375500, TextBuffer_1375500: GUESS(low) STANDIN
// WinHttpReceiveResponse, GetLastError, QueryHeaders_13de660, CloseConnection_1375120, GetAllocatorTag_137b480, ParseUint64_13da870, LogConsole_1374e30, LogSink_1374e70, Function1375500: GUESS(low)
// g_invalidLength_1afbde8, g_contentLengthKey_1afae10, g_logChannel_20d5020, g_logFmt_1afae20: GUESS(low)
// Slot00, Slot01, Slot02, Slot03, Slot04, Slot05, Slot06, Slot07, Slot08, Slot09, Slot0A, Slot0B, Slot0C, Slot0D, GetOwner, GetName, FindHeader_13e0d00: GUESS(low)
// storage, length, inlineText, unk000, text, buffer, unk660, tree, unk1E18, argPtrA, argPtrB, unk1E38, unk00, headerSub, unk128, nameProvider, unk170, expectedLength, unk198, handle, unk220, lastError, responseHeaders, unk648, receivedFlag: GUESS(low)
// InnerBuffer_126dff0, TreeArray1343410, TextSpan1343410, EmptyText139e8f0, LogFilter_128c360, LogConsoleEn_128c380, LogVerbosity_128c340, LogSinkEn_128c1a0: from the included headers, labelled there
#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>

#include "Buffer126dff0.h"
#include "EmptyText139e8f0.h"
#include "TreeArray1343410_1343410.h"
#include "../wrappers/NullCheckedLogForwarders.h"

extern "C" {
__declspec(dllimport) int __stdcall WinHttpReceiveResponse(void* a_request, void* a_reserved);
__declspec(dllimport) unsigned long __stdcall GetLastError();
}

extern const std::uint64_t g_invalidLength_1afbde8;
extern const char    g_contentLengthKey_1afae10[];
extern std::uint32_t g_logChannel_20d5020;
extern const char    g_logFmt_1afae20[];

std::uint32_t QueryHeaders_13de660(void* a_handle, EmptyText139e8f0<0x400>* a_headers);  // callee: 0x13de660
std::uint64_t GetAllocatorTag_137b480();                                                 // callee: 0x137b480
std::uint64_t ParseUint64_13da870(const char* a_text);                                   // callee: 0x13da870
void          LogConsole_1374e30(std::uint32_t a_level, const char* a_fmt, ...);  // callee: 0x1374e30
void          LogSink_1374e70(std::uint32_t a_level, const char* a_fmt, ...);     // callee: 0x1374e70

class HeaderSub_1375500
{
public:
    virtual void  Slot00();
    virtual void  Slot01();
    virtual void* GetOwner();  // 0x10
};

class NameProvider_1375500
{
public:
    virtual void        Slot00();
    virtual void        Slot01();
    virtual void        Slot02();
    virtual void        Slot03();
    virtual void        Slot04();
    virtual void        Slot05();
    virtual void        Slot06();
    virtual void        Slot07();
    virtual void        Slot08();
    virtual void        Slot09();
    virtual void        Slot0A();
    virtual void        Slot0B();
    virtual void        Slot0C();
    virtual void        Slot0D();
    virtual const char* GetName();  // 0x70
};

struct TextBuffer_1375500
{
    InnerBuffer_126dff0 storage;            // 000
    std::size_t         length;             // 018
    char                inlineText[0x400];  // 020
};
static_assert(sizeof(TextBuffer_1375500) == 0x420, "TextBuffer_1375500 size");

// Parsed HTTP header tree; shares layout with Owner13435c0 (dtor 0x13435c0) and Obj_13dfd20 (ctor 0x13dfd20).
class HeaderParser_1375500
{
public:
    HeaderParser_1375500(void* a_owner,
        const char*            a_text,
        void*                  a_argPtrA,
        void*                  a_argPtrB,
        std::uint64_t*         a_tag);  // callee: 0x13dfd20
    ~HeaderParser_1375500();            // callee: 0x13435c0

    const TextSpan1343410* FindHeader_13e0d00(const char* a_name);  // callee: 0x13e0d00

    std::uint64_t       unk000[0x228 / 8];   // 0000
    TextBuffer_1375500  text;                // 0228
    InnerBuffer_126dff0 buffer;              // 0648
    std::uint64_t       unk660[0x17A0 / 8];  // 0660
    TreeArray1343410    tree;                // 1E00
    std::uint64_t       unk1E18[2];          // 1E18
    void*               argPtrA;             // 1E28
    void*               argPtrB;             // 1E30
    std::uint64_t       unk1E38;             // 1E38
};
static_assert(sizeof(HeaderParser_1375500) == 0x1E40, "HeaderParser_1375500 size");

struct Connection_1375500
{
    void CloseConnection_1375120();  // callee: 0x1375120

    std::uint8_t             unk00[0x120];        // 0000
    HeaderSub_1375500        headerSub;           // 0120
    std::uint8_t             unk128[0x40];        // 0128
    NameProvider_1375500*    nameProvider;        // 0168
    std::uint8_t             unk170[0x20];        // 0170
    std::uint64_t            expectedLength;      // 0190
    std::uint8_t             unk198[0x80];        // 0198
    void*                    handle;              // 0218
    std::uint32_t            unk220;              // 0220
    std::uint32_t            lastError;           // 0224
    EmptyText139e8f0<0x400>  responseHeaders;     // 0228
    std::uint8_t             unk648[0xBA3];       // 0648
    std::atomic<bool>        receivedFlag;        // 11EB
};
static_assert(offsetof(Connection_1375500, headerSub) == 0x120, "headerSub offset");
static_assert(offsetof(Connection_1375500, nameProvider) == 0x168, "nameProvider offset");
static_assert(offsetof(Connection_1375500, expectedLength) == 0x190, "expectedLength offset");
static_assert(offsetof(Connection_1375500, handle) == 0x218, "handle offset");
static_assert(offsetof(Connection_1375500, lastError) == 0x224, "lastError offset");
static_assert(offsetof(Connection_1375500, responseHeaders) == 0x228, "responseHeaders offset");
static_assert(offsetof(Connection_1375500, receivedFlag) == 0x11EB, "receivedFlag offset");

void Function1375500(Connection_1375500* a_self);  // compared: 0x1375500
