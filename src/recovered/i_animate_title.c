#include <stdint.h>
#include <stddef.h>

/* iAnimateTitle: SYPHON.MAP name by position (follows iAnimateLoading, as in SF2). Steps the title screen's animate
 * factor (+76) and, while it is still changing, animates the title screen through whichever title overlay is loaded
 * (byte flag 0x80121B78 selects the alternate title overlay, see iSysStartState). The two overlay entry points are
 * guess names. */
extern unsigned char iModifyAnimateFactor(unsigned char increase, int *factor);
extern unsigned char AnimateTitleMode(unsigned char increase, int factor);
extern unsigned char AnimateAltTitleMode(unsigned char increase, int factor);
extern unsigned char sf_sys_alt_flag_80121B78[];

unsigned char iAnimateTitle(char *animate, unsigned char increase)
{
    unsigned char result;

    if (!iModifyAnimateFactor(increase, (int *)(animate + 76)))
        return 0;
    if (sf_sys_alt_flag_80121B78[0] == 0)
        result = AnimateTitleMode(increase, *(int *)(animate + 76));
    else
        result = AnimateAltTitleMode(increase, *(int *)(animate + 76));
    return result;
}