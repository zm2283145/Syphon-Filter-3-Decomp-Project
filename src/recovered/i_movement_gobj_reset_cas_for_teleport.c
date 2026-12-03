#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_movement_gobj_reset_casfor_teleport.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iMovementGobjResetCASForTeleport(char *gobj)
{
    extern void iMovementGobjResetCAS_PositionAndRotation(char *, char *);
    char *cas = *(char **)(gobj + 12);
    if (cas) {
        cas = *(char **)(cas + 0x158);
        if (cas)
            iMovementGobjResetCAS_PositionAndRotation(gobj, cas);
    }
}
