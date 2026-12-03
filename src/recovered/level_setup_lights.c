#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_level_setup_lights.c; names from the SF2 SYPHON.MAP. */

/* SF3 player records are 0x594 bytes with the display at +0xf8. */
void LevelSetupLights(void)
{
    extern struct { char pad[0xf8]; uint8_t **display; char pad2[0x498]; } gPlayerInfo[];
    extern uint8_t *gLevData;
    if (*gLevData) {
        EGSDisplayFogOn(*gPlayerInfo[0].display);
        if (gMultiPlayerFlag)
            EGSDisplayFogOn(*gPlayerInfo[1].display);
        EGSDisplaySetFogColor(*gPlayerInfo[0].display, gLevData + 4);
        if (gMultiPlayerFlag)
            EGSDisplaySetFogColor(*gPlayerInfo[1].display, gLevData + 4);
    }
}
