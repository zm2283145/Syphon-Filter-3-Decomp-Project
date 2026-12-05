/* EGSDisplayGetAnimSector: name by position from the SF2 prototype SYPHON.MAP (between
 * EGSDisplayGetHMDSector and HMDInitOT, as in SF3). The SF3 body differs from the SF2 one:
 * it only reports whether the HMD's sector exists and has a nonzero first word. */
#include <stdint.h>

extern uint32_t *EGSDisplayGetHMDSector(const uint8_t *display, const uint8_t *hmd);

int32_t EGSDisplayGetAnimSector(const uint8_t *display, const uint8_t *hmd)
{
    uint32_t *sector = EGSDisplayGetHMDSector(display, hmd);

    if (sector != 0 && *sector != 0)
        return 1;
    return 0;
}
