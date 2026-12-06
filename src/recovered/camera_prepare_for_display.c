#include "sf3/recovered.h"

/* CameraPrepareForDisplay: SYPHON.MAP prototype name (opcode shape 1.000; SF1 counterpart sub_8001AF64, prototype
 * CameraUpdateBeforeDisplay, matched on claude/sf1-match-main d8fe596; its C form ported by claude match-main round
 * 10). Saves the display frame matrix and the projection of both cameras (gCameraList, gp) into
 * gCameraOriginalMatrices / gCameraOriginalProjections, then rescales each active camera with iCameraScale. The camera
 * list is read as 32-bit addresses as in the SF1 form; with typed pointers gcc strength-reduces the projection store,
 * which retail does not. */

void CameraPrepareForDisplay(void)
{
    extern uint32_t gCameraList[2];
    extern uint32_t gCameraOriginalMatrices[16];
    extern int32_t gCameraOriginalProjections[2];
    extern void iCameraScale(uint32_t *camera);
    int32_t i;
    SfFrame *frame;

    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0) {
            frame = **(SfFrame ***)gCameraList[i];
            EGSFrameGetMatrix(frame, 0, (SfMatrixView32 *)&gCameraOriginalMatrices[i * 8]);
            gCameraOriginalProjections[i] = *(uint16_t *)(*(uint8_t **)gCameraList[i] + 4);
        }
    }
    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0)
            iCameraScale((uint32_t *)gCameraList[i]);
    }
}
