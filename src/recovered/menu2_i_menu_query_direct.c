/* SF3 retail BIN/MENU2.OVL +0x172C: iMenuQueryDirect. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iMenuQueryDirect, SF2 637040a).  Renamed SF2-address labels: D_8014AEC0->D_8014F444, D_8014AED0->D_8014F454, D_8014AED4->D_8014F458, D_8014AF9C->D_8014F520, MenuGlobal_8014AEDC->MenuGlobal_8014F460, MenuGlobal_8014AEE0->MenuGlobal_8014F464. */
/* iMenuQueryDirect: Opens a menu query: records the query type, switches to (or pushes) menu mode 5, stores the callback, query text and initial item, then by type draws the instruction line and sets the query answer state. */
void iMenuQueryDirect(int32_t text, int32_t type, int32_t item, void (*callback)(void))
{
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern int32_t MenuGlobal_8014F460;
    extern void (*MenuGlobal_8014F464)(void);
    extern int32_t D_8014F444;
    extern int32_t D_8014F454;
    extern int32_t D_8014F458;
    extern int32_t D_8014F520;
    extern void iMenuSetMenu(int32_t mode);
    extern void iMenuPushMenu(int32_t mode);
    extern void iDrawInstructions(int32_t first, int32_t second);
    int32_t *state = &D_8014F520;
    MenuGlobal_8014F460 = type;
    if (mMenuMode == 5)
        iMenuSetMenu(5);
    else
        iMenuPushMenu(5);
    MenuGlobal_8014F464 = callback;
    D_8014F444 = text;
    mCurItem = item;
    switch ((uint32_t)type) {
    case 0:
        iDrawInstructions(8, 10);
    case 1:
        *state = 1;
        D_8014F454 = 0;
        D_8014F458 = 0;
        break;
    case 2:
        iDrawInstructions(0, 4);
        *state = 2;
        D_8014F454 = 2;
        D_8014F458 = 0;
        break;
    }
}
