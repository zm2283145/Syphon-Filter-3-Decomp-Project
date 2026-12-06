#include "sf3/recovered.h"

/* SF3 MAIN 0x80022BCC (348 bytes, jump table at 0x8010B5E0). EGSDeviceControllerVibrate: SF2 prototype SYPHON.MAP name by
 * position (0x800219A4: EGSDeviceControllerRead, iControllerVibrateCB, EGSDeviceControllerVibrate, EGSDeviceUnhang; SF3 has
 * EGSDeviceControllerRead, EGSDeviceControllerUpdateVibration, this routine); the SF2 menu overlays call it as
 * EGSDeviceControllerVibrate(5, 0, 0, 0) == 7 to read the vibration-enabled state, which is exactly the default path here.
 * Own SF3 reconstruction. Commands: 0/1 queue a vibration instruction in the first free of the six mVibInstr slots (type,
 * pad, value - forced to 0/1 for type 0 -, count) when vibration is enabled for the pad; 2 stops the pad's motors and
 * resets the instructions; 3/4 enable/disable vibration for the pad (4 also stops the motors). Pads 0-3 map to send
 * buffer 0, others to 1. Returns 7 when vibration is enabled for the pad, else 6.
 * sf3/recovered.h declares this routine as void with four uint32_t arguments; the definition carries its real return
 * value and argument widths under the same assembler name. */
int32_t sf_controller_vibrate(int32_t cmd, uint16_t port, uint8_t value, uint8_t count) __asm__("EGSDeviceControllerVibrate");

int32_t sf_controller_vibrate(int32_t cmd, uint16_t port, uint8_t value, uint8_t count)
{
    struct vib { int type; int port; int value; int count; };
    extern struct vib mVibInstr[];
    extern uint8_t gControllerSendBuf[2][2];
    extern uint8_t gControllerSendFlag[2];
    extern void iControllerResetVibrationInstructions(void);
    int32_t pad = !(port < 4);
    int32_t i;

    switch (cmd) {
    case 0:
    case 1:
        if (gControllerSendFlag[pad]) {
            for (i = 0; i < 6; i++) {
                if (mVibInstr[i].count == 0) {
                    break;
                }
            }
            if (i < 6) {
                mVibInstr[i].port = pad;
                mVibInstr[i].type = cmd;
                if (cmd == 0) {
                    mVibInstr[i].value = value != 0;
                } else {
                    mVibInstr[i].value = value;
                }
                mVibInstr[i].count = count;
            }
        }
        break;
    case 2:
        gControllerSendBuf[pad][0] = 0;
        gControllerSendBuf[pad][1] = 0;
        iControllerResetVibrationInstructions();
        break;
    case 3:
        gControllerSendFlag[pad] = 1;
        break;
    case 4:
        gControllerSendFlag[pad] = 0;
        gControllerSendBuf[pad][0] = 0;
        gControllerSendBuf[pad][1] = 0;
        iControllerResetVibrationInstructions();
        break;
    }
    return gControllerSendFlag[pad] ? 7 : 6;
}
