/* SF3 MENU2 +0x6010: ported from SF2 src/recovered/overlay_sweep_round11.c (menu_06178) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 tests the menu-global flag at +16000 (SF2: +13672).
 * Renamed SF2-address labels: D_8014B03C->D_8014F5C0, MenuGlobal_80114920->MenuGlobal_80117688, MenuSource_8014B128->MenuSource_8014F6A8. */
#include "sf2/recovered.h"

/* MenuFunction_06010: Fills the generic menu entries with the briefing pointers and menu source slots when the briefing menu is not already set up. */
void MenuFunction_06010(void)
{
    typedef struct { int32_t a; int32_t *b; int32_t *c; } Ent;
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t *gBriefings;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014F6A8[];
    extern int32_t D_8014F5C0;
    int32_t i;
    Ent *m = mGenericMenuEntries;

    if (*(int32_t *)(MenuGlobal_80117688 + 16000) == 0) {
        for (i = 0; i < 3; i++) {
            m[i].a = 0;
            m[i].b = &gBriefings[i];
            m[i].c = &MenuSource_8014F6A8[i];
        }
        m[3].c = &MenuSource_8014F6A8[3];
        m[3].a = 0;
        D_8014F5C0 = 4;
        m[3].b = &gBriefings[4];
    }
}
