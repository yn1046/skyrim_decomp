// Source exposure: mixed (the pinned image listing and its run-time type information; through the included headers, CommonLibSSE-NG declarations, CrashLogger PDB names, 2013 symbol map names and declarations adapted from momusdigital/f4_decomp@ac7151ed).
// Code origin: original reconstruction from the pinned image listing; class declarations after CommonLibSSE-NG.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// hkbAnimationBindingWithTriggers, hkaAnimationBinding, hkbStringEventPayload: EXE_RTTI STANDIN; only what this function needs is declared
// hkaAnimationBinding::animation: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// AddTriggers, binding, triggers: GUESS(low)
// originalSkeletonName: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Trigger, localTime, event, data, a_localTime, a_id, a_payload, a_text, a_eventIds: GUESS(low)
// hkReferencedObject, hkArray, hkRefPtr, hkStringPtr, hkbEventProperty, hkaAnimation, hkaAnnotationTrack, GetText, hkStringMap: declared and labelled in the included headers
#pragma once

#include <cstddef>
#include <cstdint>

#include "hkStringMap_b2b9f0.h"
#include "hkaAnimation_c49ca0.h"
#include "hkbAssetLoader_b2c290.h"
#include "hkbBehaviorLinkingUtils_b2b5e0.h"

// Tells which bone of a skeleton each track of an animation drives; the members behind the animation are left out.
class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr            originalSkeletonName;  // 10
    hkRefPtr<hkaAnimation> animation;             // 18
};

// A text that travels with an event.
class hkbStringEventPayload : public hkReferencedObject
{
public:
    hkStringPtr data;  // 10
};
static_assert(sizeof(hkbStringEventPayload) == 0x18, "hkbStringEventPayload size");

// An animation and the events that its notes send.
class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    // An event that is sent when the animation reaches a time.
    struct Trigger
    {
        Trigger(float a_localTime, std::int32_t a_id, hkbStringEventPayload* a_payload) :
            localTime(a_localTime)
        {
            event.id = a_id;
            setPayload(a_payload);
        }
        // The event shares its payload, and its own type does not give it back.
        ~Trigger()
        {
            if (event.payload) {
                event.payload->removeReference();
            }
        }
        // Shares a payload with the event.
        void setPayload(hkRefPtr<hkbStringEventPayload> a_payload) { event.setPayload(a_payload._ptr); }

        float            localTime;  // 00
        hkbEventProperty event;      // 08
    };
    static_assert(sizeof(Trigger) == 0x18, "Trigger size");

    // Adds a trigger for each note that names a known event, either whole or as an event name with a payload behind it.
    void AddTriggers(const hkStringMap& a_eventIds);  // compared: 0xb2b9f0

    hkRefPtr<hkaAnimationBinding> binding;   // 10
    hkArray<Trigger>              triggers;  // 18
};
static_assert(sizeof(hkbAnimationBindingWithTriggers) == 0x28, "hkbAnimationBindingWithTriggers size");
