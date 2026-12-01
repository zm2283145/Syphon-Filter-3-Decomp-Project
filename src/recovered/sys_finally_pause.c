#include "sf3/recovered.h"

extern SfAddress sf3_joystick_actor_0;

void iSysFinallyPause(void)
{
    InterfaceForceOff(0, 0);
    if (sf3_pause_camera.flags & 0x10) {
        EGSDisplayInfraredOff(gCameraArray);
        sf3_pause_camera.flags |= 0x100;
    }
    if (gMultiPlayerFlag) {
        SfCameraFlagsView *camera = (SfCameraFlagsView *)(uintptr_t)*
            (SfAddress *)(uintptr_t)sf3_pause_title_display;
        camera->flags &= 0xfffe;
    } else {
        uint16_t flags = sf3_pause_second_camera.flags;
        if (flags & 1)
            sf3_pause_second_camera.flags = (flags | 0x400) & 0xfffe;
    }
    if (!gMultiPlayerFlag)
        sf3_pause_object_mode(sf3_joystick_actor_0, 0);
    SysStatePop();
}
