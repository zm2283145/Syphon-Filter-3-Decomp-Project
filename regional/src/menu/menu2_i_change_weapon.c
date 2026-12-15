/* PAL menu-state layout. The original notes below describe the US source. */
/* SF3 retail BIN/MENU2.OVL +0x320C: iChangeWeapon. Exact at its own bytes; the standalone .text adds 8 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iChangeWeapon, SF2 637040a). SF3 sprite records at MenuGlobal+0x1DCCC (SF2 +0x1CFF4), rounds-string font at +0x5760 (SF2 +0x4A58) and a 32-byte text buffer (SF2 24). Renamed SF2-address labels: D_801423FC->D_80146C34, D_8014B644->D_8014FBC4, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014B1B4->MenuGlobal_8014F734. */
/* iChangeWeapon: Weapon-select change handler: hides the current item's sprite if shown, runs the generic change step and redraws instructions; unless the direction is 0x7F, re-adds the sprite for the newly selected weapon and either builds/updates the persistent rounds string (weapons whose gWeaponInfo byte +0xD is set) or clears and removes it. */
void iChangeWeapon(int32_t direction)
{
    extern uint8_t *MenuGlobal_80117688[];
    extern int32_t mCurItem;
    extern uint32_t gPlayerInfo;
    extern uint8_t gWeaponInfo[][36];
    extern int32_t MenuGlobal_8014F734[];
    extern char *D_8014FBC4;
    extern char D_80146C34[];
    extern void iChangeGeneric(int32_t direction);
    extern void iDrawInstructions(int32_t which, int32_t detail);
    extern int32_t MenuFunction_01F44(int32_t item);
    extern void WeaponMakeRoundsString(uint32_t player, int32_t weapon, char *text);
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern int32_t TextAddPersistentString(char *text, void *font, int32_t x, int32_t y);
    extern void TextRemoveString(int32_t string);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    uint8_t **base = MenuGlobal_80117688;
    uint8_t *sprites = *base + (0x1dccc + SF3_PAL_MENU_DELTA_B);
    uint32_t player = gPlayerInfo;
    int32_t weapon;
    void *font;
    char text[32];

    if (*(int32_t *)(sprites + mCurItem * 44 + 0x28) != 0)
        EGSDisplayDeleteSprite((uint8_t *)gTextCamera, sprites + mCurItem * 44);
    iChangeGeneric(direction);
    iDrawInstructions(0, 4);
    if (direction == 0x7f)
        return;
    weapon = MenuFunction_01F44(mCurItem);
    EGSDisplayAddSprite((uint8_t *)gTextCamera, sprites + mCurItem * 44);
    if (gWeaponInfo[weapon][0xd] != 0) {
        int32_t *handle;
        font = *base + (0x5760 + PAL_ROUNDS_SHIFT);
        strcpy(text, D_8014FBC4);
        WeaponMakeRoundsString(player, weapon, text + PAL_ROUNDS_PREFIX);
        handle = MenuGlobal_8014F734;
        if (*handle != -1) {
            *handle = TextReplaceString(*handle, text);
        } else {
            *handle = TextAddPersistentString(text, font, 0x31, -0x54);
            TextSetStringIntensity(*handle, 110, 130, 200);
        }
    } else {
        int32_t *handle = MenuGlobal_8014F734;
        if (*handle != -1) {
            int32_t string = *handle;
            *handle = -1;
            TextRemoveString(TextReplaceString(string, D_80146C34));
        }
    }
}
