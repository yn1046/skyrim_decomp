// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries through ServiceRequestBase_13d41d0.h).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x13e0340 RequestReport13e0340::DescribeTexts
// CI hash: 0x13e0340 ?DescribeTexts@RequestReport13e0340@@QEAAXAEBV?$FieldNameList@$09@@0PEBDAEAUFixedBuffer13d7180@@@Z
// Adapted bodies: none
#include "RequestReport13e0340.h"

#include <cstring>

// Writes the address and two numbers of the request to the message and then covers values in it with stars: the quoted text after each name
// in a_textFields, and the quoted texts in the brackets after each name in a_listFields.
void RequestReport13e0340::DescribeTexts(const FieldNameList<10>& a_textFields, const FieldNameList<10>& a_listFields, const char* a_address,
                                         FixedBuffer13d7180& a_message)
{
    a_message.Format(kFormatAddress1b0cd58, a_address, unk1E30, unk1E28);

    // The names whose value is one text, at each place where the name stands.
    const FieldName* textFields = a_textFields.begin();
    const FieldName* field = textFields;
    bool more = true;
    while (more) {
        more = false;
        if (field < textFields + a_textFields.count) {
            const char* text = a_message.data;
            const char* found = FindText128eea0(text, field->text);
            while (found) {
                found += strnlen_s(field->text, a_message.length) + 1;
                if (!HideQuoted(a_message, text, found)) {
                    break;
                }
                found = FindText128eea0(found, field->text);
            }
            ++field;
            more = true;
        }
    }

    // The names whose value is a list in brackets, at the first place only.
    // NOTE: original stops for all further names when no bracket follows within five characters.
    const FieldName* listFields = a_listFields.begin();
    const FieldName* listField = listFields;
    more = true;
    while (more) {
        more = false;
        if (listField < listFields + a_listFields.count) {
            const char* text = a_message.data;
            const char* found = FindText128eea0(text, listField->text);
            if (found) {
                found += strnlen_s(listField->text, a_message.length) + 1;
                const char* listStart = Function128ee70(found, '[', false);
                if (!listStart || listStart >= found + kMaxQuoteDistance) {
                    return;
                }
                const char* listEnd = Function128ee70(listStart, ']', false);
                const char* position = listStart;
                while (HideQuoted(a_message, text, position)) {
                    const char* comma = Function128ee70(position, ',', false);
                    if (!comma || (listEnd && comma > listEnd)) {
                        break;
                    }
                    position = comma + 1;
                }
            }
            ++listField;
            more = true;
        }
    }
}
