// Source exposure: mixed (the pinned image listing; community declarations; CrashLogger PDB names; merged units; a Fallout 4 sibling body, read after the draft; the sources of the included headers).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: none in this unit; the included headers name theirs
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1412b0000_3_f4.cpp:62 is the same function of a later game, SubtitleManager::HideSubtitle (read after the draft; nothing was adapted from it; CC0-1.0)
// UIMessageQueue, UIMessageQueue::AddMessage, UI_MESSAGE_TYPE, kUpdate: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial views, because the merged skyrim/interface/UIMessageQueue.h has its own BSString and cannot stand beside skyrim/ai/Actor_68e150.h
// SendUIMessage: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial view of the class of the merged skyrim/interface/SendUIMessage_98df90.h, which has its own SubtitleManager
// HideDialogueText, g_uiMessageQueue21a05c0, kMessageMemoryContext, a_menuName, a_type, a_data: GUESS(low)
// SubtitleManager, RemoveSubtitle, SubtitleArray, TESObjectREFR, Actor, AIProcess, MenuTopicManager, ObjectRefHandle, ObjectRefHandlePtr, GetHandle: from skyrim/ai/Actor_68e150.h and the headers it includes, labelled there
// InterfaceStrings: from skyrim/interface/InterfaceStrings_660a60.h, labelled there; AutoMemContext: from bscore/AutoMemContext.h, labelled there
#pragma once

#include <cstdint>

#include "bscore/AutoMemContext.h"
#include "skyrim/ai/Actor_68e150.h"
#include "skyrim/interface/InterfaceStrings_660a60.h"

// What a message asks its menu to do.
enum class UI_MESSAGE_TYPE : std::int32_t
{
    kUpdate = 0
};

// The queue of messages to menus.
class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& a_menuName, UI_MESSAGE_TYPE a_type, IUIMessageData* a_data);  // callee at 0x1b47f0
};

// Sends messages to the other menus.
class SendUIMessage
{
public:
    static void HideDialogueText();  // callee at 0x98e3a0
};

extern UIMessageQueue* g_uiMessageQueue21a05c0;  // data at 0x21a05c0

// The allocation context interface messages are made under.
constexpr std::uint32_t kMessageMemoryContext = 0x46;
