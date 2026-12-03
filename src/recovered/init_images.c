#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_init_images.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void InitImages(void)
{
    extern char gImages[];
    extern int gImagePtr;
    int i;
    for (i = 4 * 68; i >= 0; i -= 68)
        *(int *)(gImages + i + 4) = 0;
    gImagePtr = 0;
}
