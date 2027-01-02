// Source exposure: mixed (the pinned image listing; community and symbol names through the included headers).
// Code origin: original reconstruction from the pinned image listing; the part that gets the seed repeats the merged unit unmapped/support/RandomSeed_db7d50.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// ScriptMathRandom, MakeRandomSeed_db6f90, kHighestSeed, a_call, a_owner, state, seed, text: GUESS(low); the image registers the compared function under the script name random
// StateOwner_db7d50, TestState_db7d50, RandomSeed_db7d50, MakeSeede56e50, ParseNumber15a98f4, g_text1a34180: from unmapped/support/RandomSeed_db7d50.h, labelled there
// GASFnCall, GString: from thirdparty/scaleform/GASFnCall_d0c840.h, labelled there
// Adapted bodies: MakeRandomSeed_db6f90, from GetRandomSeed_db7d50 of unmapped/support/RandomSeed_db7d50.cpp (MIT)
#pragma once

#include "RandomSeed_db7d50.h"

// The highest seed; it becomes the number one.
constexpr double kHighestSeed = 4294967295.0;

// Returns a new start value for random numbers. A recorded run writes it down, and a repeated run gets the recorded one.
// The same steps as GetRandomSeed_db7d50, whose unit does not show its body to others.
inline std::uint32_t MakeRandomSeed_db6f90(StateOwner_db7d50* a_owner)
{
    TestState_db7d50* const state = a_owner->states.GetTestState().Get();
    std::uint32_t seed;
    if (state) {
        if (state->mode == TestState_db7d50::kRecording) {
            seed = MakeSeede56e50();
            RandomSeed_db7d50 text(seed);
            text.Writed71240();
            state->WriteParameter(g_text1a34180, text.format.text);
        } else {
            GString text;
            state->ReadParameter(g_text1a34180, &text);
            seed = ParseNumber15a98f4(text.GetText(), nullptr, 10);
        }
    } else {
        seed = MakeSeede56e50();
    }
    return seed;
}

// The script function Math.random.
void ScriptMathRandom(const GASFnCall& a_call);  // compared: 0xdb6f90
