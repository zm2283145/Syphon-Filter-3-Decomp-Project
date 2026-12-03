#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/collision_init.c, SF2 retail 0x800B5BB4); names from the SF2 SYPHON.MAP. */

void iCollisionGetIntersectSphere2Face(uint8_t *info)
{
    extern void iCollisionGetIntersectSphere2FacePlane(uint8_t *info);
    extern int32_t iCollisionIsIntersectPoint2CoplanarFace(uint8_t *point, SfAddress face, SfAddress normal);
    extern void iCollisionCalculateRelocation(uint8_t *info);
    uint32_t flags;
    iCollisionGetIntersectSphere2FacePlane(info);
    if (*(uint32_t *)(info + 0x38) & 8) {
        flags = (*(uint32_t *)(info + 0x38) & ~8) | ((iCollisionIsIntersectPoint2CoplanarFace(info + 0x44, *(SfAddress *)(info + 0x24), *(SfAddress *)(info + 0x30)) & 1) << 3);
        *(uint32_t *)(info + 0x38) = flags;
        if (flags & 8) {
            iCollisionCalculateRelocation(info);
        }
    }
}
