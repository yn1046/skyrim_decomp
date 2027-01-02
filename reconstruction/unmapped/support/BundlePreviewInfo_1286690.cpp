// Source exposure: mixed (community headers and the Fallout 4 sibling source through the included headers; CrashLogger PDB names through them; the pinned image's RTTI, std::function tables and listing).
// Code origin: original, written from the pinned image listing; the class is declared in the merged BNETRequester_5f9d00.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x1286690 BSPlatform::Vccs::BundlePreviewInfo::BundlePreviewInfo
// CI hash: 0x1286690 ??0BundlePreviewInfo@Vccs@BSPlatform@@QEAA@AEBV012@@Z
// Adapted bodies: none
#include "BundlePreviewInfo_1286690.h"

// Copies the preview. The second standard string stays empty.
// NOTE: original does not copy unk50.
BSPlatform::Vccs::BundlePreviewInfo::BundlePreviewInfo(const BundlePreviewInfo& a_other) :
    unkC0(a_other.unkC0),
    unkF0(a_other.unkF0)
{
    unk00 = a_other.unk00;
    unk10 = a_other.unk10;
    unk20 = a_other.unk20;
    unk30 = a_other.unk30;
    unk70 = a_other.unk70;
    unk80 = a_other.unk80;
    unk90 = a_other.unk90;
    unkA0 = a_other.unkA0;

    unk120.clear();
    for (std::uint32_t i = 0; i < a_other.unk120.size(); ++i) {
        unk120.push_back(a_other.unk120[i]);
    }
}
