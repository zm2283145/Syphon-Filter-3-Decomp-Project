/* SF3 retail BIN/MENU2.OVL +0x478; identical body to MENU +0x4C0.
 * Counterpart name from the SF2 SYPHON.MAP: iGetShownObjectives (40 bytes)
 * follows iMenuVolumeMusicStop (72 bytes) there, the same pair as MENU2
 * +0x430 / +0x478. Returns the objective bits that are shown but neither
 * completed nor failed. Word names are authored guesses. */
#include "sf2/recovered.h"

typedef struct SfObjectiveWords {
    uint32_t word_00;
    uint32_t completed_04;
    uint32_t failed_08;
    uint32_t enabled_0c;
    uint32_t shown_10;
} SfObjectiveWords;

extern SfObjectiveWords *gObjectives;

uint32_t iGetShownObjectives(void)
{
    uint32_t shown;

    shown = gObjectives->shown_10;
    shown &= ~(gObjectives->completed_04 | gObjectives->failed_08);
    return shown;
}
