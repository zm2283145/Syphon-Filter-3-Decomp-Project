#include <stdint.h>
/* Adapted from SF2 src/recovered/sf2_joystick_gobj_prepare_teleport.c: SF3 player records are 0x594 bytes and the field is at +0xf4. Names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickGobjPrepareTeleport(char *gobj)
{
    extern struct { char *gobj; char pad[0x590]; } gPlayerInfo[];
    extern void JoystickCameraRequestCutToBehind(char *);
    extern void iJoystickGobjReset(int);
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        JoystickCameraRequestCutToBehind(gobj);
        iJoystickGobjReset(*(int *)(*(char **)(gobj + 0x20) + 0xf4));
    }
}
