#include "sf3/recovered.h"

/* FriendlyGobjUpdateAfterCollision: name from the SF2 SYPHON.MAP counterpart (calls iCollisionGobj2HotBoxes then CollisionClearFakeFaces on the scratchpad stack; same size 76). Callee iCollisionGobj2HotBoxes named from the same MAP. Uses the shared SF_SCRATCHPAD_CALL macro pair (sf3/scratchpad.h). Compiled with gcc-2.7.2-psx. */
#include "sf3/scratchpad.h"

/* Clears the gobj's fake collision faces on the scratchpad stack (shared macro pair, sf3/scratchpad.h). */
void FriendlyGobjUpdateAfterCollision(uint8_t *gobj)
{
    extern void iCollisionGobj2HotBoxes(uint8_t *gobj);
    iCollisionGobj2HotBoxes(gobj);
    SF_SCRATCHPAD_CALL(CollisionClearFakeFaces(gobj));
    SF_LOAD_DELAY_NOP(); /* assembler-inserted load delay before the RA reload */
}