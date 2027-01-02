// Source exposure: mixed (the pinned image listing; the included headers, which carry their own credits).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-gs.json
// 0x13de1f0 ServiceRequestBase_13d41d0::Function13de1f0
// CI hash: 0x13de1f0 ?Function13de1f0@ServiceRequestBase_13d41d0@@QEAA_KAEBUHttpTarget13de1f0@@PEAX_NPEAPEAX@Z
// Adapted bodies: WRITE_WARNING_LOG, as in unmapped/support/WarningLog12586a0.h, from the merged unmapped/buffers/InlineText1270740.cpp (this project, CC0-1.0).
#include "ServiceRequestBase_13d41d0_13de1f0.h"

// Closes the request when there is one, and clears the caller's handle.
static inline void Close13de1f0(void** a_request)
{
    if (*a_request) {
        WinHttpCloseHandle(*a_request);
    }
    *a_request = nullptr;
}

// Opens the request, sets it up and adds its headers. Returns 0 or the error.
std::uint64_t ServiceRequestBase_13d41d0::Function13de1f0(const HttpTarget13de1f0& a_target, void* a_callback, bool a_isRefresh, void** a_request)
{
    const std::uint32_t refresh = a_isRefresh ? kRefreshFlag13de1f0 : 0;
    const std::uint32_t secure = a_target.isSecure ? kSecureFlag13de1f0 : 0;
    const wchar_t* const verbName = MethodName();
    void* const connection = a_target.connection;
    *a_request = WinHttpOpenRequest(connection, verbName, GetUnk3B8(), nullptr, nullptr, nullptr, secure | refresh);
    if (!*a_request) {
        const std::uint64_t error = Function13e2fc0();
        Close13de1f0(a_request);
        return error;
    }
    if (a_target.isSecure && !unk21F98 && GetObject12fc810()->Function12fe130()) {
        std::uint64_t error = 0;
        const void* const certificate = Function12fc620(GetTelemetryContext12fc5f0()->certificates, &error);
        if (!certificate) {
            Close13de1f0(a_request);
            return error;
        }
        if (!WinHttpSetOption(*a_request, kClientCertificateOption13de1f0, certificate, kCertificateSize13de1f0)) {
            error = Function13e2fc0();
            Close13de1f0(a_request);
            return error;
        }
        Function12fd790(GetTelemetryContext12fc5f0()->certificates, certificate);
    }
    if (hasNoTimeout) {
        if (!WinHttpSetTimeouts(*a_request, -1, -1, -1, -1)) {
            const std::uint64_t error = Function13e2fc0();
            Close13de1f0(a_request);
            return error;
        }
    } else if (hasTimeout) {
        const std::uint64_t value = timeout;
        const int milliseconds = static_cast<int>(value);
        if (!WinHttpSetTimeouts(*a_request, -1, milliseconds, milliseconds, milliseconds)) {
            const std::uint64_t error = Function13e2fc0();
            Close13de1f0(a_request);
            return error;
        }
    }
    if (Unk_0F()) {
        std::uint32_t options = kIgnoredErrors13de1f0;
        WinHttpSetOption(*a_request, kSecurityFlagsOption13de1f0, &options, sizeof(options));
    }

    // The headers are added one by one; each is written here as its name, the text between and its value.
    HeaderBlock13de1f0 block;
    for (const Element1376860& header : headers) {
        block.clear();
        block.append(header.text00.Text(), header.text00.Length());
        const wchar_t* const separator = g_text20d6248;
        if (!separator) {
            WRITE_WARNING_LOG(Text_1acd380, Text_1acd328);
        } else {
            block.append(separator, RecordUpdates::CountWideCharacters_128ebf0(separator));
        }
        block.append(header.text80.Text(), header.text80.Length());
        // NOTE: original takes only a negative result as failure, although the function returns a BOOL, so its 0 is not caught.
        if (WinHttpAddRequestHeaders(*a_request, block.data(), static_cast<std::uint32_t>(block.size()), kAddHeaderModifier13de1f0) < 0) {
            const std::uint64_t error = Function13e2fc0();
            Close13de1f0(a_request);
            return error;
        }
    }
    if (WinHttpSetStatusCallback(*a_request, a_callback, kStatusNotifications13de1f0, 0) == -1) {
        const std::uint64_t error = Function13e2fc0();
        Close13de1f0(a_request);
        return error;
    }
    return 0;
}
