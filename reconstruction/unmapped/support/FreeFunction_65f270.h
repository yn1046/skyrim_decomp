// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original; written from the pinned image listing
// SPDX-License-Identifier: CC0-1.0
// DefWindowProcA, MulDiv, SetWindowPos: OBSERVED
// WindowPos65f270, Rect65f270, GlobalState65f270, TargetA65f270, TargetB65f270, TargetC65f270, g_state3230530, g_target3331f40, g_target3210e38, g_target3204b30, g_flag3230780, g_flag32307d0, g_value20b6380, g_value20b6384, Helper65c310, Helpercf9790, Helpercf9840, Helper1008b10, Helper1008ba0, Helper1008be0, Helper117a5e0, Function65f270, unk00, unk11, x, y, cx, cy, left, top, right, bottom, flag10, flag13, a_window, a_message, a_wParam, a_lParam, a_insertAfter, a_x, a_y, a_cx, a_cy, a_flags, a_number, a_numerator, a_denominator, a_state, a_active, a_target, a_flag, a_arg, a_width, a_height, result, wp, rect: GUESS(low) STANDIN
#pragma once

#include <cstdint>

extern "C" __declspec(dllimport) std::intptr_t __stdcall DefWindowProcA(
    void*          a_window,
    std::uint32_t  a_message,
    std::uintptr_t a_wParam,
    std::intptr_t  a_lParam);

extern "C" __declspec(dllimport) std::int32_t __stdcall MulDiv(
    std::int32_t a_number,
    std::int32_t a_numerator,
    std::int32_t a_denominator);

extern "C" __declspec(dllimport) std::int32_t __stdcall SetWindowPos(
    void*         a_window,
    void*         a_insertAfter,
    std::int32_t  a_x,
    std::int32_t  a_y,
    std::int32_t  a_cx,
    std::int32_t  a_cy,
    std::uint32_t a_flags);

// Window position and size payload passed with message 0x47.
struct WindowPos65f270
{
    std::uint8_t unk00[0x10];
    std::int32_t x;
    std::int32_t y;
    std::int32_t cx;
    std::int32_t cy;
};

// Suggested window rectangle payload passed with message 0x2E0.
struct Rect65f270
{
    std::int32_t left;
    std::int32_t top;
    std::int32_t right;
    std::int32_t bottom;
};

// Global state object updated during window lifecycle messages.
struct GlobalState65f270
{
    std::uint8_t unk00[0x10];
    std::uint8_t flag10;
    std::uint8_t unk11[0x2];
    std::uint8_t flag13;
};

// Opaque global target object updated on size, position, and activation changes.
struct TargetA65f270
{
    std::uint8_t unk00;
};

struct TargetB65f270;
struct TargetC65f270;

extern GlobalState65f270* g_state3230530;   // data: 0x3230530
extern TargetA65f270      g_target3331f40;  // data: 0x3331f40
extern TargetB65f270*     g_target3210e38;  // data: 0x3210e38
extern TargetC65f270*     g_target3204b30;  // data: 0x3204b30
extern std::uint64_t      g_flag3230780;    // data: 0x3230780
extern std::uint8_t       g_flag32307d0;    // data: 0x32307d0

void Helper65c310(GlobalState65f270* a_state, bool a_active);
void Helpercf9790(TargetC65f270* a_target, bool a_flag);
bool Helpercf9840(TargetC65f270* a_target);
void Helper1008b10(TargetA65f270* a_target, std::int32_t a_arg, std::int32_t a_x, std::int32_t a_y);
void Helper1008ba0(TargetA65f270* a_target, std::int32_t a_width, std::int32_t a_height);
void Helper1008be0(TargetA65f270* a_target, bool a_active);
void Helper117a5e0(TargetB65f270* a_target, bool a_flag);

// Dispatches incoming window messages for the main application window.
std::intptr_t Function65f270(void* a_window, std::uint32_t a_message, std::uintptr_t a_wParam, std::intptr_t a_lParam);  // compared: 0x65f270
