/* SF3 retail BIN/TITLE2.OVL +0x978, 64 bytes.
 * iReinitMpInfo: counterpart name from the SF2 SYPHON.MAP, ported from the
 * SF2 reconstruction in src/recovered/title_overlay_ovla.c (MIT). SF3 only
 * relocates gMpGameInfo to 0x8012D6AC. */
#include "sf2/recovered.h"

void iReinitMpInfo(void)
{
    typedef struct { uint8_t unknown_00[40]; int32_t word[7]; } SfMpGameInfo68;
    extern SfMpGameInfo68 gMpGameInfo[];
    SfMpGameInfo68 *info;
    int32_t i;
    for (i = 0; i < 2; i++) {
        info = &gMpGameInfo[i];
        info->word[0] = 0;
        info->word[1] = 0;
        info->word[2] = 0;
        info->word[3] = 0;
        info->word[4] = 0;
        info->word[5] = 0;
        info->word[6] = 0;
    }
}
