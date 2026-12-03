#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_movement_gobj_set_orientation.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int MovementGobjSetOrientation(uint8_t *movement, int *direction, int roll)
{
    struct vec4 { int x, y, z, w; } angles;
    extern void EGSGeometryFIX_VectorGetAngleFromXZPlane(int *, int *);
    extern void EGSFrameSetOrientation(int, int, int *, int);
    if (!movement)
        return 0;
    if (!*(uint8_t **)(movement + 12)) {
        EGSFrameSetOrientation(*(int *)(*(uint8_t **)(movement + 8) + 12), 0, direction, roll);
    } else {
        angles.y = ratan2(direction[0], direction[2]);
        EGSGeometryFIX_VectorGetAngleFromXZPlane(direction, &angles.x);
        angles.z = roll;
        *(struct vec4 *)(*(uint8_t **)(movement + 12) + 192) = angles;
    }
    return 1;
}
