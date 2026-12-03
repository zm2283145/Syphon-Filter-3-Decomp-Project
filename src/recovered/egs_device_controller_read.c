/* EGSDeviceControllerRead: name by position from the SF2 prototype SYPHON.MAP (follows ReadController and
 * EGSDeviceControllerPoll); the 60-byte controller record table name is a GUESS. */
#include <stdint.h>
typedef struct { uint8_t data[60]; } ControllerState;
extern ControllerState gControllerStates[];

int32_t EGSDeviceControllerRead(ControllerState **out, uint32_t port)
{
    if (port >= 8) {
        return 1;
    }
    *out = &gControllerStates[port];
    return 0;
}
