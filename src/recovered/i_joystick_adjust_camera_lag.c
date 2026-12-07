#include <stdint.h>

/* iJoystickAdjustCameraLag: SF2 prototype SYPHON.MAP name (same 1044-byte routine shape, SF2
 * similarity 1.000; fresh C, no SF1/SF2 source). Drops the scripted-lag bit 2 when the player
 * steers, then (while the follow state is below 2) either tightens the camera follow - max
 * acceleration, springiness and the three CameraSetMoveValue axis moves - when the lag bit or
 * object flag 0x24 is set, or applies the 0x733 side springiness for lag mode 1. Field names are
 * guesses. Each branch assigns whole vectors/mode records, matching the per-arm stores. */
#define OBJ_FLAG(g, n) ({ uint32_t f_ = *(uint32_t *)((g) + 0x10); uint32_t *b_ = (uint32_t *)f_; int32_t i_ = (n); int32_t x_; if (f_ & 3) { i_ = (f_ & 3) * 8 + (n); b_ = (uint32_t *)(f_ & ~3); } x_ = i_ >> 5; i_ &= 0x1F; { uint32_t m_ = 1 << i_; b_[x_] & m_; } })

typedef struct { int32_t vx, vy, vz, pad; } SfLagVec;
typedef struct { int32_t enable, one, zero, pad; } SfLagMode;
typedef struct {
    uint8_t pad_0[0xA4];
    uint8_t *target;
    uint8_t move[8];
    SfLagVec value;
    uint8_t pad_c0[4];
    SfLagMode mode;
    uint8_t done;
} SfLagCam;
typedef struct {
    uint8_t pad_0[0x18];
    uint32_t flags;
    uint8_t pad_1c[0x1D8 - 0x1C];
    uint32_t state;
    uint8_t pad_1dc[4];
    int32_t want;
    int32_t have;
    uint8_t pad_1e8[4];
    int32_t mode;
    uint8_t pad_1f0[0x211 - 0x1F0];
    uint8_t lag;
} SfLagJoy;

extern SfLagVec sf_joystick_climb_dir_default_8010a3d0;
extern uint8_t iJoystickIsThereAnyDirectionalInput(uint8_t *gobj);
extern void CameraSetMoveValue(uint8_t *from, uint8_t *to, int32_t speed, uint8_t *move);
extern void gameCameraSetFollowMaxAcceleration(SfLagCam *cam, SfLagVec *a, SfLagVec *b, SfLagVec *mask, int32_t flag);
extern void gameCameraSetFollowSpringiness(SfLagCam *cam, SfLagVec *a, int32_t b, SfLagVec *c, SfLagVec *mask, int32_t flag);

void iJoystickAdjustCameraLag(uint8_t *gobj)
{
    uint8_t *ctl = *(uint8_t **)(gobj + 0x20);
    SfLagJoy *joy = *(SfLagJoy **)(ctl + 0xF4);
    SfLagCam *cam = *(SfLagCam **)(ctl + 0xF8);
    SfLagVec accel;
    SfLagVec accelMask;
    SfLagVec spring;
    SfLagVec springMask;
    SfLagMode mode;
    SfLagVec value;
    SfLagVec value2;

    if (joy->mode == 3)
        joy->flags |= 2;
    if ((joy->flags & 2) &&
        (iJoystickIsThereAnyDirectionalInput(gobj) || joy->have != joy->want ||
         (uint32_t)((*(uint8_t **)(gobj + 0x10))[0xC] - 1) >= 2))
        joy->flags &= ~2;
    if (joy->state < 2) {
        accelMask = sf_joystick_climb_dir_default_8010a3d0;
        springMask = sf_joystick_climb_dir_default_8010a3d0;
        if ((joy->flags & 2) || OBJ_FLAG(gobj, 0x24)) {
            accel.vx = -1;
            accel.vy = -1;
            accel.vz = -1;
            accelMask.vx = 1;
            accelMask.vy = 1;
            accelMask.vz = 1;
            if (joy->flags & 2) {
                spring.vx = 0x600;
                spring.vy = 0x600;
                spring.vz = 0x600;
            } else {
                spring.vx = 0x8CC;
                spring.vy = 0x8CC;
                spring.vz = 0x8CC;
            }
            springMask.vx = 1;
            springMask.vy = 1;
            springMask.vz = 1;
            if (joy->flags & 2) {
                mode.enable = 1;
                mode.one = 1;
                mode.zero = 0;
            } else {
                mode.enable = 0;
                mode.one = 1;
                mode.zero = 0;
            }
            value.vx = 0x18E000;
            value.vy = 0x18E000;
            value.vz = 0;
            cam->value = value;
            cam->mode = mode;
            cam->done = 0;
            CameraSetMoveValue(cam->target + 0x9B8, cam->target + 0x9E8, *(int32_t *)(cam->target + 0x8E0), cam->move);
            value.vx = -1;
            value.vy = -1;
            value.vz = 0;
            cam->value = value;
            cam->mode = mode;
            cam->done = 0;
            CameraSetMoveValue(cam->target + 0x9C8, cam->target + 0x9F8, *(int32_t *)(cam->target + 0x8E0), cam->move);
            value2.vx = 0x1000;
            value2.vy = 0x1000;
            value2.vz = 0;
            cam->value = value2;
            cam->mode = mode;
            cam->done = 0;
            CameraSetMoveValue(cam->target + 0x9D8, cam->target + 0xA08, *(int32_t *)(cam->target + 0x8E0), cam->move);
        } else if (joy->lag == 1) {
            spring.vx = 0x733;
            spring.vy = 0;
            spring.vz = 0x733;
            springMask.vx = 1;
            springMask.vy = 0;
            springMask.vz = 1;
        }
        if (accelMask.vx || accelMask.vy || accelMask.vz)
            gameCameraSetFollowMaxAcceleration(cam, &accel, &accel, &accelMask, 0);
        if (springMask.vx || springMask.vy || springMask.vz)
            gameCameraSetFollowSpringiness(cam, &spring, 0, &spring, &springMask, 0);
    }
}
