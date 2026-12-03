#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_player_cleanup_before_nastiness.c with SF3 field offsets/constants (216->240); names from the SF2 SYPHON.MAP. */

int PlayerCleanupBeforeNastiness(char *gobj)
{
    extern void InterfaceWeaponSelect(int, int, int);
    InterfaceWeaponSelect(*(int *)(*(char **)(gobj + 0x20) + 0xf0), 0, 0);
    return 1;
}
