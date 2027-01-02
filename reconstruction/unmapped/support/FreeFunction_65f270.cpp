// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original; written from the pinned image listing
// SPDX-License-Identifier: CC0-1.0
// 0x65f270 Function65f270
// Adapted bodies: none
#include "FreeFunction_65f270.h"

static std::int32_t g_value20b6380 = 0;  // data: 0x20b6380
static std::int32_t g_value20b6384 = 96; // data: 0x20b6384

// Dispatches incoming window messages for the main application window.
std::intptr_t Function65f270(void* a_window, std::uint32_t a_message, std::uintptr_t a_wParam, std::intptr_t a_lParam)
{
    switch (a_message) {
    case 0x0002:
        if (g_state3230530 != nullptr) {
            g_state3230530->flag10 = 1;
        }
        break;

    case 0x0005:
        Helper1008ba0(
            &g_target3331f40,
            static_cast<std::uint16_t>(a_lParam),
            static_cast<std::uint16_t>(static_cast<std::uint64_t>(a_lParam) >> 16));
        return 0;

    case 0x0006:
        switch (static_cast<std::uint16_t>(a_wParam)) {
        case 0:
            if (g_state3230530 != nullptr && g_state3230530->flag13 != 0 && g_flag3230780 == 0) {
                Helper65c310(g_state3230530, false);
            }
            if (g_target3210e38 != nullptr) {
                Helper117a5e0(g_target3210e38, true);
            }
            Helper1008be0(&g_target3331f40, false);
            break;

        case 1:
        case 2:
            if (static_cast<std::uint16_t>(a_wParam >> 16) == 0 && g_state3230530 != nullptr) {
                Helper65c310(g_state3230530, true);
            }
            Helper1008be0(&g_target3331f40, true);
            if (g_target3204b30 != nullptr) {
                Helpercf9790(g_target3204b30, false);
            }
            if (g_target3210e38 != nullptr) {
                Helper117a5e0(g_target3210e38, false);
            }
            break;

        default:
            break;
        }
        return 0;

    case 0x0047: {
        const auto* wp = reinterpret_cast<const WindowPos65f270*>(a_lParam);
        Helper1008b10(&g_target3331f40, 0, wp->x, wp->y);
        Helper1008ba0(&g_target3331f40, wp->cx, wp->cy);
        return 0;
    }

    case 0x0084: {
        std::intptr_t result = DefWindowProcA(a_window, a_message, a_wParam, a_lParam);
        if (g_target3210e38 != nullptr) {
            Helper117a5e0(g_target3210e38, result != 1);
        }
        return result;
    }

    case 0x0086:
        if (a_wParam == 0) {
            g_flag32307d0 = 1;
        }
        break;

    case 0x0105:
    case 0x0200:
        return 0;

    case 0x0112:
        if (g_target3204b30 != nullptr && Helpercf9840(g_target3204b30)) {
            switch (static_cast<std::uint16_t>(a_wParam)) {
            case 0xF140:
            case 0xF170:
                return 0;
            default:
                break;
            }
        }
        break;

    case 0x0281:
        return DefWindowProcA(a_window, a_message, a_wParam, 0);

    case 0x02E0: {
        const auto* rect = reinterpret_cast<const Rect65f270*>(a_lParam);
        g_value20b6380 = MulDiv(5, g_value20b6384, 96);
        g_value20b6384 = static_cast<std::uint16_t>(a_wParam >> 16);
        SetWindowPos(
            a_window,
            nullptr,
            rect->left,
            rect->top,
            rect->right - rect->left,
            rect->bottom - rect->top,
            0x14);
        Helper1008b10(&g_target3331f40, 0, rect->left, rect->top);
        Helper1008ba0(&g_target3331f40, rect->right - rect->left, rect->bottom - rect->top);
        return 0;
    }

    default:
        break;
    }

    return DefWindowProcA(a_window, a_message, a_wParam, a_lParam);
}
