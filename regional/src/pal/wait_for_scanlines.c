#include <stdint.h>

/* PAL frame pacing. Authored name. EGSDisplaySort passes its run flag,
 * but the counter loop reads the display interval directly. */
extern uint32_t GetRCnt(uint32_t counter);
extern uint32_t palLastCounter;
extern int16_t palDisplayInterval;

void palWaitForScanlines(uint8_t run)
{
    while ((GetRCnt(0xf2000001) & 0xffff) - palLastCounter <= palDisplayInterval * 250u) {
    }
    palLastCounter = GetRCnt(0xf2000001);
}
