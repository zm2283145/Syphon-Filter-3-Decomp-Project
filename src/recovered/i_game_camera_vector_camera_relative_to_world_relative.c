#include "sf3/recovered.h"

/* SF3 MAIN 0x80031CC0 (508 bytes). iGameCameraVector_CameraRelativeToWorldRelative: SF2 prototype SYPHON.MAP name
 * (0x80030F5C, unique best opcode-shape twin, ratio 1.000). Port of SF2
 * iGameCameraVector_CameraRelativeToWorldRelative (zm2283145/Syphon-Filter-2-Decomp-Project branch claude/sf2-match-
 * main fc8ad8e, src/recovered/sf2_claude_main_r11.c, SF2 0x800311F8, 508 bytes, all opcodes equal) unchanged. converts
 * a camera-relative offset (x right, y up, z forward) to world space: takes the camera yaw (look-at or scripted angle
 * parameter by +0x129A, scalar or vector per +2272), builds the forward vector with EGSGeometry_AngleToVectorYX, the
 * right vector (fwd.z, 0, -fwd.x), scales both by the offset (EGSMathFIXMul) and sums them with the up offset into
 * out. The scaled components are written through int pointers into the vectors (scalar stores), which lets retail
 * schedule each store after the next call's argument loads */
void iGameCameraVector_CameraRelativeToWorldRelative(uint8_t *camera, struct { int32_t x, y, z, w; } *rel, int32_t *out)
{
    struct vec4 { int32_t x, y, z, w; };
    struct vec4 ang;
    struct vec4 right;
    struct vec4 fwd;
    int32_t up;
    uint8_t *mode;

    if (camera[0x129A] == 0) {
        mode = *(uint8_t **)(camera + 164);
        if (!*(int32_t *)(mode + 2272))
            ang.x = *(int32_t *)(mode + 2280);
        else
            ang = *(struct vec4 *)(mode + 2280);
    } else {
        mode = *(uint8_t **)(camera + 164);
        if (!*(int32_t *)(mode + 2272))
            ang.x = *(int32_t *)(mode + 2328);
        else
            ang = *(struct vec4 *)(mode + 2328);
    }
    ang.z = 0;
    ang.x = 0;
    EGSGeometry_AngleToVectorYX(&ang, &fwd);
    right.x = fwd.z;
    right.y = 0;
    right.z = -fwd.x;
    ((int32_t *)&right)[0] = EGSMathFIXMul(right.x, rel->x);
    ((int32_t *)&right)[1] = EGSMathFIXMul(right.y, rel->x);
    ((int32_t *)&right)[2] = EGSMathFIXMul(right.z, rel->x);
    up = rel->y;
    ((int32_t *)&fwd)[0] = EGSMathFIXMul(fwd.x, rel->z);
    ((int32_t *)&fwd)[1] = EGSMathFIXMul(fwd.y, rel->z);
    ((int32_t *)&fwd)[2] = EGSMathFIXMul(fwd.z, rel->z);
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[0] += right.x;
    out[1] += right.y;
    out[2] += right.z;
    out[1] += up;
    out[0] += fwd.x;
    out[1] += fwd.y;
    out[2] += fwd.z;
}
