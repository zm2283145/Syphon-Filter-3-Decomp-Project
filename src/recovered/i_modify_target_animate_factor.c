#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_modify_target_animate_factor.c with SF3 field offsets/constants (84->88); names from the SF2 SYPHON.MAP. */

int iModifyTargetAnimateFactor(char *target, int delta)
{
    extern void iDeleteTargetCursor(char *);
    int factor = *(int *)(target + 0x58);
    if (factor == -1 && delta < 0)
        return factor;
    if (factor == 4 && delta > 0)
        return factor;
    factor += delta;
    if (factor < 0) {
        factor = -1;
        iDeleteTargetCursor(target);
        *(int *)(target + 0x58) = factor;
    } else {
        if (factor >= 5)
            factor = 4;
        *(int *)(target + 0x58) = factor;
    }
    return factor;
}
