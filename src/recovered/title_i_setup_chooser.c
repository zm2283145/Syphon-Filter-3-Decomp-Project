/* SF3 retail BIN/TITLE.OVL +0x4880..+0x4AE0: iSetupChooser (608 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iSetupChooser (SF2 twin title_0555C): chooser setup - rereads the card directory when needed and, for operations 2..4, builds the load/save item list (header, one item per used file slot, a new-file item when saving with enough free blocks, exit); otherwise clears the count and pops the title mode. Renamed labels: D_801566BC->D_80156EFC, D_80156B6C->titleSaveEntries_801573AC, D_80157370->D_80158DC0, D_80157372->D_80158DC2, D_80157378->D_80158DC8, D_80158684->D_8015E71C, D_801587EC->D_8015E8F0, D_801587F0->D_8015E8F4, D_801587F4->D_8015E8F8, func_8014F5EC->sf_func_8014F5EC. */
/* iSetupChooser: Chooser setup: unless the card state or file count is set, rereads the card directory; for operations 2..4 builds the title item list - the header text (load vs save), one item per used file slot (bit array) with its name and text slot, a 'new file' item when saving and enough blocks are free, and the exit item - and stores the item count; otherwise clears the count and pops the title mode. */
void iSetupChooser(void)
{
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bitarray[word] & mask;
    }
    struct TitleItem { int32_t type; char **str; int32_t *text; };
    extern uint8_t *mData;
    extern uint32_t D_80158DC8;
    extern uint8_t D_80158DC2;
    extern uint8_t mSettingsExist;
    extern uint8_t D_80158DC0;
    struct TitleMenu { struct TitleItem item[22]; int32_t count; };
    extern struct TitleMenu titleSaveEntries_801573AC;
    extern char *D_8015E8F0[];
    extern char *D_8015E8F4[];
    extern char *D_8015E8F8[];
    extern char *D_8015E71C[];
    extern char *D_80156EFC[];
    extern void sf_func_8014F5EC(void);
    extern uint32_t iOperationNext(void);
    extern void iTitlePopMode(void);
    uint32_t op;
    uint32_t i;
    int32_t n;
    int32_t reserve;

    if (*(int32_t *)(mData + 0x9A7C) == 0 && D_80158DC8 == 0)
        sf_func_8014F5EC();
    op = iOperationNext();
    switch (op) {
    case 2:
    case 3:
    case 4:
        if (op == 2)
            titleSaveEntries_801573AC.item[0].str = D_8015E8F0;
        else
            titleSaveEntries_801573AC.item[0].str = D_8015E8F4;
        n = 1;
        for (i = 0; i < D_80158DC8; i++) {
            if (BitArrayTest((uint32_t *)&D_80158DC2, i)) {
                titleSaveEntries_801573AC.item[n].type = 0;
                titleSaveEntries_801573AC.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
                titleSaveEntries_801573AC.item[n].str = &D_80156EFC[i];
                n++;
            }
        }
        reserve = 2;
        if (!mSettingsExist)
            reserve = 3;
        if (op != 2 && D_80158DC0 <= 15 - reserve) {
            titleSaveEntries_801573AC.item[n].str = D_8015E8F8;
            titleSaveEntries_801573AC.item[n].type = 0;
            titleSaveEntries_801573AC.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
            n++;
        }
        titleSaveEntries_801573AC.item[n].str = D_8015E71C;
        titleSaveEntries_801573AC.item[n].type = 0;
        titleSaveEntries_801573AC.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
        titleSaveEntries_801573AC.count = n + 1;
        break;
    default:
        titleSaveEntries_801573AC.count = 0;
        iTitlePopMode();
        break;
    }
}
