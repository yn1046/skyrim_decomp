// Source exposure: mixed (the public Fallout 4 decompilation f4_decomp; the public fnv_decomp and f3_decomp, only named by the origin check; community headers; CrashLogger PDB names and merged headers of this repository; the pinned image listing).
// Code origin: the function follows the cited sibling function, which does more in that game; the rest is original, from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x5c7790 TelekinesisEffect::CreateSpring
// Adapted bodies: CreateSpring, from the cited sibling file (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140c80000_9_f4_mbsuntypedpointerhandle-hkmaskalign-hkvolatile-hkmasktocmpfdat142d33890-nipoint3copy-nipoint3ops-nipoint3.cpp:1377
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsshader/imagespacemanager.cpp:2068 resembles Dot (found by the origin check; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bsshader/imagespacemanager.cpp:2398 resembles Dot (found by the origin check; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1408c0000_b_f2_mnipoint3.cpp:21 resembles Dot (found by the origin check; nothing was adapted from it; CC0-1.0)
// kHavokMoved: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// kTelekinesisContext, kGrabTelekinesis, kHavokToGame, GetReal, GetZ, Dot, a_vector, a_left, a_right, real, quad, created, object, player, spring, origin, direction, x, y, z, position, offset: GUESS(low)
#include "TelekinesisEffect_5c7790.h"

#include "bscore/AutoMemContext.h"

// What the memory is counted for while the spring is made; the name is a guess.
constexpr std::uint32_t kTelekinesisContext = 0x5F;
// The way of holding an object that this spell uses.
constexpr std::uint32_t kGrabTelekinesis = 2;
// What AddChange is told when the physics moved the reference.
constexpr std::uint32_t kHavokMoved = 1u << 2;
// The length of one unit of the physics engine in the game.
constexpr float kHavokToGame = 69.99125f;

// The first lane of a vector of the physics engine as a scalar.
inline float GetReal(const __m128& a_vector)
{
    float real;
    // the vector is a packed four-lane value
    _mm_store_ss(&real, _mm_shuffle_ps(a_vector, a_vector, _MM_SHUFFLE(0, 0, 0, 0)));
    return real;
}

// The third lane as a scalar. Reading all three coordinates through one helper does not match.
inline float GetZ(const __m128& a_vector)
{
    float z;
    // the third lane is moved to the first one, which is stored
    _mm_store_ss(&z, _mm_shuffle_ps(a_vector, a_vector, _MM_SHUFFLE(2, 2, 2, 2)));
    return z;
}

// The sum of the products of the coordinates. The member of the point class does not match here.
inline float Dot(const NiPoint3& a_left, const NiPoint3& a_right)
{
    return a_left.x * a_right.x + a_left.y * a_right.y + a_left.z * a_right.z;
}

// Lets the player take the object that the spell was cast on. The distance at which he then holds it is measured from
// his eyes along the direction in which he looks. Returns false when the caster or the object is gone or cannot be held.
bool TelekinesisEffect::CreateSpring()
{
    AutoMemContext context(kTelekinesisContext);
    bool created = false;
    ObjectPointer object(grabbedObject);
    if (GetCasterActor() && object) {
        g_player3230778->DestroyMouseSprings();
        bhkMouseSpringAction* spring = g_player3230778->CreateMouseSpring(object.get(), kGrabTelekinesis, 0.0f, true);
        if (spring) {
            object->AddChange(kHavokMoved);
            NiPoint3 origin(0.0f, 0.0f, 0.0f);
            NiPoint3 direction(0.0f, 0.0f, 0.0f);
            g_player3230778->GetEyeVector(origin, direction, true);
            float x = 0.0f;
            float y = 0.0f;
            float z = 0.0f;
            if (spring->referencedObject) {
                const __m128& quad = spring->referencedObject->mousePosition.quad;
                x = GetReal(quad) * kHavokToGame;
                // the second lane holds the y part
                y = GetReal(_mm_shuffle_ps(quad, quad, _MM_SHUFFLE(1, 1, 1, 1))) * kHavokToGame;
                z = GetZ(quad) * kHavokToGame;
            }
            const NiPoint3 position(x, y, z);
            // the operator of the point class does not match here
            const NiPoint3 offset(position.x - origin.x, position.y - origin.y, position.z - origin.z);
            g_player3230778->grabDistance = Dot(direction, offset);
            created = true;
            unkA9 = created;
        }
    }
    return created;
}
