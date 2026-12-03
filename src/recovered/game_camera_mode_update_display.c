#include <stdint.h>
#include <stddef.h>
#include "sf3/scratchpad.h"

/* Runs the display update on the scratchpad stack (0x1F8003DC), saving the
 * caller's SP at 0x1F8003FC, as retail does (sf3/scratchpad.h): the stack switch and the call
 * form one asm block. Names from the SF2 prototype SYPHON.MAP; the camera's
 * mode table pointer at +8 holds two callbacks (authored view). */

extern void iGameCameraModeUpdateDisplay_ScratchPad(char *camera);

int iGameCameraModeUpdateDisplay(char *camera)
{
    SF_SCRATCHPAD_CALL1(iGameCameraModeUpdateDisplay_ScratchPad, camera);
    return 1;
}