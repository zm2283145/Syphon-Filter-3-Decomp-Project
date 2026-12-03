#include <stdint.h>
#include <stddef.h>
#include "sf3/scratchpad.h"

/* Runs each movement pass on the scratchpad stack (0x1F8003DC), saving the
 * caller's SP at 0x1F8003FC, as retail does (shared macro pair, sf3/scratchpad.h). Names from the SF2 prototype
 * SYPHON.MAP. */

extern void iMovementUpdateLoop0(void);
extern void iMovementProcessTeleportRequestList(void);
extern void iMovementUpdateLoop0_0(void);
extern void iMovementUpdateLoop0_1(void);
extern void iMovementUpdateLoop0_2(void);

void MovementUpdateAfterDisplay_RightBeforeJoystickAndCamera(void)
{
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop0());
    SF_SCRATCHPAD_CALL(iMovementProcessTeleportRequestList());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop0_0());
    SF_LOAD_DELAY_NOP(); /* assembler-inserted load delay before the RA reload */
}

void MovementUpdateAfterDisplay_RightAfterJoystickAndCamera(void)
{
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop0_1());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop0_2());
    SF_LOAD_DELAY_NOP(); /* assembler-inserted load delay before the RA reload */
}