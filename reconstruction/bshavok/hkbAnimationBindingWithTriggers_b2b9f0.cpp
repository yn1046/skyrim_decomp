// Source exposure: mixed (the pinned image listing and its run-time type information; through the included headers, CommonLibSSE-NG declarations, CrashLogger PDB names, 2013 symbol map names and declarations adapted from momusdigital/f4_decomp@ac7151ed).
// Code origin: original reconstruction from the pinned image listing; class declarations after CommonLibSSE-NG.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.00.23918-o2-noeh-reconstruction.json
// 0xb2b9f0 hkbAnimationBindingWithTriggers::AddTriggers
// CI hash: 0xb2b9f0 ?AddTriggers@hkbAnimationBindingWithTriggers@@QEAAXAEBVhkStringMap@@@Z
// Adapted bodies: none
#include "hkbAnimationBindingWithTriggers_b2b9f0.h"

// Adds a trigger for each note that names a known event, either whole or as an event name with a payload behind it.
void hkbAnimationBindingWithTriggers::AddTriggers(const hkStringMap& a_eventIds)
{
    const hkaAnimation* animation = binding._ptr->animation._ptr;
    const int           numTracks = animation->annotationTracks._size;
    for (int i = 0; i < numTracks; ++i) {
        const hkaAnnotationTrack& track = animation->annotationTracks[i];
        const int                 numNotes = track.annotations._size;
        for (int j = 0; j < numNotes; ++j) {
            const hkaAnnotationTrack::Annotation& note = track.annotations[j];
            const int id = static_cast<int>(a_eventIds.GetWithDefault(GetText(note.text), ~0ull));
            if (id != -1) {
                triggers.pushBackCopy(Trigger(note.time, id, nullptr));
            } else {
                hkStringBuf_b2b5e0 eventName;
                hkStringBuf_b2b5e0 payloadText;
                if (hkbBehaviorLinkingUtils_b2b5e0::SplitAnnotationToEventAndPayload(GetText(note.text), eventName, payloadText)) {
                    const int splitId = static_cast<int>(a_eventIds.GetWithDefault(eventName.Text(), ~0ull));
                    if (splitId != -1) {
                        hkbStringEventPayload* payload = new hkbStringEventPayload;
                        payload->data = payloadText.Text();
                        const Trigger trigger(note.time, splitId, payload);
                        triggers.pushBackCopy(trigger);
                    }
                }
            }
        }
    }
}
