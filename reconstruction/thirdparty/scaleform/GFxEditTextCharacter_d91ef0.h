// Source exposure: mixed (CrashLogger PDB names; the pinned image listing; the Fallout 4 sibling decompilation).
// Code origin: original; pinned-image observations, inferred ownership
// Adapted bodies: none
// GFxEditTextCharacter, TextDocumentListener: GUESS(low) STANDIN; owner inferred from nearby named functions and body shape
// Scaleform::GFx::TextField::TextDocumentListener::GetCharacterPath: CRASHLOGGER_PDB(59818@2026.10.24)
// GFxEditTextCharacterPrefix, GString, Function0cfc9d0, Function0d33400, a_path: GUESS(low); provisional names and shapes
// View_OnLineFormat: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); src/f4staging/f4blk_142290000_b_f4.cpp:291, its place among the virtual functions is not established
// DocViewLineFormat, a_view, a_line: as in GFxEditTextCharacter_d9e820.h, labelled there
// GFxCharacter: from GFxCharacter_d33ef0.h, labelled there
#pragma once
#include <cstdint>

#include "GFxCharacter_d33ef0.h"

namespace Scaleform
{
namespace Render
{
namespace Text
{
class DocView;
}
}
}

struct DocViewLineFormat;

// A string of the movie player; partial view.
class GString
{
public:
    void Function0cfc9d0();

    void* unk00;  // 00
};

// The part of a text field before its document listener; partial view.
class GFxEditTextCharacterPrefix : public GFxCharacter
{
public:
    virtual ~GFxEditTextCharacterPrefix();

    std::uint8_t unk38[0x148];  // 38
};

// Receives the requests of the document view that lays out the text of a text field; partial view.
class TextDocumentListener
{
public:
    virtual ~TextDocumentListener();
    virtual GString* GetCharacterPath(GString* a_path);
    virtual bool     View_OnLineFormat(Scaleform::Render::Text::DocView& a_view, DocViewLineFormat& a_line);
};

// A text field of a movie, which listens to its own document view; partial view.
class GFxEditTextCharacter : public GFxEditTextCharacterPrefix, public TextDocumentListener
{
public:
    GString* GetCharacterPath(GString* a_path) override;
    bool     View_OnLineFormat(Scaleform::Render::Text::DocView& a_view, DocViewLineFormat& a_line) override;  // compared: 0xd9e820
    void     Function0d33400(GString* a_path);
};
static_assert(sizeof(GFxEditTextCharacterPrefix) == 0x180, "the listener base starts at 0x180");
