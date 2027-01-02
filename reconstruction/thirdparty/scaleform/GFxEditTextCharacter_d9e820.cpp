// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-noeh.json
// 0xd9e820 GFxEditTextCharacter::View_OnLineFormat
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142290000_b_f4.cpp:291
// Adapted bodies: View_OnLineFormat
#include "GFxEditTextCharacter_d9e820.h"
#include "GFxMovieRoot_d40630.h"
#include "GFxTranslator_df60b0.h"
#include "GPtr_df3430.h"

// Lets the translator of the movie choose where a line of this text field breaks; returns whether it did.
bool GFxEditTextCharacter::View_OnLineFormat(Scaleform::Render::Text::DocView&, DocViewLineFormat& a_line)
{
    // The state comes with a reference already counted for the caller, which the smart pointer takes over.
    GPtr<GFxTranslator> translator(static_cast<GFxTranslator*>(GetMovieRoot()->GetStateAddRef(GFxState::StateType::kTranslator)));
    if (translator) {
        // The document view measures in twips, the translator in pixels.
        GFxTranslator::LineFormatDesc pixelLine;
        pixelLine.LineStartPos = a_line.LineStartPos;
        pixelLine.CurrentLineWidth = TwipsToPixels(a_line.CurrentLineWidth);
        pixelLine.pWidths = a_line.pWidths;
        pixelLine.DashSymbolWidth = TwipsToPixels(a_line.DashSymbolWidth);
        pixelLine.pParaText = a_line.pParaText;
        pixelLine.NumCharsInLine = a_line.NumCharsInLine;
        pixelLine.LineWidthBeforeWordWrap = TwipsToPixels(a_line.LineWidthBeforeWordWrap);
        pixelLine.ParaTextLen = a_line.ParaTextLen;
        pixelLine.VisibleRectWidth = TwipsToPixels(a_line.VisibleRectWidth);
        pixelLine.ProposedWordWrapPoint = a_line.ProposedWordWrapPoint;
        pixelLine.UseHyphenation = a_line.UseHyphenation;
        pixelLine.Alignment = a_line.Alignment;

        // Both descriptions share the array of character widths, so it is converted in place. As in the original
        // game, it stays in pixels for the caller, even when the translator leaves the line alone.
        for (std::size_t i = 0; i < pixelLine.NumCharsInLine; ++i) {
            a_line.pWidths[i] = TwipsToPixels(a_line.pWidths[i]);
        }

        if (translator->OnWordWrapping(&pixelLine)) {
            a_line.ProposedWordWrapPoint = pixelLine.ProposedWordWrapPoint;
            a_line.UseHyphenation = pixelLine.UseHyphenation;
            return true;
        }
    }
    return false;
}
