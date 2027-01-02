// Source exposure: mixed (the pinned image listing; merged units; CrashLogger PDB names; the Fallout 4 sibling decompilation, read for comparison).
// Code origin: original reconstruction, checked against the pinned image; nothing is taken from the Fallout 4 code, whose function has other members.
// SPDX-License-Identifier: CC0-1.0
// 0x15f2370 UI_Button3::ctor
// CI hash: 0x15f2370 ??0UI_Button3@@QEAA@PEAVUI_element@@IUUIRect@@@Z
// Adapted bodies: none
#include "UI_Button3_15f2370.h"

// Creates a button that is ready to be pressed, without a label, an icon or actions.
// NOTE: original ignores a_id and always gives the element the id 0.
UI_Button3::UI_Button3(UI_element* a_parent, std::uint32_t /*a_id*/, UIRect a_bounds) :
    UI_element(a_parent, 0, a_bounds)
{
    enabled = true;
    selected = false;
    icon = nullptr;
    active = true;
    kind = kButtonKind;
    label = nullptr;
    labelTop = 0.0f;
    labelLeft = 0.0f;
    textColor = kOpaqueWhite;
    dimColor = kFaintWhite;
    focusColor = kOpaqueWhite;
    greyColor = kOpaqueGrey;
    sound = kAcceptSoundSetting;
    ShowReady();
}
