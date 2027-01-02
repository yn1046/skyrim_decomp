// Source exposure: mixed (public Fallout 4 sibling and pinned image listing).
// Code origin: adapted from the sibling decompilation using the shared page table declarations.
// SPDX-License-Identifier: CC0-1.0
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1422f0000_1_o2.cpp:461
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1422f0000_1_o2.cpp:419
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x1190540 PageTable_1190ce0::MapRange
// Adapted bodies: PageTable_1190ce0::MapRange follows PageTable::MapRange at line 461, using the existing level constants and header names.
// CI hash: 0x1190540 ?MapRange@PageTable_1190ce0@@QEAA_NPEAX_K@Z
#include "PageTable_1190ce0_1190540.h"

// Map the pages of a range and unmap the prefix on allocation failure.
bool PageTable_1190ce0::MapRange(void* mem, std::uint64_t size)
{
    const std::uint64_t address = reinterpret_cast<std::uint64_t>(mem);

    const std::uint64_t startIndex5 = address >> Heap_Lv5_PageShift;
    const std::uint64_t endIndex5 = (address + size - 1) >> Heap_Lv5_PageShift;

    for (std::uint64_t i5 = startIndex5; i5 <= endIndex5; ++i5) {
        Header5_1190ce0* table5 = RootTable + i5;

        if (!table5->AddRef(pStarter)) {
            const std::uint64_t badSize = (i5 - startIndex5) << Heap_Lv5_PageShift;
            UnmapRange(mem, badSize);
            return false;
        }

        std::uint64_t i4 = 0;
        std::uint64_t endIndex4 = Heap_Lv4_TableSize - 1;

        if (i5 == startIndex5) {
            i4 = (address & kLv5Mask) >> Heap_Lv4_PageShift;
        }
        if (i5 == endIndex5) {
            endIndex4 = ((address + size - 1) & kLv5Mask) >> Heap_Lv4_PageShift;
        }

        const std::uint64_t startIndex4 = i4;

        for (; i4 <= endIndex4; ++i4) {
            Header4_1190ce0* table4 = table5->GetTable(i4);

            if (!table4->AddRef(pStarter)) {
                const std::uint64_t badSize = ((i5 - startIndex5) << Heap_Lv5_PageShift) +
                                ((i4 - startIndex4) << Heap_Lv4_PageShift);
                UnmapRange(mem, badSize);
                return false;
            }

            std::uint64_t i3 = 0;
            std::uint64_t endIndex3 = Heap_Lv3_TableSize - 1;

            if (i4 == startIndex4) {
                i3 = (address & kLv4Mask) >> Heap_Lv3_PageShift;
            }
            if (i4 == endIndex4) {
                endIndex3 = ((address + size - 1) & kLv4Mask) >> Heap_Lv3_PageShift;
            }

            const std::uint64_t startIndex3 = i3;

            for (; i3 <= endIndex3; ++i3) {
                Header3_1190ce0* table3 = table4->GetTable(i3);

                if (!table3->AddRef(pStarter)) {
                    const std::uint64_t badSize = ((i5 - startIndex5) << Heap_Lv5_PageShift) +
                                    ((i4 - startIndex4) << Heap_Lv4_PageShift) +
                                    ((i3 - startIndex3) << Heap_Lv3_PageShift);
                    UnmapRange(mem, badSize);
                    return false;
                }

                std::uint64_t i2 = 0;
                std::uint64_t endIndex2 = Heap_Lv2_TableSize - 1;

                if (i3 == startIndex3) {
                    i2 = (address & kLv3Mask) >> Heap_Lv2_PageShift;
                }
                if (i3 == endIndex3) {
                    endIndex2 = ((address + size - 1) & kLv3Mask) >> Heap_Lv2_PageShift;
                }

                const std::uint64_t startIndex2 = i2;

                for (; i2 <= endIndex2; ++i2) {
                    Header2_1190ce0* table2 = table3->GetTable(i2);

                    if (!table2->AddRef(pStarter)) {
                        const std::uint64_t badSize = ((i5 - startIndex5) << Heap_Lv5_PageShift) +
                                        ((i4 - startIndex4) << Heap_Lv4_PageShift) +
                                        ((i3 - startIndex3) << Heap_Lv3_PageShift) +
                                        ((i2 - startIndex2) << Heap_Lv2_PageShift);
                        UnmapRange(mem, badSize);
                        return false;
                    }
                }
            }
        }
    }

    return true;
}
