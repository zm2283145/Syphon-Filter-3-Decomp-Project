#include <stdint.h>
#include <stddef.h>

/* Name from the SF2 prototype SYPHON.MAP. The camera keeps one 60-byte frame
 * record per mode (index at +0x134); frames 0/1 live at +0xe68/+0xe6c. */
int iGameCameraGetFrameFromFrameNumber(uint8_t *camera, int frame)
{
    switch (frame) {
    case 0: {
        int offset = *(int *)(camera + 0x134) * 60;
        return *(int *)(camera + offset + 0xe68);
    }
    case 1: {
        int offset = *(int *)(camera + 0x134) * 60;
        return *(int *)(camera + offset + 0xe6c);
    }
    }
    return 0;
}