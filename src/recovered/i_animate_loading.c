#include <stdint.h>
#include <stddef.h>

/* iAnimateLoading: SYPHON.MAP name (SF2 0x8005DD48; SF2 order iAnimateLoading, iAnimateTitle). Steps the loading
 * screen's animate factor (+0x48) and, while it is still changing, animates the loading screen. The callee
 * 0x801643B0 lies past the TITLE overlay (org 0x80150950), like SF2's AnimateLoadingScreen 0x80160740; SF3's
 * AnimateTitleMode is called by iAnimateTitle 0x800626C0. Renamed from iAnimateTitle (main-a round 13). */
extern unsigned char iModifyAnimateFactor(unsigned char increase, int *factor);
extern unsigned char AnimateLoadingScreen(unsigned char increase, int factor);

unsigned char iAnimateLoading(char *animate, unsigned char increase)
{
    int result;
    if (iModifyAnimateFactor(increase, (int *)(animate + 0x48)))
        result = AnimateLoadingScreen(increase, *(int *)(animate + 0x48));
    else
        result = 0;
    return result;
}