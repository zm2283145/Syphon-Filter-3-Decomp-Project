/* SF3 retail BIN/MENU.OVL +0x6618. Name is a guess: selects one of two strings depending on
 * whether the current level's 16-byte info entry is enabled (optional check callback). */
#include "sf2/recovered.h"

/* iSetupCentering (MENU +0x644C, 460 bytes) is grouped with MenuPickLevelString_6618 (148 bytes): the 608-byte .text is exactly the retail allocation 0x644C-0x66AC. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_06204, SF2 637040a). SF3 menu poly/fade area at MenuGlobal+0x1E290 (SF2 +0x1D538; the known +0xD58 shift). Menu font at MenuGlobal+16000 (SF2 +13672). Name from the SF2 SYPHON.MAP (iSetupCentering, 460 bytes). Renamed SF2-address labels: D_8014B1D8->D_8014FC68, D_8014B634->D_801500C4, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_80120906->MenuGlobal_80123666, MenuGlobal_8014B1B4->MenuGlobal_8014FC44. */
/* iSetupCentering: Enters screen centering: switches interface mode, clears instructions, dims the six centering strings, adds a persistent prompt string and builds a Poly4F backdrop 5x4 pixels around its rectangle, marks the poly semi-transparent and adds it to the text camera, then saves the string handle and the current screen offset and sets bit 0 of MenuGlobal_80123666. Counterpart of iLeaveCentering. */
void iSetupCentering(void)
{
    extern uint8_t *MenuGlobal_80117688[];
    extern int32_t D_8014FC68[];
    extern char *D_801500C4;
    extern int32_t MenuGlobal_8014FC44;
    extern uint16_t gScreenOffset[];
    extern uint16_t mCurItem[];
    extern uint16_t MenuGlobal_80123666;
    extern void iDrawInstructions(int32_t which, int32_t detail);
    extern int32_t TextAddPersistentString(char *text, void *font, int32_t x, int32_t y);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern int16_t *TextStringRect(int32_t string, int32_t mode);
    uint32_t i;
    int32_t string;
    int16_t *rect;
    uint8_t **menu;
    uint8_t *base;
    uint8_t *poly;

    InterfaceSetMode(0, 1);
    iDrawInstructions(10, 10);
    for (i = 0; i < 6; i++)
        TextSetStringIntensity(D_8014FC68[i], 0, 0, 0);
    menu = MenuGlobal_80117688;
    string = TextAddPersistentString(D_801500C4, *menu + 0x3E80, 0, 0);
    TextSetStringJustification(string, 0);
    TextSetStringIntensity(string, 130, 160, 200);
    rect = TextStringRect(string, 0);
    base = *menu;
    poly = base + 0x1e290;
    EGSDisplayBuildPoly4F(poly, 0,
        ((rect[0] - 5) & 0xffff) | ((rect[1] - 4) << 16),
        ((rect[0] + rect[2] + 5) & 0xffff) | ((rect[1] - 4) << 16),
        ((rect[0] - 5) & 0xffff) | ((rect[1] + rect[3] + 4) << 16),
        ((rect[0] + rect[2] + 5) & 0xffff) | ((rect[1] + rect[3] + 4) << 16));
    base[0x1e29f] |= 2;
    EGSDisplayAddPoly((uint8_t *)gTextCamera, poly);
    MenuGlobal_8014FC44 = string;
    mCurItem[0] = gScreenOffset[0];
    mCurItem[1] = gScreenOffset[1];
    MenuGlobal_80123666 |= 1;
}

typedef struct MenuLevelInfo16View {
    int32_t unknown_00;
    int32_t unknown_04;
    int32_t enabled;
    int32_t (*check)(void);
} MenuLevelInfo16View;

extern int16_t menuLevel_8012E2C4;
extern MenuLevelInfo16View menuLevelInfo_80146AF8[];
extern uint8_t menuStringA_801500B0[];
extern uint8_t menuStringB_801500B4[];
extern uint8_t *menuString_8014F88C;

void MenuPickLevelString_6618(void)
{
    MenuLevelInfo16View *info = &menuLevelInfo_80146AF8[menuLevel_8012E2C4];
    uint8_t *text;
    int32_t ok;
    if (menuLevel_8012E2C4 < 19) {
        if (info->enabled) {
            ok = 1;
            if (info->check) {
                ok = info->check();
            }
        } else {
            ok = 0;
        }
        if (ok) {
            text = menuStringA_801500B0;
            goto done;
        }
    }
    text = menuStringB_801500B4;
done:
    menuString_8014F88C = text;
}
