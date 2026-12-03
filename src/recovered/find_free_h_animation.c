#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_find_free_hanimation.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void *FindFreeHAnimation(void)
{
    extern struct { int used; char pad[168]; } gHAnimationArray[];
    int i;
    for (i = 0; i < 14; i++) {
        if (gHAnimationArray[i].used == 0)
            return &gHAnimationArray[i];
    }
    return 0;
}
