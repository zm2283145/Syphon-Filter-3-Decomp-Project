#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP; AnimateTitleMode lives in the
 * TITLE overlay. The animate factor word sits at +0x48 (authored). */
extern unsigned char iModifyAnimateFactor(unsigned char increase, int *factor);
extern unsigned char AnimateTitleMode(unsigned char increase, int factor);

unsigned char iAnimateTitle(char *animate, unsigned char increase)
{
    int result;
    if (iModifyAnimateFactor(increase, (int *)(animate + 0x48)))
        result = AnimateTitleMode(increase, *(int *)(animate + 0x48));
    else
        result = 0;
    return result;
}