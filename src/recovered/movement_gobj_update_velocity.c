#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_movement_gobj_update_velocity.c; names from the SF2 SYPHON.MAP. */

void MovementGobjUpdateVelocity(char *gobj, unsigned char a, unsigned char b)
{
    extern void iMovementGobjUpdateVelocity(char *, int, int);
    iMovementGobjUpdateVelocity(gobj, a, b);
    if (!a || !*(int *)(*(char **)(gobj + 12) + 0x160) || (*(unsigned char *)(*(char **)(gobj + 8) + 10) & 2))
        iMovementGobjUpdateMovement(gobj, a, b);
}
