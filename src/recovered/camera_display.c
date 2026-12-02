#include "sf3/recovered.h"

int32_t CameraDisplay(const SfCameraDisplayView *camera, uint32_t enabled)
{
    int32_t result = 1;
    SfCameraDisplayPacketView *display;
    if (camera == 0 ||
        (display = (SfCameraDisplayPacketView *)(uintptr_t)camera->display) == 0)
        result = 0;
    else {
        uint16_t flags;
        if ((uint8_t)enabled == 1)
            flags = (uint16_t)(display->flags | 1u);
        else
            flags = (uint16_t)(display->flags & 0xfffeu);
        display->flags = flags;
    }
    return result;
}
