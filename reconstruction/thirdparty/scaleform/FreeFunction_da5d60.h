// Source exposure: mixed (community headers, CrashLogger PDB names and Skyrim LE symbol map through the included headers; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing, in the shape of the merged GASPointProto::clone.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// ScriptRectangleClone, a_call: GUESS(low); the image registers the function under the script name clone
// GASFnCall: from thirdparty/scaleform/GASFnCall_d0c840.h, labelled there
// Adapted bodies: ScriptRectangleClone follows GASPointProto::clone of thirdparty/scaleform/GASPointProto_dad2b0.cpp (MIT, shaped there from the image listing); CollectedPtr::~CollectedPtr of GASFnCall_d0c840.h is shaped like CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/G/GPtr.h:77 (MIT)
#pragma once

#include "../../unmapped/support/FreeFunction_da9060.h"

// The script function Rectangle.clone.
void ScriptRectangleClone(const GASFnCall& a_call);  // compared: 0xda5d60
