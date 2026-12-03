#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/collision_gobj_accessors.c, SF2 retail 0x8008F8C0); names from the SF2 SYPHON.MAP. */

void *CollisionGobjGetFaceBelow(uint8_t *gobj)
{
    uint8_t *p = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160);
    void *r = p + 0x138;
    if (*(int32_t *)(p + 0x14C) == 0)
        r = 0;
    return r;
}
