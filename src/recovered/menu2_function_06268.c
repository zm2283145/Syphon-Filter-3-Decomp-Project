#include "sf3/recovered.h"

/* iSetupCentering (MENU2 +0x609C, 460 bytes) is grouped with MenuFunction_06268 (148 bytes): the 608-byte .text is exactly the retail allocation 0x609C-0x62FC. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_06204, SF2 637040a). SF3 menu poly/fade area at MenuGlobal+0x1E290 (SF2 +0x1D538; the known +0xD58 shift). Menu font at MenuGlobal+16000 (SF2 +13672). MENU2 has five centering strings. Name from the SF2 SYPHON.MAP (iSetupCentering). Renamed SF2-address labels: D_8014B1D8->D_8014F758, D_8014B634->D_8014FBB4, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_80120906->MenuGlobal_80123666, MenuGlobal_8014B1B4->MenuGlobal_8014F734. */
/* iSetupCentering: Enters screen centering: switches interface mode, clears instructions, dims the six centering strings, adds a persistent prompt string and builds a Poly4F backdrop 5x4 pixels around its rectangle, marks the poly semi-transparent and adds it to the text camera, then saves the string handle and the current screen offset and sets bit 0 of MenuGlobal_80123666. Counterpart of iLeaveCentering. */
void iSetupCentering(void)
{
    extern int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *object);
    extern uint8_t *MenuGlobal_80117688[];
    extern int32_t D_8014F758[];
    extern char *D_8014FBB4;
    extern int32_t MenuGlobal_8014F734;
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
    for (i = 0; i < 5; i++)
        TextSetStringIntensity(D_8014F758[i], 0, 0, 0);
    menu = MenuGlobal_80117688;
    string = TextAddPersistentString(D_8014FBB4, *menu + 0x3E80, 0, 0);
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
    MenuGlobal_8014F734 = string;
    mCurItem[0] = gScreenOffset[0];
    mCurItem[1] = gScreenOffset[1];
    MenuGlobal_80123666 |= 1;
}

// SYM menuIndex_8012E2C4=0x8012E2C4
// SYM menuChecks_80146AF8=0x80146AF8
// SYM menuText_8014F388=0x8014F388
// SYM menuYes_8014FBA0=0x8014FBA0
// SYM menuNo_8014FBA4=0x8014FBA4
typedef struct MenuCheck { int32_t unknown0; int32_t unknown4; int32_t enabled; int32_t (*check)(void); } MenuCheck;
extern int16_t menuIndex_8012E2C4;
extern MenuCheck menuChecks_80146AF8[];
extern void *menuText_8014F388;
extern int32_t menuYes_8014FBA0;
extern int32_t menuNo_8014FBA4;

void MenuFunction_06268(void)
{
    MenuCheck *check = &menuChecks_80146AF8[menuIndex_8012E2C4];
    int32_t ok;
    if (menuIndex_8012E2C4 < 19) {
        if (check->enabled) {
            if (check->check)
                ok = check->check();
            else
                ok = 1;
        } else {
            ok = 0;
        }
        if (ok) {
            menuText_8014F388 = &menuYes_8014FBA0;
            return;
        }
    }
    menuText_8014F388 = &menuNo_8014FBA4;
}
