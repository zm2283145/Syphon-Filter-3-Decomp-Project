#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_controller_reset_vibration_instructions.c; names from the SF2 SYPHON.MAP. */

void iControllerResetVibrationInstructions(void)
{
    extern char mVibInstr[];
    int i;
    for (i = 0; i < 96; i += 16) {
        *(int *)(mVibInstr + i + 4) = 0;
        *(int *)(mVibInstr + i) = 0;
        *(int *)(mVibInstr + i + 8) = 0;
        *(int *)(mVibInstr + i + 12) = 0;
    }
}
