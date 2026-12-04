#include <stdint.h>
#include <stddef.h>
#include "sf3/scratchpad.h"

/* Runs work on the scratchpad stack (0x1F8003DC), saving the caller's SP at
 * 0x1F8003FC, as retail does (shared macro pair, sf3/scratchpad.h). Names from the SF2 prototype SYPHON.MAP. */

void iMovementUpdateLoop4(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateCollisionLowestFrame(char *);
    extern void FriendlyGobjUpdateAfterCollision(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(movement + 0x160)) {
            SF_SCRATCHPAD_CALL(iMovementGobjUpdateCollisionLowestFrame(gobj));
            FriendlyGobjUpdateAfterCollision(gobj);
        }
        gobj = next;
    }
}