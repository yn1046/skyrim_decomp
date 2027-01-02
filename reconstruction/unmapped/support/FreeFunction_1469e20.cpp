// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-gs.json
// Source exposure: mixed (the pinned image listing; UniquePtr.h, StdAllocator.h).
// Code origin: original reconstruction from the pinned image listing over the included headers.
// SPDX-License-Identifier: CC0-1.0
// 0x1469e20 Function1469e20
// Adapted bodies: none.
#include "FreeFunction_1469e20.h"

// Handles a download or stream chunk result: terminates on abort, propagates errors, or advances progress.
void Function1469e20(Receiver_1469e20* a_self, const Result_1469e20* a_result)
{
    constexpr std::uint64_t kAbortCode = 0x2000000000013ULL;

    if (a_result->code18 == kAbortCode) {
        if (!LogFilter_1469e20(g_logChannel_20d5020, 1)) {
            if (LogConsoleEn_1469e20() && LogVerbosity_1469e20(g_logChannel_20d5020) <= 1) {
                const std::uint64_t id = a_self->job40->id180;
                LogConsole_12f8170(1, g_fmtAbort_1b1d360, id);
            }
            if (LogSinkEn_1469e20(1, g_logChannel_20d5020)) {
                const std::uint64_t id = a_self->job40->id180;
                LogSink_12f81e0(1, g_fmtAbort_1b1d360, id);
            }
        }
        StopJob_146ced0(a_self->job40);
        a_self->pending60->code108 = kAbortCode;
        {
            Text_1469e20 detail(a_result->detail20.c_str());
            a_self->pending60->text110 = std::move(detail);
        }
        a_self->callback58.Invoke(std::move(a_self->pending60));
    } else if (a_result->code18 != 0) {
        if (!LogFilter_1469e20(g_logChannel_20d5020, 1)) {
            if (LogConsoleEn_1469e20() && LogVerbosity_1469e20(g_logChannel_20d5020) <= 1) {
                const std::uint64_t id = a_self->job40->id180;
                LogConsole_12f8170(1, g_fmtError_1b1d3a8, ErrorCodeToString_1326980(a_result->code18), id);
            }
            if (LogSinkEn_1469e20(1, g_logChannel_20d5020)) {
                const std::uint64_t id = a_self->job40->id180;
                LogSink_12f81e0(1, g_fmtError_1b1d3a8, ErrorCodeToString_1326980(a_result->code18), id);
            }
        }
        a_self->pending60->code108 = a_result->code18;
        {
            Text_1469e20 detail(a_result->detail20.c_str());
            a_self->pending60->text110 = std::move(detail);
        }
        a_self->callback58.Invoke(std::move(a_self->pending60));
    } else {
        if (!(a_result->bytes10 > 0)) {
            Job_1469e20* const job = a_self->job40;
            if (!job->terminating2222.load() && job->peer2280) {
                job->peer2280->Slot04();
            }
        }
        a_self->job40->bytes11F8 += a_result->bytes10;
        a_self->job40->progress1D8.Update(a_self->job40->bytes11F8);
        Continue_1464840(a_self);
    }
}
