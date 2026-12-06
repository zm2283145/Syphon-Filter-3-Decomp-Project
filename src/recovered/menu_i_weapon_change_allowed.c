/* SF3 retail BIN/MENU.OVL +0x204C. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb6.c (MIT). */
#include "sf2/recovered.h"

/* iExecuteOption (MENU +0x1F78, 212 bytes) is grouped with iWeaponChangeAllowed (+0x204C, 284 bytes): the 496-byte .text is exactly the retail allocation 0x1F78-0x2168. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iExecuteOption, SF2 637040a). SF3 query texts 0x4D/0x4E/0x4B (SF2 0x4C/0x4D/0x4A); the case 8 block (menu 4) precedes the case 9 block (menu 1) as in the retail jump table. Renamed SF2-address labels: D_8014AF3C->D_8014F9C4. */
/* iExecuteOption: MENU options select handler: switches on the current item; items 0, 1 and 3 open confirmation queries 0x4C, 0x4D and 0x4A with their MENU callbacks, item 2 records the highest saved level plus one and pushes menu 2, and items 9 and 8 push menus 1 and 4. */
void iExecuteOption(void)
{
    extern int32_t mCurItem;
    extern int32_t D_8014F9C4;
    extern void MenuFunction_01418(void);
    extern void MenuFunction_01494(void);
    extern void MenuFunction_014D4(void);
    extern void MenuFunction_01634(int32_t text, int32_t a, int32_t b, void (*callback)(void));
    extern int32_t SaveGetHighestLevel(void);
    extern void iMenuPushMenu(int32_t mode);
    switch (mCurItem) {
    case 0:
        MenuFunction_01634(0x4d, 2, 0, MenuFunction_014D4);
        break;
    case 1:
        MenuFunction_01634(0x4e, 2, 0, MenuFunction_01494);
        break;
    case 3:
        MenuFunction_01634(0x4b, 2, 0, MenuFunction_01418);
        break;
    case 2:
        D_8014F9C4 = SaveGetHighestLevel() + 1;
        iMenuPushMenu(2);
        break;
    case 8:
        iMenuPushMenu(4);
        break;
    case 9:
        iMenuPushMenu(1);
        break;
    }
}

uint8_t iWeaponChangeAllowed(void)
{
    extern SfAddress gPlayerInfo;
    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            uint32_t mask = 1 << (bit & 31);
            return bits[word] & mask;
        }
    }
    uint32_t *cas = (uint32_t *)((SfAddress *)gPlayerInfo)[4];
    uint8_t mode = ((uint8_t *)cas)[12];
    if ((mode == 1 || mode == 2) && mode != 8
        && !testBit(cas, 12)
        && !testBit(cas, 13)
        && !testBit(cas, 11)
        && !(cas[2] & 0x80))
        return 1;
    return 0;
}
