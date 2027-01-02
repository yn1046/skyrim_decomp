// Source exposure: mixed (the pinned image listing; the included headers, which carry their own credits).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// HttpTarget13de1f0, TelemetryContext, connection, isSecure, certificates: GUESS(low) STANDIN; no type or member name is known
// ServiceRequestBase_13d41d0, method, headers, Function13de1f0, GetUnk3B8, Unk_0F, hasNoTimeout, timeout, hasTimeout, unk21F98: from ServiceRequestBase_13d41d0.h, labelled there
// Obj12fe130, Function12fe130: from Obj12fe130.h, labelled there
// HeaderList13772d0, Element1376860, text00, text80, Text, Length, begin, end: from the headers that ServiceRequestBase_13d41d0.h includes, labelled there
// GetObject12fc810, Function12fc620, Function12fd790, Function13e2fc0, GetTelemetryContext12fc5f0, CertificateOwner12fc620, g_text20d6248: GUESS(low)
// WinHttpOpenRequest, WinHttpCloseHandle, WinHttpSetOption, WinHttpSetTimeouts, WinHttpAddRequestHeaders, WinHttpSetStatusCallback: OBSERVED; Win32/WinHTTP imports, their parameters after the public documentation
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../leaves/RecordUpdates.h"
#include "../buffers/InlineTextShared.h"
#include "FixedString_1349f30.h"
#include "Obj12fe130.h"
#include "ServiceRequestBase_13d41d0.h"
#include "WarningLog12586a0.h"

extern "C" {
__declspec(dllimport) void* __stdcall WinHttpOpenRequest(void* a_connect, const wchar_t* a_verb, const wchar_t* a_path, const wchar_t* a_version,
    const wchar_t* a_referrer, const wchar_t** a_acceptTypes, std::uint32_t a_flags);                                            // IAT at 0x17c8aa8
__declspec(dllimport) std::int32_t __stdcall WinHttpCloseHandle(void* a_handle);                                                 // IAT at 0x17c8ad8
__declspec(dllimport) int __stdcall WinHttpSetOption(void* a_handle, std::uint32_t a_option, const void* a_buffer, std::uint32_t a_size);  // IAT at 0x17c8a90
__declspec(dllimport) int __stdcall WinHttpSetTimeouts(void* a_handle, int a_resolve, int a_connect, int a_send, int a_receive);  // IAT at 0x17c8aa0
__declspec(dllimport) int __stdcall WinHttpAddRequestHeaders(void* a_request, const wchar_t* a_headers, std::uint32_t a_length, std::uint32_t a_modifiers);  // IAT at 0x17c8ab0
__declspec(dllimport) std::intptr_t __stdcall WinHttpSetStatusCallback(void* a_handle, void* a_callback, std::uint32_t a_flags, std::uintptr_t a_reserved);  // IAT at 0x17c8a98
}

struct TelemetryContext;
struct CertificateOwner12fc620;

Obj12fe130* GetObject12fc810();                                                               // callee at 0x12fc810
TelemetryContext* GetTelemetryContext12fc5f0();                                               // callee at 0x12fc5f0
const void* Function12fc620(CertificateOwner12fc620* a_owner, std::uint64_t* a_error);        // callee at 0x12fc620
void Function12fd790(CertificateOwner12fc620* a_owner, const void* a_certificate);            // callee at 0x12fd790
std::uint64_t Function13e2fc0();                                                              // callee at 0x13e2fc0

// The part of the telemetry context that is used here.
struct TelemetryContext
{
    std::uint8_t             unk0000[0x1A70];
    CertificateOwner12fc620* certificates;  // 1A70
};

extern const wchar_t*       g_text20d6248;         // data at 0x20d6248, what stands between a header's name and its value

constexpr std::uint32_t kSecureFlag13de1f0 = 0x800000;
constexpr std::uint32_t kRefreshFlag13de1f0 = 0x100;
constexpr std::uint32_t kClientCertificateOption13de1f0 = 0x2F;
constexpr std::uint32_t kCertificateSize13de1f0 = 0x28;
constexpr std::uint32_t kSecurityFlagsOption13de1f0 = 0x1F;
constexpr std::uint32_t kIgnoredErrors13de1f0 = 0x3300;
constexpr std::uint32_t kAddHeaderModifier13de1f0 = 0x10000000;
constexpr std::uint32_t kStatusNotifications13de1f0 = 0x97E0C00;

// The header lines are written into a text of the library's string class. Its append, which has no body there, is the
// function at 0x13dde60, compiled as InlineWideText13dde60::Append in InlineWideText13dde60.cpp.
using HeaderBlock13de1f0 = bnet::impl::FixedString<0xbb8, 1, 1, bnet::impl::StdAllocator<wchar_t>>;

// Where the request goes.
struct HttpTarget13de1f0
{
    std::uint64_t unk00;       // 00
    void*         connection;  // 08
    bool          isSecure;    // 10
};
