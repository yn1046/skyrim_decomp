// Near miss: 92.9% | register-schedule
// Source exposure: mixed (the public Fallout 4 decompilation f4_decomp; the public fnv_decomp and f3_decomp, only named by the origin check; community headers; CrashLogger PDB names and merged headers of this repository; the pinned image listing).
// Code origin: the function follows the cited sibling function, which does more in that game; the rest is original, from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x5c7790 TelekinesisEffect::CreateSpring
// Adapted bodies: CreateSpring, from the cited sibling file (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140c80000_9_f4_mbsuntypedpointerhandle-hkmaskalign-hkvolatile-hkmasktocmpfdat142d33890-nipoint3copy-nipoint3ops-nipoint3.cpp:1377
// kHavokMoved: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// kTelekinesisContext, kGrabTelekinesis, kHavokToGame, GetReal, ToNiPoint3, GetMousePosition, a_vector, a_spring, a_point, real, quad, created, object, spring, origin, direction, position, offset: GUESS(low)
#include "include/5c7790/TelekinesisEffect_5c7790.h"

#include "../../reconstruction/bscore/AutoMemContext.h"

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

// A place of the physics engine in units of the game.
inline void ToNiPoint3(const hkVector4& a_vector, NiPoint3& a_point)
{
    const __m128& quad = a_vector.quad;
    a_point.x = GetReal(quad) * kHavokToGame;
    // the second lane holds the y part
    a_point.y = GetReal(_mm_shuffle_ps(quad, quad, _MM_SHUFFLE(1, 1, 1, 1))) * kHavokToGame;
    // the third lane holds the z part
    a_point.z = GetReal(_mm_shuffle_ps(quad, quad, _MM_SHUFFLE(2, 2, 2, 2))) * kHavokToGame;
}

// Where the body that a spring holds is drawn to. The point stays as it is without a spring of the physics engine.
inline void GetMousePosition(const bhkMouseSpringAction* a_spring, NiPoint3& a_point)
{
    if (a_spring->referencedObject) {
        ToNiPoint3(a_spring->referencedObject->mousePosition, a_point);
    }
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
            NiPoint3 position(0.0f, 0.0f, 0.0f);
            GetMousePosition(spring, position);
            const NiPoint3 offset(position.x - origin.x, position.y - origin.y, position.z - origin.z);
            g_player3230778->grabDistance = direction.Dot(offset);
            created = true;
            unkA9 = created;
        }
    }
    return created;
}
