#include <stdint.h>

/* SF2 SYPHON.MAP names the callback. sf3_first_camera_flags is a local
 * linker name for the halfword six bytes into gCameraArray[0]. */
extern volatile uint8_t gStallFaded;
extern uint8_t gCameraArray[8];
extern volatile uint16_t sf3_first_camera_flags;
extern void EGSDisplayInfraredOff(uint8_t *display);

void StallFadeCallback(void)
{
    gStallFaded = 1;
    if (sf3_first_camera_flags & 0x10) {
        EGSDisplayInfraredOff(gCameraArray);
        sf3_first_camera_flags |= 0x100;
    }
}
