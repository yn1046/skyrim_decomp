// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries and type names through the included headers).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1375500 Function1375500
// Adapted bodies: none.
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-gs.json
#include "FreeFunction_1375500.h"

#include <string.h>

// Queries response headers, verifies expected Content-Length when set, receives the WinHTTP response, and marks completion.
void Function1375500(Connection_1375500* a_self)
{
    const std::uint32_t queryErr = QueryHeaders_13de660(a_self->handle, &a_self->responseHeaders);
    if (queryErr != 0) {
        if (a_self->lastError == 0) {
            a_self->lastError = queryErr;
            a_self->CloseConnection_1375120();
        }
        return;
    }

    const std::uint64_t expectedLen = a_self->expectedLength;
    if (expectedLen != g_invalidLength_1afbde8) {
        std::uint64_t tag = GetAllocatorTag_137b480();
        const char*   headerText = a_self->responseHeaders.block.empty()
                                     ? a_self->responseHeaders.room
                                     : a_self->responseHeaders.block.data();
        HeaderParser_1375500 parser(a_self->headerSub.GetOwner(), headerText, nullptr, nullptr, &tag);

        const TextSpan1343410* field = parser.FindHeader_13e0d00(g_contentLengthKey_1afae10);
        if (field != nullptr) {
            char        buf[0x20];
            std::size_t copyLen = field->length;
            if (copyLen > 0x1F) {
                copyLen = 0x1F;
            }
            memcpy_s(buf, sizeof(buf), field->text, copyLen);
            buf[copyLen] = 0;

            const std::uint64_t actualLen = ParseUint64_13da870(buf);
            if (actualLen != a_self->expectedLength) {
                if (!LogFilter_128c360(g_logChannel_20d5020, 3)) {
                    if (LogConsoleEn_128c380() && LogVerbosity_128c340(g_logChannel_20d5020) <= 3) {
                        NameProvider_1375500* provider = a_self->nameProvider;
                        const std::uint64_t   expected = a_self->expectedLength;
                        LogConsole_1374e30(3, g_logFmt_1afae20, provider->GetName(), expected, actualLen);
                    }
                    if (LogSinkEn_128c1a0(3, g_logChannel_20d5020)) {
                        NameProvider_1375500* provider = a_self->nameProvider;
                        const std::uint64_t   expected = a_self->expectedLength;
                        LogSink_1374e70(3, g_logFmt_1afae20, provider->GetName(), expected, actualLen);
                    }
                }
                if (a_self->lastError == 0) {
                    a_self->lastError = 13;
                    a_self->CloseConnection_1375120();
                }
                return;
            }
        }
    }

    if (!WinHttpReceiveResponse(a_self->handle, nullptr)) {
        const unsigned long winErr = GetLastError();
        if (a_self->lastError == 0 && winErr != 0) {
            a_self->lastError = winErr;
            a_self->CloseConnection_1375120();
        }
    }

    a_self->receivedFlag.exchange(true);
}
