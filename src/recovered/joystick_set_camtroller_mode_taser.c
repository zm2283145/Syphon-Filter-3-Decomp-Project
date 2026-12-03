#include <stdint.h>
#include <stddef.h>

/* Same shape as the SF2-derived camtroller mode setters; mode 7. */
void JoystickSetCamtrollerModeTaser(int joystick, unsigned char enable, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 7, -1, enable ? target : 0, enable ? joystick : 0, 0, 0, 0, enable, arg);
}