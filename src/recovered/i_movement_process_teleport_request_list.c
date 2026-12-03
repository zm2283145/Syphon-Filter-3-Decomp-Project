#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_movement_process_teleport_request_list.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iMovementProcessTeleportRequestList(void)
{
    struct request { int gobj; char pad[56]; };
    extern int mMovementTeleportRequestCount;
    extern struct request mMovementTeleportRequestList[];
    extern void MovementGobjTeleport(int, struct request *);
    int i;
    for (i = 0; i < mMovementTeleportRequestCount; i++)
        MovementGobjTeleport(mMovementTeleportRequestList[i].gobj, &mMovementTeleportRequestList[i]);
    mMovementTeleportRequestCount = 0;
}
