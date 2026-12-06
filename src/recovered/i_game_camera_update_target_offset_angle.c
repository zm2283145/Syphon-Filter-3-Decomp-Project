#include "sf3/recovered.h"

/* SF3 MAIN 0x80033ADC (748 bytes). iGameCameraUpdateTargetOffsetAngle: SF2 prototype SYPHON.MAP name (0x80032C18,
 * unique best opcode-shape twin, ratio 1.000). Port of SF2 iGameCameraUpdateTargetOffsetAngle (zm2283145/Syphon-
 * Filter-2-Decomp-Project branch claude/sf2-match-main fc8ad8e, src/recovered/sf2_claude_main_r11.c, SF2 0x80032FBC,
 * 748 bytes, all opcodes equal) unchanged apart from the default-vector data symbol (SF3 D_8010C114). angle-offset
 * camtroller target: unless the camera is locked (+308), takes the current mode's default pitch angle and, for a
 * tracked gobj with flag 0x400 (not riding a vehicle of type 1), turns it by the XZ-plane angle of the vector from the
 * camera frame to the target point - aligned along the gobj's wall plane when the gobj is near its ledge height (+262
 * > +266 - 70 and plane y in 2896..3547), or zeroed when the gobj has flag 0x40000; then sets the target angle, an up
 * vector (1, 0, 0) and the mode's target slot (+2592) through CameraSetTarget */
void iGameCameraUpdateTargetOffsetAngle(uint8_t *cam)
{
    struct v4 { int32_t x, y, z, w; };
    struct plane { struct v4 n, p; };
    extern struct v4 D_8010C114;
    struct v4 ang;
    struct v4 up;
    struct v4 dir;
    struct v4 pos;
    struct v4 tpos;
    struct plane pl;
    int32_t roll;
    int32_t angle;
    int32_t top;
    uint8_t *st;
    uint8_t *gobj;
    uint8_t *g;
    uint8_t *frame;
    uint8_t *p;

    st = *(uint8_t **)(cam + 220);
    if (*(int32_t *)(cam + 308) == 0 && st != 0) {
        gobj = *(uint8_t **)(st + 12);
        GameCameraCurrentModeGetDefaultPitchAngle(cam, &ang);
        if (gobj != 0 && (*(int32_t *)(gobj + 260) & 0x400)) {
            dir = D_8010C114;
            g = *(uint8_t **)(st + 12);
            if ((*(int32_t *)(g + 260) & 0x400) && ((p = *(uint8_t **)(g + 352)) == 0 || *p != 1)) {
                frame = **(uint8_t ***)cam;
                pos.x = *(int32_t *)(frame + 20);
                pos.y = *(int32_t *)(frame + 24);
                pos.z = *(int32_t *)(frame + 28);
                pos.y = -pos.y;
                tpos = *(struct v4 *)(*(uint8_t **)(cam + 156) + 4);
                dir.x = tpos.x - pos.x;
                dir.y = tpos.y - pos.y;
                dir.z = tpos.z - pos.z;
                top = *(int16_t *)(gobj + 266);
                pl = *(struct plane *)(*(uint8_t **)(gobj + 344) + 120);
                if (*(int16_t *)(gobj + 262) > top - 70 && (uint32_t)(pl.p.y - 2896) < 652) {
                    GameCameraGetTargetOrientation(cam, &dir, &roll);
                    EGSGeometry_VectorAlignAlongPlane(&dir, &pl.p, &dir);
                } else if (*(int32_t *)(*(uint8_t **)(st + 12) + 340) & 0x40000) {
                    dir.x = 0;
                    dir.y = 0;
                    dir.z = 0;
                }
            }
            if (dir.x != 0 || dir.y != 0 || dir.z != 0) {
                EGSGeometryINT_VectorGetAngleFromXZPlane(&dir, &angle);
                ang.x += angle;
            } else
                ang.x += 0;
        }
        up.x = 1;
        up.y = 0;
        up.z = 0;
        *(struct v4 *)(cam + 176) = ang;
        *(struct v4 *)(cam + 196) = up;
        cam[212] = 0;
        CameraSetTarget(*(uint8_t **)(cam + 164) + 2592, cam + 168);
    }
}
