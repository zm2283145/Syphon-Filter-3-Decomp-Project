#include <stdint.h>
#include <stddef.h>
#include "sf3/scratchpad.h"

/* cameraUpdate (0x80030414; lower-case c, distinct from CameraUpdate at
 * 0x800319F0 - both names are in the SF2 prototype SYPHON.MAP).
 * Runs each camera pass on the scratchpad stack (0x1F8003DC), saving the
 * caller's SP at 0x1F8003FC, as retail does (sf3/scratchpad.h): the stack
 * switch and the call form one asm block. The camera's mode table pointer
 * at +8 holds two callbacks (authored view). */

typedef struct SfCameraModeOps {
    void *unknown_00;
    void (*update_targets)(char *camera);
    void (*update_moves)(char *camera);
} SfCameraModeOps;

extern void iCameraUpdateFrameInfoList(char *camera);
extern void iCameraUpdateMoveInfoList(char *camera);
extern void cameraUpdateModeIndependentMoveInfo(char *camera);

void cameraUpdate(char *camera)
{
    SF_SCRATCHPAD_CALL1(iCameraUpdateFrameInfoList, camera);
    (*(SfCameraModeOps **)(camera + 8))->update_targets(camera);
    SF_SCRATCHPAD_CALL1(iCameraUpdateMoveInfoList, camera);
    (*(SfCameraModeOps **)(camera + 8))->update_moves(camera);
    SF_SCRATCHPAD_CALL1(cameraUpdateModeIndependentMoveInfo, camera);
    SF_LOAD_DELAY_NOP(); /* the epilogue's RA reload follows the SP restore */
}