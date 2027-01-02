// Source exposure: mixed (merged units; community headers; CrashLogger PDB names; the pinned image listing).
// Code origin: adapted from the merged UI_detailsPage::AskDownload, checked against the pinned image.
// SPDX-License-Identifier: CC0-1.0
// 0x15c6000 UI_detailsPage::AskDownloadAgain
// Recipe: reconstruction/recipes/o2-fpfast.json
// Adapted bodies: UI_detailsPage::AskDownloadAgain, from UI_detailsPage::AskDownload (skyrim/interface/UI_detailsPage_15c6260.cpp, CC0-1.0)
#include "UI_detailsPage_15c6000.h"

namespace
{
    // The button that starts a download. It is off while the question is open, and CancelQuestion switches it on again.
    constexpr std::uint32_t kGetButton = 1;
}

// Asks the player whether the content shown on the page is to be downloaded again.
void UI_detailsPage::AskDownloadAgain()
{
    dialog = new UI_DialogYesNo();
    std::string text(Localize(g_surePromptDownloadAgain));
    // literal: OBSERVED; length folded. The space separates the question from the name.
    text += " ";
    text += content->name.c_str();
    text += Localize(g_questionMark);
    Button(kGetButton)->SetActive(false);
    // Left, top, right and bottom; the box lies in the middle of the menu's screen of 3840 by 2160.
    const UIRect middle(1320.0f, 630.0f, 2520.0f, 1530.0f);
    dialog->Show(middle, text.c_str(), std::bind(&UI_detailsPage::DownloadAgain, this),
        std::bind(&UI_detailsPage::CancelQuestion, this));
    g_creationsManager->dialogs.push_back(dialog);
}
