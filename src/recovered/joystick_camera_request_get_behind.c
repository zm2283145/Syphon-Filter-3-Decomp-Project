#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_joystick_camera_request_get_behind.c with SF3 field offsets/constants (224->248); names from the SF2 SYPHON.MAP. */

void JoystickCameraRequestGetBehind(uint8_t *joy)
{
    struct vec4 { int x, y, z, w; };
    extern struct vec4 sf_get_behind_offset_8010a410;
    extern void CameraSetTarget(uint8_t *, uint8_t *);
    extern void iJoystickGobjPrepareGetBehind(uint8_t *);
    struct vec4 pos;
    struct vec4 offset = sf_get_behind_offset_8010a410;
    pos = *(struct vec4 *)(*(uint8_t **)(joy + 12) + 128);
    *(struct vec4 *)(*(uint8_t **)(*(uint8_t **)(joy + 32) + 248) + 176) = pos;
    *(struct vec4 *)(*(uint8_t **)(*(uint8_t **)(joy + 32) + 248) + 196) = offset;
    (*(uint8_t **)(*(uint8_t **)(joy + 32) + 248))[212] = 1;
    {
        uint8_t *info = *(uint8_t **)(*(uint8_t **)(joy + 32) + 248);
        CameraSetTarget(*(uint8_t **)(info + 164) + 2268, info + 168);
    }
    iJoystickGobjPrepareGetBehind(joy);
}
