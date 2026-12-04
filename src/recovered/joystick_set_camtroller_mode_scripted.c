#include <stdint.h>
#include <stddef.h>

/* Same shape as the SF2-derived camtroller mode setters; mode 18. */
void JoystickSetCamtrollerModeScripted(int joystick, unsigned char enable, int first, int second, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 18, -1, enable ? first : 0, enable ? second : 0, 0, 0, 0, enable, arg);
}