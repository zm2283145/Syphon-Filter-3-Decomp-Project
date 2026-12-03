#include <stdint.h>
/* Adapted from SF2 src/recovered/sf2_i_joystick_gobj_prepare_get_behind.c: SF3 player records are 0x594 bytes and the field is at +0xf4. Names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iJoystickGobjPrepareGetBehind(char *gobj)
{
    struct vec4 { int w[4]; };
    extern struct { char *gobj; char pad[0x590]; } gPlayerInfo[];
    extern void iJoystickResetRotationInfo(int, struct vec4 *);
    struct vec4 rotation;
    int info;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        info = *(int *)(*(char **)(gobj + 0x20) + 0xf4);
        rotation = *(struct vec4 *)(*(char **)(gobj + 12) + 0x80);
        iJoystickResetRotationInfo(info, &rotation);
    }
}
