#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_movement_gobj_set_orientation_xz.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void MovementGobjSetOrientationXZ(int gobj, int *direction)
{
    extern void MovementGobjSetOrientation(int, int *);
    int xz[3];
    xz[0] = direction[0];
    xz[1] = 0;
    xz[2] = direction[2];
    MovementGobjSetOrientation(gobj, xz);
}
