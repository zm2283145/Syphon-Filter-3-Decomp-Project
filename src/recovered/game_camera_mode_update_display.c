#include <stdint.h>
#include <stddef.h>

/* Runs the display update on the scratchpad stack (0x1F8003DC), saving the
 * caller's SP at 0x1F8003FC, as retail does: the stack switch and the call
 * form one asm block. Names from the SF2 prototype SYPHON.MAP; the camera's
 * mode table pointer at +8 holds two callbacks (authored view). */
#define SCRATCHPAD_CALL1(fn, arg)                                            \
    __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                      "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at\n\t" \
                      "move $4, %0\n\tjal " #fn "\n\t"                \
                      "lui $29, 0x1f80\n\tlw $29, 1020($29)"                 \
                      : : "r" (arg)                                          \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",     \
                        "$25", "$31", "memory")

extern void iGameCameraModeUpdateDisplay_ScratchPad(char *camera);

int iGameCameraModeUpdateDisplay(char *camera)
{
    SCRATCHPAD_CALL1(iGameCameraModeUpdateDisplay_ScratchPad, camera);
    return 1;
}