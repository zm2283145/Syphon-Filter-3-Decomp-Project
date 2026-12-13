/* SF3 retail BIN/TITLE2.OVL +0x5354..+0x55B4: iSetupChooser (608 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iSetupChooser (TITLE2 copy; SF2 twin title_0555C): chooser setup. Renamed labels: D_801566BC->D_8015C7AC, D_80156B6C->titleSaveEntries_8015CC5C, D_80157370->D_8015E5F8, D_80157372->D_8015E588, D_80157378->D_8015E320, D_80158684->D_8015E71C, D_801587EC->D_8015E8F0, D_801587F0->D_8015E8F4, D_801587F4->D_8015E8F8, func_8014F5EC->sf_func_8014F5EC. */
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
    extern uint32_t D_8015E320;
    extern uint8_t D_8015E588;
    extern uint8_t mSettingsExist;
    extern uint8_t D_8015E5F8;
    struct TitleMenu { struct TitleItem item[22]; int32_t count; };
    extern struct TitleMenu titleSaveEntries_8015CC5C;
    extern char *D_8015E8F0[];
    extern char *D_8015E8F4[];
    extern char *D_8015E8F8[];
    extern char *D_8015E71C[];
    extern char *D_8015C7AC[];
    extern void sf_func_8014F5EC(void);
    extern uint32_t iOperationNext(void);
    extern void iTitlePopMode(void);
    uint32_t op;
    uint32_t i;
    int32_t n;
    int32_t reserve;

    if (*(int32_t *)(mData + 0x9A7C) == 0 && D_8015E320 == 0)
        sf_func_8014F5EC();
    op = iOperationNext();
    switch (op) {
    case 2:
    case 3:
    case 4:
        if (op == 2)
            titleSaveEntries_8015CC5C.item[0].str = D_8015E8F0;
        else
            titleSaveEntries_8015CC5C.item[0].str = D_8015E8F4;
        n = 1;
        for (i = 0; i < D_8015E320; i++) {
            if (BitArrayTest((uint32_t *)&D_8015E588, i)) {
                titleSaveEntries_8015CC5C.item[n].type = 0;
                titleSaveEntries_8015CC5C.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
                titleSaveEntries_8015CC5C.item[n].str = &D_8015C7AC[i];
                n++;
            }
        }
        reserve = 2;
        if (!mSettingsExist)
            reserve = 3;
        if (op != 2 && D_8015E5F8 <= 15 - reserve) {
            titleSaveEntries_8015CC5C.item[n].str = D_8015E8F8;
            titleSaveEntries_8015CC5C.item[n].type = 0;
            titleSaveEntries_8015CC5C.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
            n++;
        }
        titleSaveEntries_8015CC5C.item[n].str = D_8015E71C;
        titleSaveEntries_8015CC5C.item[n].type = 0;
        titleSaveEntries_8015CC5C.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
        titleSaveEntries_8015CC5C.count = n + 1;
        break;
    default:
        titleSaveEntries_8015CC5C.count = 0;
        iTitlePopMode();
        break;
    }
}
