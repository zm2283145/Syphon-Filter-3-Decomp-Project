/* EGSDisplayFogSort: name is a GUESS (SF3 routine between EGSDisplaySortFogScrim and FogFlashlightOff); it runs
 * the fog sort pass (iEGSDisplayFogSortPass @80014054, guessed name) for both passes and formats a debug string. */
#include <stdint.h>
extern uint8_t gCameraArray[];
extern int32_t gFogDebugEnable;
extern char gFogDebugText[8];
extern char gFogDebugFormat[8];
extern void iEGSDisplayFogSortPass(int pass, uint8_t *camera);
extern int sprintf(char *, const char *, ...);

void EGSDisplayFogSort(void)
{
    iEGSDisplayFogSortPass(1, gCameraArray);
    if (!(*(uint16_t *)(gCameraArray + 6) & 0x10)) {
        iEGSDisplayFogSortPass(0, gCameraArray);
    }
    if (gFogDebugEnable) {
        sprintf(gFogDebugText, gFogDebugFormat);
    }
}

