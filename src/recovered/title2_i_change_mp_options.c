/* SF3 retail BIN/TITLE2.OVL +0xA7BC: iChangeMpOptions. Ported from the SF2 recovered
 * src/recovered/title_overlay_round44.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iChangeMpOptions(int player, int option)
{
    extern uint8_t mpOptionIndex_8012D738;
    extern uint8_t gSplitVertical;
    extern void iChangeMpGeneric(int, int, int);
    switch (option) {
    case 0:
        iChangeMpGeneric(player, 0, (mpOptionIndex_8012D738 & 1) + 1);
        break;
    case 1:
        iChangeMpGeneric(player, 1, gSplitVertical != 0);
        break;
    case 5:
        iChangeMpGeneric(player, 5, (uint8_t)SysSoundGetStereoFlag());
        break;
    default:
        iChangeMpGeneric(player, option, 0);
        break;
    }
}
