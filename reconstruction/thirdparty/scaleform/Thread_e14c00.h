// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; CrashLogger PDB names; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image
// SPDX-License-Identifier: CC0-1.0
// Thread, Thread::Start: from Thread_e14480.h, labelled there
// CloseHandle, _beginthreadex: functions of Windows and of the C runtime; a_security, a_stackSize, a_start, a_argument, a_flags, a_threadId: GUESS(low)
#pragma once

#include <cstdint>

#include "Thread_e14480.h"

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* a_handle);
extern "C" std::uintptr_t __cdecl _beginthreadex(void* a_security, unsigned a_stackSize, unsigned(__stdcall* a_start)(void*), void* a_argument, unsigned a_flags, unsigned* a_threadId);
