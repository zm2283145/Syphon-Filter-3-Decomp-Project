#include "sf3/recovered.h"

/* SF3 MAIN 0x800228D8 (392 bytes). EGSDeviceControllerPoll: SF2 prototype SYPHON.MAP name (0x80021770; same slot after
 * ReadController in both images, shape ratio 0.939). Own SF3 reconstruction following the SF1 decomp's
 * EGSDeviceControllerPoll (zm2283145 SF1 project, src/recovered/counterpart_matches.c, SF1 0x800D837C): the flat
 * device index port * 4 + k reproduces retail's register/induction-variable choice that the earlier [2][4] struct
 * drafts (main-a) could not. SF3 passes (port != 0) << 4 | slot as the port argument of ReadController (SF1 passes
 * port). A multitap port (buffer type byte 0x80) feeds its four 8-byte slots to ReadController; a plain pad feeds the
 * whole buffer to the first device and clears the other three present bytes. */
int32_t EGSDeviceControllerPoll(void)
{
    typedef struct SfPadDevice {
        uint8_t unknown_00;
        uint8_t present;
        uint8_t unknown_02[58];
    } SfPadDevice;
    extern SfPadDevice gControllerStates[8];
    extern uint8_t gControllerBufSlot[2][34];
    extern void ReadController(void *device, uint8_t *packet, int32_t port);
    int32_t port;
    for (port = 0; port < 2; port++) {
        int32_t p = (port != 0) << 4;
        if (gControllerBufSlot[port][1] == 0x80) {
            ReadController(&gControllerStates[port * 4 + 0], &gControllerBufSlot[port][2], p);
            ReadController(&gControllerStates[port * 4 + 1], &gControllerBufSlot[port][10], p | 1);
            ReadController(&gControllerStates[port * 4 + 2], &gControllerBufSlot[port][18], p | 2);
            ReadController(&gControllerStates[port * 4 + 3], &gControllerBufSlot[port][26], p | 3);
        } else {
            ReadController(&gControllerStates[port * 4 + 0], &gControllerBufSlot[port][0], p);
            gControllerStates[port * 4 + 1].present = 0;
            gControllerStates[port * 4 + 2].present = 0;
            gControllerStates[port * 4 + 3].present = 0;
        }
    }
    return 0;
}
