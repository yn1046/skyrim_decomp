// Source exposure: mixed (the pinned image listing; the sources named in the header).
// Code origin: original reconstruction from the pinned image listing
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: none of its own; the iterator of the subtitle array runs from skyrim/ai/Actor_68e150.h and is credited there
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x984080 SubtitleManager::RemoveSubtitle
// CI hash: 0x984080 ?RemoveSubtitle@SubtitleManager@@QEAAXPEAVTESObjectREFR@@@Z
// memoryContext, handle, guard, line, reference, queue, strings, process: GUESS(low)
#include "SubtitleManager_984080.h"

// Takes out the lines of the speaker and of speakers that are gone. When the shown line was the speaker's, clears it and
// the subtitle of the actor, and hides the text of the dialogue menu if the player talks to that speaker.
void SubtitleManager::RemoveSubtitle(TESObjectREFR* a_speaker)
{
    const AutoMemContext  memoryContext(kMessageMemoryContext);
    const ObjectRefHandle handle = GetHandle(a_speaker);
    {
        const BSSpinLockGuard guard(lock);

        SubtitleArray::Iterator line = subtitles.begin();
        while (line != subtitles.end()) {
            const BSPointerHandleSmartPointer<HandleManager17ebe0<TESObjectREFR>> reference(line->speaker);
            if (reference && line->speaker != handle) {
                ++line;
            } else {
                line = subtitles.Erase(line);
            }
        }
    }

    if (currentSpeaker == handle) {
        if (MenuTopicManager::GetSingleton()->IsMenuOpen() && MenuTopicManager::GetSingleton()->speaker == currentSpeaker) {
            SendUIMessage::HideDialogueText();
        }

        UIMessageQueue* const queue = g_uiMessageQueue21a05c0;
        if (queue) {
            const InterfaceStrings* const strings = InterfaceStrings::liveInstance;
            queue->AddMessage(strings->hudMenu, UI_MESSAGE_TYPE::kUpdate, CreateHUDSubtitleMessage(kClearText, nullptr));
        }

        if (a_speaker->IsActor()) {
            AIProcess* const process = static_cast<Actor*>(a_speaker)->currentProcess;
            if (process) {
                process->Function6f4050(false);
            }
        }
        currentSpeaker = ObjectRefHandle();
    }
}
