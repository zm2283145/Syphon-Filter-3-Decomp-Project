#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_movement_gobj_reset_cas_position_and_rotation.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iMovementGobjResetCAS_PositionAndRotation(int gobj, char *cas)
{
    extern void iMovementGobjResetCAS_Rotation(int, char *);
    *(int *)(cas + 0x40) |= 1;
    iMovementGobjResetCAS_Rotation(gobj, cas);
}
