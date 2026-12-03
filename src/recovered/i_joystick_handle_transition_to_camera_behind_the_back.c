#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_joystick_handle_transition_to_camera_behind_the_back.c with SF3 field offsets/constants (220->244, 224->248); names from the SF2 SYPHON.MAP. */

void iJoystickHandleTransitionToCameraBehindTheBack(uint8_t *joy)
{
    struct vec4 { int x, y, z, w; } v;
    uint8_t *cam = *(uint8_t **)(*(uint8_t **)(joy + 32) + 244);
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(joy + 32) + 248);
    if (*(int *)(cam + 588) != 5) {
        *(int *)(cam + 24) &= ~4;
        return;
    }
    if (*(int *)(cam + 584) == 1 && cam[529] != 1 && *(unsigned int *)(cam + 492) < 2 && !info[4762]) {
        *(int *)(cam + 24) |= 4;
        v = *(struct vec4 *)(*(uint8_t **)(joy + 12) + 128);
        *(short *)(cam + 732) = v.y;
    }
}
