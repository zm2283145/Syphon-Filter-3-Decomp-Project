/* SF3 TITLE2 +0x55FC: ported from SF2 src/recovered/overlay_sweep_round11.c (iSetupLevel) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 builds a 19-entry table and selects interface mode 10 (SF2: 21 and 9).
 * Renamed SF2-address labels: D_801582F8->D_8015E0D8, MenuSource_801385D4->MenuSource_8013C3B8. */
#include "sf2/recovered.h"

/* iSetupLevel: Builds the 19-entry level-select menu table, creates and styles its text window and switches the interface to level-select mode. */
void iSetupLevel(void)
{
    extern uint8_t *mData;
    extern int32_t MenuSource_8013C3B8[];
    extern struct E { int32_t a; int32_t *b; uint8_t *c; } D_8015E0D8[];
    int32_t win;
    int32_t i;
    struct E *t = D_8015E0D8;

    for (i = 0; i < 19; i++) {
        t->a = 0;
        t->b = &MenuSource_8013C3B8[i];
        t->c = mData + 0x8020 + i * 4;
        t++;
    }
    win = TextAddWindow(-70, -88, 170, 179);
    TextSetWindowColor(win, 110, 130, 200);
    TextSetWindowJustification(win, -1);
    *(int32_t *)(mData + 0x8004) = win;
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 10);
}
