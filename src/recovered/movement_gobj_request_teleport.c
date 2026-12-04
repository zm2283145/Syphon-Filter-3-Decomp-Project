#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_movement_gobj_request_teleport.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void MovementGobjRequestTeleport(int gobj, int *request)
{
    struct request60 { int w[15]; };
    extern unsigned int mMovementTeleportRequestCount;
    extern struct request60 mMovementTeleportRequestList[];
    unsigned int count = mMovementTeleportRequestCount;
    if (count < 4) {
        request[0] = gobj;
        mMovementTeleportRequestList[count] = *(struct request60 *)request;
        mMovementTeleportRequestCount++;
    }
}
