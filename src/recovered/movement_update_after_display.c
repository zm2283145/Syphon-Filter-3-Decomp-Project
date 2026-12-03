#include <stdint.h>
#include <stddef.h>

/* Runs each movement pass on the scratchpad stack (0x1F8003DC), saving the
 * caller's SP at 0x1F8003FC, as retail does. Names from the SF2 prototype
 * SYPHON.MAP. */
#define SCRATCHPAD_CALL(fn)                                                  \
    do {                                                                     \
        __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                          "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at"); \
        fn();                                                                \
        __asm__ volatile ("lui $29, 0x1f80\n\tlw $29, 1020($29)");           \
    } while (0)

extern void iMovementUpdateLoop0(void);
extern void iMovementProcessTeleportRequestList(void);
extern void iMovementUpdateLoop0_0(void);
extern void iMovementUpdateLoop0_1(void);
extern void iMovementUpdateLoop0_2(void);

void MovementUpdateAfterDisplay_RightBeforeJoystickAndCamera(void)
{
    SCRATCHPAD_CALL(iMovementUpdateLoop0);
    SCRATCHPAD_CALL(iMovementProcessTeleportRequestList);
    SCRATCHPAD_CALL(iMovementUpdateLoop0_0);
    __asm__ volatile ("nop"); /* load delay before the RA reload */
}

void MovementUpdateAfterDisplay_RightAfterJoystickAndCamera(void)
{
    SCRATCHPAD_CALL(iMovementUpdateLoop0_1);
    SCRATCHPAD_CALL(iMovementUpdateLoop0_2);
    __asm__ volatile ("nop"); /* load delay before the RA reload */
}