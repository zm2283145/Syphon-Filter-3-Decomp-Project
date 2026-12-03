#include "sf3/recovered.h"

/* iAnimateLoading: SYPHON.MAP name. Steps the loading screen's animate factor (+72 in SF3; +68 in SF2) up or down and, while it is still
 * changing, animates the loading screen with it; returns 0 once the factor stops changing. */
unsigned char iAnimateLoading(char *screen, unsigned char increase)
{
    extern unsigned char iModifyAnimateFactor(unsigned char, int *);
    extern unsigned char AnimateLoadingScreen(unsigned char, int);
    return iModifyAnimateFactor(increase, (int *)(screen + 0x48)) ? AnimateLoadingScreen(increase, *(int *)(screen + 0x48)) : 0;
}
