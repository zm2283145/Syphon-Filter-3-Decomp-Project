#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_joystick_fade_cb.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iJoystickFadeCB(void)
{
    SysStatePop();
    SysHalt(5);
}
