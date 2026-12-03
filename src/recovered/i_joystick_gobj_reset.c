#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_joystick_gobj_reset.c; names from the SF2 SYPHON.MAP. */

void iJoystickGobjReset(char *joystick)
{
    extern void iJoystickResetRotationInfo(char *, int *);
    iJoystickResetRotationInfo(joystick, 0);
    *(int *)(joystick + 0x234) = 0;
    *(int *)(joystick + 0x238) = 0;
    *(int *)(joystick + 0x23c) = 0;
    *(int *)(joystick + 0x20c) = 0;
    *(short *)(joystick + 0x2c4) = 0;
    *(short *)(joystick + 0x2c6) = 0;
    *(short *)(joystick + 0x2c8) = 0;
    *(short *)(joystick + 0x2cc) = 0;
    *(short *)(joystick + 0x2ce) = 0;
    *(short *)(joystick + 0x2d0) = 0;
    *(short *)(joystick + 0x2d4) = 0;
    *(short *)(joystick + 0x2d6) = 0;
    *(short *)(joystick + 0x2d8) = 0;
    *(unsigned int *)(joystick + 0x18) &= ~2;
    *(unsigned int *)(joystick + 0x18) &= ~4;
}
