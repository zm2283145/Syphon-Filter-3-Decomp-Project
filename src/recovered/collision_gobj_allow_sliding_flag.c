#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/collision_gobj_accessors.c, SF2 retail 0x8008F898); names from the SF2 SYPHON.MAP. */

void CollisionGobjAllowSlidingFlag(uint8_t *gobj, int32_t flag)
{
    uint8_t *p = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160);
    *(uint32_t *)(p + 4) = (*(uint32_t *)(p + 4) & ~2) | ((flag & 1) << 1);
}
