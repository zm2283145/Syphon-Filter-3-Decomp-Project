/* SF3 retail BIN/MENU.OVL +0x1D44: iExecuteMain. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iExecuteMain, SF2 637040a). Its 7-entry jump table is checked at its retail .rdata address 0x80146C38. Renamed SF2-address labels: D_8014AE04->D_8014F88C, D_8014AEEC->D_8014F974, D_8014B624->D_801500B0. */
/* iExecuteMain: MENU main-menu select handler: switches on the current item; pushes menu 7 when D_8014F88C points at D_801500B0, pushes the item's mapped menu when weapons are available (item 1) or more than one briefing exists (item 4) or unconditionally (item 5), and otherwise plays the refusal sound. */
void iExecuteMain(void)
{
    extern int32_t mCurItem;
    extern uint8_t D_8014F974[];
    extern int32_t *D_8014F88C;
    extern int32_t D_801500B0[];
    extern uint8_t *gPlayerInfo;
    extern int32_t *gBriefings;
    extern void iMenuPushMenu(int32_t mode);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    switch (mCurItem) {
    case 0:
        if (D_8014F88C == D_801500B0) {
            iMenuPushMenu(7);
            break;
        }
        goto fail;
    case 1:
        if ((int32_t)WeaponNumAvailable(gPlayerInfo) <= 0)
            goto fail;
        goto push;
    case 4:
        if (gBriefings[3] < 2)
            goto fail;
    case 5:
    push:
        iMenuPushMenu(D_8014F974[mCurItem]);
        break;
    case 2:
    case 3:
    fail:
        SysPlaySong(5, 0, 0, 0);
        break;
    case 6:
        break;
    }
}
