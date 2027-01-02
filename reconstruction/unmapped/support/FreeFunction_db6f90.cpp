// Source exposure: mixed (the pinned image listing; community and symbol names through the included headers).
// Code origin: original reconstruction from the pinned image listing; the part that gets the seed repeats the merged unit unmapped/support/RandomSeed_db7d50.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-gs-noeh-reconstruction.json
// 0xdb6f90 ScriptMathRandom
// owner, seed: GUESS(low)
// Adapted bodies: MakeRandomSeed_db6f90, from GetRandomSeed_db7d50 of unmapped/support/RandomSeed_db7d50.cpp (MIT)
#include "FreeFunction_db6f90.h"

// Returns a number from zero to one that is made from a random seed.
void ScriptMathRandom(const GASFnCall& a_call)
{
    // The header of the seed has its own partial view of the movie root.
    StateOwner_db7d50* const owner = reinterpret_cast<StateOwner_db7d50*>(a_call.env->GetMovieRoot_d27d70());
    const std::uint32_t seed = MakeRandomSeed_db6f90(owner);
    a_call.result->SetNumber(seed / kHighestSeed);
}
