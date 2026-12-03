#include <stdint.h>
#include <stddef.h>

/* Runs each movement pass on the scratchpad stack (0x1F8003DC), saving the
 * caller's SP at 0x1F8003FC, as retail does. Names from the SF2 prototype
 * SYPHON.MAP. */
#define SCRATCHPAD_CALL(call)                                                \
    do {                                                                     \
        __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                          "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at"); \
        call;                                                                \
        __asm__ volatile ("lui $29, 0x1f80\n\tlw $29, 1020($29)");           \
    } while (0)

extern void iMovementUpdateLoop1_0(void);
extern void iMovementUpdateLoop1_001(void);
extern void iMovementUpdateLoop1_01(void);
extern void iMovementUpdateLoop1_1(void);
extern void iMovementUpdateLoop1_2(void);
extern void iMovementUpdateLoop2(void);
extern void iMovementUpdateLoop3_0(void);
extern void iMovementUpdateLoop3_01(void);
extern void iMovementUpdateLoop3_1(void);
extern void iMovementUpdateLoop3_2(void);
extern void iMovementUpdateLoop4(void);
extern void iMovementUpdateLoop5(void);
extern void iMovementUpdateLoop7(void);
extern void iMovementUpdateLoop8(void);
extern void AnimateProcess(int);

void MovementUpdateBeforeDisplay(void)
{
    iMovementUpdateLoop1_0();
    SCRATCHPAD_CALL(iMovementUpdateLoop1_001());
    SCRATCHPAD_CALL(iMovementUpdateLoop1_01());
    AnimateProcess(1);
    SCRATCHPAD_CALL(iMovementUpdateLoop1_1());
    SCRATCHPAD_CALL(iMovementUpdateLoop1_2());
    SCRATCHPAD_CALL(iMovementUpdateLoop2());
    SCRATCHPAD_CALL(iMovementUpdateLoop3_0());
    SCRATCHPAD_CALL(iMovementUpdateLoop3_1());
    iMovementUpdateLoop4();
    iMovementUpdateLoop3_01();
    SCRATCHPAD_CALL(iMovementUpdateLoop3_2());
    SCRATCHPAD_CALL(iMovementUpdateLoop5());
    AnimateProcess(0);
    SCRATCHPAD_CALL(iMovementUpdateLoop7());
    SCRATCHPAD_CALL(iMovementUpdateLoop8());
    __asm__ volatile ("nop"); /* load delay before the RA reload */
}