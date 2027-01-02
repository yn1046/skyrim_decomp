// Source exposure: mixed (merged units; community headers; the pinned image listing).
// Code origin: adapted from the merged UI_detailsPage::AskDownload (skyrim/interface/UI_detailsPage_15c6260.cpp), checked against the pinned image.
// SPDX-License-Identifier: CC0-1.0
// 0x15c5da0 UI_detailsPage::AskDelete
// Recipe: reconstruction/recipes/o2-fpfast.json
// Adapted bodies: UI_detailsPage::AskDownload (only its branch that asks the question)
#include "UI_detailsPage_15c5da0.h"

namespace
{
    // The button that acts on the content. It is off while a question is open; CancelQuestion switches it on again.
    constexpr std::uint32_t kActionButton = 1;
}

// Asks whether the content is to be deleted, with the content's name in the question.
void UI_detailsPage::AskDelete()
{
    dialog = new UI_DialogYesNo();
    std::string text(Localize(g_surePromptDelete));
    // literal: OBSERVED; length folded
    text += " ";
    text += content->name.c_str();
    text += Localize(g_questionMark);
    Button(kActionButton)->SetActive(false);
    // Left, top, right and bottom: the middle of a screen of 3840 by 2160.
    const UIRect area(1320.0f, 630.0f, 2520.0f, 1530.0f);
    dialog->Show(area, text.c_str(), std::bind(&UI_detailsPage::Delete, this),
        std::bind(&UI_detailsPage::CancelQuestion, this));
    g_creationsManager->dialogs.push_back(dialog);
}
