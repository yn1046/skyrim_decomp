// Source exposure: mixed (the pinned image listing and its run-time type information; through the included headers: community headers, CrashLogger PDB names and the public Fallout 4 sibling decompilation).
// Code origin: original, from the pinned image listing; the shared types come from the included merged headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// 0x12915e0 SessionText_12531b0::GetText
// CI hash: 0x12915e0 ?GetText@SessionText_12531b0@@QEAAXAEAUFixedText_12531b0@@@Z
// Adapted bodies: none
#include "SessionText_12531b0_12915e0.h"

// Writes the saved identifier as text. Without one, it makes a new identifier and saves it in the preferences. When the system utility
// says no, the saved identifier is forgotten and the text is emptied.
void SessionText_12531b0::GetText(FixedText_12531b0& a_text)
{
    if (!BSWin32SystemUtility::GetProcessUtility()->Function15993d0()) {
        g_guidWord20d5060.data.u = 0;
        g_guidWord20d5078.data.u = 0;
        g_guidWord20d5090.data.u = 0;
        g_guidWord20d50a8.data.u = 0;
        a_text.Set(g_emptyText1b58020, 0);
        return;
    }

    if (g_guidWord20d5060.data.u == 0) {
        Guid13db6e0 guid;
        CoCreateGuid(&guid);
        const std::uint32_t first = guid.Data1;
        const std::uint32_t second = (guid.Data2 << 16) | guid.Data3;
        const std::uint32_t third = JoinBytes(&guid.Data4[0]);
        const std::uint32_t fourth = JoinBytes(&guid.Data4[4]);
        a_text.Format(g_identifierFormat1acd550, first, second >> 16, static_cast<std::uint16_t>(second),
                      third >> 16, static_cast<std::uint16_t>(third), fourth);
        Obj5ec450::Function5ec450(g_savedFormat1ad3450, a_text.c_str(), first, second, third, fourth, g_savedName1ad3440);
        g_guidWord20d5060.data.u = first;
        g_guidWord20d5078.data.u = second;
        g_guidWord20d5090.data.u = third;
        g_guidWord20d50a8.data.u = fourth;
        INIPrefSettingCollection* preferences = GetPreferences_665c30();
        SavePreferences_665c30(*preferences, preferences->GetSubKey());
    } else {
        a_text.Format(g_identifierFormat1acd550, g_guidWord20d5060.data.u, g_guidWord20d5078.data.u >> 16,
                      static_cast<std::uint16_t>(g_guidWord20d5078.data.u), g_guidWord20d5090.data.u >> 16,
                      static_cast<std::uint16_t>(g_guidWord20d5090.data.u), g_guidWord20d50a8.data.u);
        Obj5ec450::Function5ec450(g_loadedFormat1ad34a0, a_text.c_str(), g_guidWord20d5060.data.u, g_guidWord20d5078.data.u,
                                  g_guidWord20d5090.data.u, g_guidWord20d50a8.data.u);
    }
}
