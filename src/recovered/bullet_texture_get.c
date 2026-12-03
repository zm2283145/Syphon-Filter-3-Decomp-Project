#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_bullet_texture_get.c with SF3 field offsets/constants (26->30); names from the SF2 SYPHON.MAP. */

void *BulletTextureGet(unsigned int type)
{
    extern int gBulletTypeLookup[];
    extern struct { int w[11]; } gBulletTextureList[];
    int index;
    if (type < 30)
        index = gBulletTypeLookup[type];
    else
        index = 2;
    if (index)
        return &gBulletTextureList[index];
    return 0;
}
