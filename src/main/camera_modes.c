/* SF3 unit: game_camera_get_direction_to_target | GameCameraGetDirectionToTarget */
#include "sf2/recovered.h"

void GameCameraGetDirectionToTarget(uint8_t *camera, int32_t *direction)
{
    extern void GameCameraGetTargetPosition(uint8_t *camera, int32_t *position);
    int32_t from[4];
    int32_t to[4];

    *(SfOffset4 *)from = *(SfOffset4 *)(*(uint8_t **)(camera + 156) + 144);
    from[0] += *(int32_t *)(camera + 0x129c);
    from[1] += *(int32_t *)(camera + 0x12a0);
    from[2] += *(int32_t *)(camera + 0x12a4);
    if (!camera[0x129a] && (*(int32_t *)(camera + 308) != 6 || !camera[312])) {
        GameCameraGetTargetPosition(camera, to);
    } else {
        *(SfOffset4 *)to = *(SfOffset4 *)(*(uint8_t **)(camera + 156) + 4);
        to[0] += *(int32_t *)(camera + 0x129c);
        to[1] += *(int32_t *)(camera + 0x12a0);
        to[2] += *(int32_t *)(camera + 0x12a4);
    }
    direction[0] = from[0] - to[0];
    direction[1] = from[1] - to[1];
    direction[2] = from[2] - to[2];
}


/* SF3 unit: i_game_camera_keep_target_in_view | iGameCameraKeepTargetInView */
/* iGameCameraKeepTargetInView (SF3 US 0x80033F30, 1800 bytes).
 * Smooths the camera base angles toward the settings start angles, then clamps the requested rotation's pitch (y)
 * and yaw (x) deltas to the per-mode limits (multiplayer split-screen shifts, scope/target-lock cases).
 * Name: SF2 iGameCameraKeepTargetInView (SF2 retail 0x80033410, also 1800 bytes; SF2 prototype MAP name); the SF2
 * source is heavily forced (register hints/asm) and was used for the logic only.
 * Fresh SF3 C (claude match-main round 19). FORCED MATCH (1 construct, marked FORCED below and listed in the manifest
 * row's forced_match): the 16-byte tagged-vector copy into the two-word limits array. No register hints, asm
 * statements, volatile or extra flags.
 * Notes: KtTargetLocked returns uint8_t (the result copy survives as retail's 'move v0,a2'); one variable 'range'
 * holds the pitch limit and then the yaw maximum.
 */#include <stdint.h>

typedef struct SfKtVec { int32_t x, y, z, pad; } SfKtVec;

extern uint8_t gMultiPlayerFlag;

#define PTR(p, n) (*(uint8_t **)((p) + (n)))
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define HALF(p, n) (*(int16_t *)((p) + (n)))
#define VEC(p, n) (*(SfKtVec *)((p) + (n)))

static inline int32_t KtBit(uint32_t *bits, int32_t idx)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        idx += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = idx >> 5;
    mask = 1u << (idx & 0x1f);
    return (bits[word] & mask) != 0;
}

static inline uint8_t KtTargetLocked(uint8_t *camera)
{
    uint8_t *actor = PTR(camera, 220);
    uint8_t *status, *other;
    int32_t locked = 0;

    if (actor) {
        status = PTR(actor, 20);
        if (status && HALF(status, 0) >= 0 && (WORD(status, 0) & 0x20000)) {
            if (PTR(actor, 16) && KtBit((uint32_t *)PTR(actor, 16), 1)) {
                other = PTR(camera, 224);
                if (other && (other[38] == 2 || gMultiPlayerFlag) && !(WORD(PTR(other, 20), 0) & 0x400000))
                    locked = 1;
            }
        }
    }
    return locked;
}

void iGameCameraKeepTargetInView(uint8_t *camera, SfKtVec *rotation)
{
    SfKtVec base, delta, result, start, smooth;
    int32_t limits[2];
    uint8_t *settings;
    int32_t mode, range, minimum;
    int32_t upperShift, lowerShift, verticalShift;

    result = *rotation;
    upperShift = 0;
    lowerShift = 0;
    verticalShift = 0;
    if (gMultiPlayerFlag) {
        uint8_t *layout = PTR(PTR(camera, 0), 12);

        if (HALF(layout, 4) > HALF(layout, 6)) {
            upperShift = 5;
            lowerShift = 1;
        } else {
            verticalShift = 1;
        }
    }
    settings = PTR(camera, 164);
    if (WORD(settings, 2272) == 0)
        base.x = WORD(settings, 2328);
    else
        base = VEC(settings, 2328);
    settings = PTR(camera, 164);
    if (WORD(settings, 2272) == 0)
        start.x = WORD(settings, 2280);
    else
        start = VEC(settings, 2280);
    smooth.x = base.x - start.x;
    smooth.y = base.y - start.y;
    smooth.z = base.z - start.z;
    smooth.x /= 256;
    smooth.y /= 256;
    smooth.z /= 256;
    base.x = start.x + smooth.x;
    base.y = start.y + smooth.y;
    base.z = start.z + smooth.z;
    delta.x = (result.x - base.x) & 0xfff;
    if (delta.x > 2048)
        delta.x -= 4096;
    delta.y = (result.y - base.y) & 0xfff;
    if (delta.y > 2048)
        delta.y -= 4096;
    delta.z = (result.z - base.z) & 0xfff;
    if (delta.z > 2048)
        delta.z -= 4096;
    settings = PTR(camera, 164);
    if (WORD(settings, 4) == 0)
        limits[0] = WORD(settings, 60);
    else
        /* FORCED: write through a mismatched type - retail copies the whole 16-byte tagged vector into the 8-byte
         * limits array at sp+80, overrunning past the 88-byte frame into the caller's argument area (sp+88..95);
         * a real 16-byte local changes the frame. */
        *(SfKtVec *)limits = VEC(settings, 60);

    mode = WORD(camera, 308);
    if (mode == 17)
        range = 0;
    else if (mode == 15)
        range = limits[0] * 7 / 50;
    else if (mode == 3 || mode == 7) {
        if (KtTargetLocked(camera))
            range = 0;
        else
            range = limits[0] * 3 / 8;
    } else if (mode == 6 && !camera[4762] && !camera[312])
        range = limits[0] / 4;
    else
        range = 0;
    range >>= verticalShift;
    if (delta.y >= range)
        result.y = base.y + (delta.y - range);
    else if (delta.y <= -range)
        result.y = base.y + (delta.y + range);
    else
        result.y = base.y;

    mode = WORD(camera, 308);
    if (mode == 17 || mode == 15) {
        range = 0;
        minimum = 0;
    } else if (mode == 7) {
        range = limits[0] / 4;
        minimum = -limits[0] / 4;
    } else if (mode == 6) {
        if (camera[4762] || camera[312]) {
            range = 0;
            minimum = 0;
        } else {
            range = limits[0] / 8;
            minimum = -limits[0] / 8;
        }
    } else if (mode == 3) {
        int32_t locked = KtTargetLocked(camera);

        if (locked) {
            range = 0;
            minimum = 0;
        } else {
            settings = PTR(camera, 164);
            if (WORD(settings, 2596) == 0)
                smooth.x = WORD(settings, 2652);
            else
                smooth = VEC(settings, 2652);
            range = limits[0] / 4;
            minimum = -limits[0] / 4;
            if (minimum < delta.x && base.x < smooth.x)
                range = minimum;
        }
    } else if (mode == 13) {
        range = 0;
        minimum = 0;
    } else {
        range = limits[0] / 4;
        minimum = -limits[0] / 4;
    }
    range >>= lowerShift;
    minimum >>= upperShift;
    if (delta.x >= range)
        result.x = base.x + (delta.x - range);
    else if (delta.x <= minimum)
        result.x = base.x + (delta.x - minimum);
    else
        result.x = base.x;
    *rotation = result;
}
/* SF3 unit: i_game_camera_update_target_circle_angle | iGameCameraUpdateTargetCircleAngle */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80034638 (1096 bytes). iGameCameraUpdateTargetCircleAngle: SF2 prototype SYPHON.MAP name (0x80033724,
 * unique best opcode-shape twin, ratio 1.000). Port of SF2 iGameCameraUpdateTargetCircleAngle (zm2283145/Syphon-
 * Filter-2-Decomp-Project branch claude/sf2-match-main 590e70b, src/recovered/sf2_claude_main_r12.c, SF2 0x80033B18,
 * 1096 bytes, all opcodes equal) unchanged apart from symbol names (default vector D_8010C114; helper sf_func_80033F30
 * = SF2 func_80033410). circle camtroller target angle: with a watch gobj, mode 0 takes the scripted angle parameter
 * (+2328, scalar or vector per +2272) with the circle offset (+2604) as yaw and up (1, 1, 0); when lead and watch are
 * the same object, converts its rotation matrix (odd elements negated for the y-down frame) to angles plus the circle
 * offset, up (1, 1, 1); otherwise aims along the direction to the target (ratan2 yaw, XZ-plane pitch) through
 * sf_func_80033F30, up (1, 1, 0). Without a watch gobj, mode slots of kind 4 (camera +3684 + mode * 60) take the lead
 * matrix angles and kind 7 the scripted angle raised by 34 with the circle offset; other kinds leave the target
 * unchanged. Sets the target angle, up vector and the mode's circle slot (+2268) through CameraSetTarget. The mode-
 * slot kind is read as an array member of the camera block, which gives retail's address operand order */
void iGameCameraUpdateTargetCircleAngle(uint8_t *cam)
{
    struct v4 { int32_t x, y, z, w; };
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;
    extern struct v4 D_8010C114;
    extern void EGSGeometry_RotationMatrixToAngleYXZ(Mat *m, struct v4 *a);
    typedef struct { int32_t kind; int32_t pad[14]; } CamSlot;
    typedef struct { uint8_t pad[3684]; CamSlot slots[8]; } CamBlock;
    struct v4 dir;
    struct v4 ang = D_8010C114;
    struct v4 up = D_8010C114;
    struct v4 off;
    Mat m;
    struct v4 off2;
    Mat m2;
    uint8_t *mode;
    uint8_t *lead = *(uint8_t **)(*(uint8_t **)(cam + 156) + 0);
    uint8_t *watch = *(uint8_t **)(*(uint8_t **)(cam + 156) + 140);
    int32_t kind;

    if (watch != 0) {
        if (*(int32_t *)(cam + 308) == 0) {
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2272))
                ang.x = *(int32_t *)(mode + 2328);
            else
                ang = *(struct v4 *)(mode + 2328);
            up.x = 1;
            up.y = 1;
            up.z = 0;
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2596))
                off.x = *(int32_t *)(mode + 2604);
            else
                off = *(struct v4 *)(mode + 2604);
            ang.x = off.x;
        } else if (lead == watch) {
            m.m[0][0] = ((int16_t *)lead)[0];
            m.m[0][1] = -((int16_t *)lead)[1];
            m.m[0][2] = ((int16_t *)lead)[2];
            m.m[1][0] = -((int16_t *)lead)[3];
            m.m[1][1] = ((int16_t *)lead)[4];
            m.m[1][2] = -((int16_t *)lead)[5];
            m.m[2][0] = ((int16_t *)lead)[6];
            m.m[2][1] = -((int16_t *)lead)[7];
            m.m[2][2] = ((int16_t *)lead)[8];
            EGSGeometry_RotationMatrixToAngleYXZ(&m, &ang);
            up.x = 1;
            up.y = 1;
            up.z = 1;
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2596))
                off2.x = *(int32_t *)(mode + 2604);
            else
                off2 = *(struct v4 *)(mode + 2604);
            ang.x += off2.x;
        } else {
            GameCameraGetDirectionToTarget(cam, &dir);
            ang.y = ratan2(dir.x, dir.z);
            EGSGeometryINT_VectorGetAngleFromXZPlane(&dir, &ang);
            ang.z = 0;
            sf_func_80033F30(cam, &ang);
            up.x = 1;
            up.y = 1;
            up.z = 0;
        }
    } else {
        kind = ((CamBlock *)cam)->slots[*(int32_t *)(cam + 308)].kind;
        if (kind == 4) {
            m2.m[0][0] = ((int16_t *)lead)[0];
            m2.m[0][1] = -((int16_t *)lead)[1];
            m2.m[0][2] = ((int16_t *)lead)[2];
            m2.m[1][0] = -((int16_t *)lead)[3];
            m2.m[1][1] = ((int16_t *)lead)[4];
            m2.m[1][2] = -((int16_t *)lead)[5];
            m2.m[2][0] = ((int16_t *)lead)[6];
            m2.m[2][1] = -((int16_t *)lead)[7];
            m2.m[2][2] = ((int16_t *)lead)[8];
            EGSGeometry_RotationMatrixToAngleYXZ(&m2, &ang);
            up.x = 1;
            up.y = 1;
            up.z = 1;
        } else if (kind == 7) {
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2272))
                ang.x = *(int32_t *)(mode + 2328);
            else
                ang = *(struct v4 *)(mode + 2328);
            ang.y += 34;
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2596))
                off.x = *(int32_t *)(mode + 2604);
            else
                off = *(struct v4 *)(mode + 2604);
            up.x = 1;
            up.y = 1;
            up.z = 0;
            ang.x = off.x;
        } else
            return;
    }
    *(struct v4 *)(cam + 176) = ang;
    *(struct v4 *)(cam + 196) = up;
    cam[212] = 0;
    CameraSetTarget(*(uint8_t **)(cam + 164) + 2268, cam + 168);
}

/* SF3 unit: game_camera_update_target_offset | iGameCameraUpdateTargetOffset */
#include <stdint.h>
#include <stddef.h>

/* Retail copies the default target offset into an unused local array and
 * returns; the array view and the global name are authored guesses. */
typedef struct SfCameraOffset16 {
    int word[4];
} SfCameraOffset16;

extern SfCameraOffset16 sf3_game_camera_default_target_offset;

void iGameCameraUpdateTargetOffset(void)
{
    SfCameraOffset16 offsets[7];
    offsets[1] = sf3_game_camera_default_target_offset;
}
/* SF3 unit: i_game_camera_update_target_base_position | iGameCameraUpdateTargetBasePosition */
#include "sf3/recovered.h"

/* iGameCameraUpdateTargetBasePosition 0x80034ABC (916 bytes + 12-byte pad): SF2 prototype SYPHON.MAP name.
 * Fresh C from the SF3 disassembly (copilot round 9). Builds the target camera base position from the
 * followed gobj's position and its YXZ-rotated forward axis. Keys: sfRot/sfAxis are static inline helpers
 * (retail inlines the RotMatrixYXZ setup and axis extraction); field names are guesses. */
static inline void sfRot(int32_t *rr, int16_t *mm)
{
    struct { int16_t x, y, z, pad; } sv, t;
    extern void RotMatrixYXZ();
    memset(&t, 0, 8);
    t.x = rr[0];
    t.y = rr[1];
    t.z = rr[2];
    sv = t;
    RotMatrixYXZ(&sv, mm);
}

static inline void sfAxis(int32_t *rr, int32_t *out)
{
    struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } m;
    sfRot(rr, &m.m[0][0]);
    out[0] = m.m[0][2];
    out[1] = m.m[1][2];
    out[2] = m.m[2][2];
}

void iGameCameraUpdateTargetBasePosition(uint8_t *cam)
{
    typedef struct SfGcVec { int32_t x, y, z, pad; } SfGcVec;
    typedef struct SfGcMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfGcMatrix;
    extern SfGcVec D_8010C114;
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void EGSMath_VectorModulus(SfGcVec *v, int32_t *len);
    extern void sfNormal(SfGcVec *in, SfGcVec *out) __asm__("GTEMath_VectorNormal");
    extern void CameraSetTarget(uint8_t *camera, uint8_t *target);
    SfGcVec base;
    SfGcVec rot;
    SfGcVec axis;
    SfGcVec off;
    SfGcVec res;
    SfGcVec up = D_8010C114;
    uint8_t *gobj;
    int32_t zoom;

    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 2272) == 0) {
        rot.x = *(int32_t *)(gobj + 2280);
    } else {
        rot = *(SfGcVec *)(gobj + 2280);
    }
    sfAxis(&rot.x, &axis.x);
    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 1948) == 0) {
        zoom = *(int32_t *)(gobj + 1956);
    } else {
        *(SfGcVec *)&zoom = *(SfGcVec *)(gobj + 1956);
    }
    off.x = EGSMathFIXMul(axis.x, zoom);
    off.y = EGSMathFIXMul(axis.y, zoom);
    off.z = EGSMathFIXMul(axis.z, zoom);
    base = *(SfGcVec *)(*(uint8_t **)(cam + 156) + 4);
    base.x += *(int32_t *)(cam + 0x129c);
    base.y += *(int32_t *)(cam + 0x12a0);
    base.z += *(int32_t *)(cam + 0x12a4);
    res.x = base.x - off.x;
    res.y = base.y - off.y;
    res.z = base.z - off.z;
    if (*(int32_t *)(cam + 0x134) == 1) {
        SfGcVec tgt;
        SfGcVec diff;
        int32_t len;
        gobj = *(uint8_t **)(cam + 164);
        if (*(int32_t *)(gobj + 328) == 0) {
            tgt.x = *(int32_t *)(gobj + 384);
        } else {
            tgt = *(SfGcVec *)(gobj + 384);
        }
        diff.x = tgt.x - res.x;
        diff.y = tgt.y - res.y;
        diff.z = tgt.z - res.z;
        EGSMath_VectorModulus(&diff, &len);
        if (len > 16) {
            sfNormal(&diff, &diff);
            diff.x = EGSMathFIXMul(diff.x, 16);
            diff.y = EGSMathFIXMul(diff.y, 16);
            diff.z = EGSMathFIXMul(diff.z, 16);
            res.x += diff.x;
            res.y += diff.y;
            res.z += diff.z;
        } else {
            res = tgt;
        }
    }
    up.x = 1;
    up.y = 1;
    up.z = 1;
    *(SfGcVec *)(cam + 176) = res;
    *(SfGcVec *)(cam + 196) = up;
    cam[212] = 0;
    CameraSetTarget(*(uint8_t **)(cam + 164) + 324, cam + 168);
}
/* SF3 unit: game_camera_update_target_look_at_point | iGameCameraUpdateTargetLookAtPoint */
#include "sf3/recovered.h"

void iGameCameraUpdateTargetLookAtPoint(uint8_t *cam)
{
    struct v4 { int32_t v[4]; };
    extern struct v4 sf_game_camera_look_at_up_8010941c;
    extern void EGSGeometry_VectorRotateYXZ(struct v4 *in, struct v4 *rot, struct v4 *out);
    extern void CameraSetTarget(uint8_t *camera, uint8_t *target);
    struct v4 pos;
    struct v4 rot;
    struct v4 off;
    struct v4 sum;
    struct v4 up = sf_game_camera_look_at_up_8010941c;
    uint8_t *gobj;

    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 2272) == 0) {
        rot.v[0] = *(int32_t *)(gobj + 2280);
    } else {
        rot = *(struct v4 *)(gobj + 2280);
    }
    off.v[0] = 0;
    off.v[1] = 0;
    off.v[2] = 704;
    EGSGeometry_VectorRotateYXZ(&off, &rot, &off);
    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 328) == 0) {
        pos.v[0] = *(int32_t *)(gobj + 384);
    } else {
        pos = *(struct v4 *)(gobj + 384);
    }
    sum.v[0] = pos.v[0] + off.v[0];
    sum.v[1] = pos.v[1] + off.v[1];
    sum.v[2] = pos.v[2] + off.v[2];
    *(struct v4 *)(cam + 176) = sum;
    *(struct v4 *)(cam + 196) = up;
    cam[212] = 0;
    CameraSetTarget(*(uint8_t **)(cam + 164) + 972, cam + 168);
}

/* SF3 unit: i_game_camera_cut | iGameCameraCut */
#include "sf3/camera_move.h"

/* SF3 MAIN 0x80034FCC (1324 bytes). iGameCameraCut: SF2 prototype SYPHON.MAP name (SF2 0x800340B8).
 * Snaps every camera move channel to its target and rebuilds the target offsets, base position and look-at
 * point. Fresh C from the SF3 disassembly; callees bound by address. Whole function rebuilds byte-exact
 * against SF3 retail; copilot sweep round 16. */

extern void iGameCameraUpdateTargetOffsetAngle(uint8_t *cam);
extern void iGameCameraUpdateTargetCircleAngle(uint8_t *cam);
extern void iGameCameraUpdateTargetOffset(uint8_t *cam);
extern void iGameCameraCalculateWorldRelativeOffset(uint8_t *cam);
extern void iGameCameraUpdateTargetBasePosition(uint8_t *cam);
extern void iGameCameraUpdateTargetLookAtPoint(uint8_t *cam);

void iGameCameraCut(uint8_t *cam)
{
    typedef struct {
        SfCameraMoveChannel channel[9];
    } Info;
    SfOffset4 worldOffset, circle, offset, offsetAngle, lookAt;
    SfOffset4 mask;
    int32_t angle, distance;
    /* authored helper name: the channel target is copied through an inline getter that
     * always copies four words for vector channels, even into scalar destinations. */
    inline void iGetTarget(SfCameraMoveChannel *t, SfOffset4 *p)
    {
        if (t->word_04 == 0) {
            p->word[0] = ((SfOffset4 *)t->unknown_3c)->word[0];
        } else {
            *p = *(SfOffset4 *)t->unknown_3c;
        }
    }
    inline void iReset(uint8_t *c, int k)
    {
        SfCameraMoveChannel *t = &(*(Info **)(c + 0xA4))->channel[k];
        CameraSetMoveValue(&t->value_0c, 0, t->word_04, (SfCameraMoveScratch *)(c + 0xA8));
        t->state_1c.word[0] = 0;
        t->state_1c.word[1] = 0;
        t->state_1c.word[2] = 0;
        t->state_2c.word[0] = 0;
        t->state_2c.word[1] = 0;
        t->state_2c.word[2] = 0;
    }

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[6], (SfOffset4 *)&angle);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08.word[0] = angle;
    iReset(cam, 6);
    iGameCameraUpdateTargetOffsetAngle(cam);

    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[8], &offsetAngle);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = offsetAngle;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 8);
    iGameCameraUpdateTargetCircleAngle(cam);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[7], &offset);
    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = offset;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 7);
    iGameCameraUpdateTargetOffset(cam);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[2], &circle);
    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = circle;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 2);
    iGameCameraCalculateWorldRelativeOffset(cam);
    iGameCameraUpdateTargetBasePosition(cam);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[1], &worldOffset);
    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = worldOffset;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 1);
    iGameCameraUpdateTargetLookAtPoint(cam);

    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[3], &lookAt);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = lookAt;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 3);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[0], (SfOffset4 *)&distance);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08.word[0] = distance;
    iReset(cam, 0);
}

/* SF3 unit: i_game_camera_no_cut | iGameCameraNoCut */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_game_camera_no_cut.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iGameCameraNoCut(int camera)
{
    extern void iGameCameraUpdateTargetOffsetAngle(int);
    extern void iGameCameraUpdateTargetCircleAngle(int);
    extern void iGameCameraUpdateTargetOffset(int);
    extern void iGameCameraCalculateWorldRelativeOffset(int);
    extern void iGameCameraUpdateTargetBasePosition(int);
    extern void iGameCameraUpdateTargetLookAtPoint(int);
    iGameCameraUpdateTargetOffsetAngle(camera);
    iGameCameraUpdateTargetCircleAngle(camera);
    iGameCameraUpdateTargetOffset(camera);
    iGameCameraCalculateWorldRelativeOffset(camera);
    iGameCameraUpdateTargetBasePosition(camera);
    iGameCameraUpdateTargetLookAtPoint(camera);
}

/* SF3 unit: i_game_camera_mode_update_targets | iGameCameraModeUpdateTargets */
#include "sf3/recovered.h"
#include "sf3/scratchpad.h"

int iGameCameraModeUpdateTargets(uint8_t *cam)
{
    typedef struct { int32_t w[4]; } Vec4;
    typedef struct {
        int32_t value;
        int32_t *valuePtr;
        Vec4 vec;
        int32_t *vecPtr;
        Vec4 mask;
    } MoveInfo;
    typedef struct { Vec4 vec; Vec4 mask; } Target;
    Target t;
    extern void iGameCameraCut(uint8_t *cam);
    extern void iGameCameraNoCut(uint8_t *cam);
    extern void iGameCameraUpdateTargetCollisionOffset(uint8_t *cam);
    extern int32_t CameraSetMoveValue(void *value, void *aux, uint32_t word, MoveInfo *move);
    uint8_t *info;
    MoveInfo *move;
    /* authored helper name: the original reads the primary frame's target through an inline helper
     * that fills the caller's Target by pointer (that is what forces the reload of cam+164 below). */
    inline void iGetTarget(uint8_t *c, Target *p)
    {
        uint8_t *f = *(uint8_t **)(c + 164);
        if (*(int32_t *)(f + 1300) == 0) {
            p->vec.w[0] = *(int32_t *)(f + 1356);
        } else {
            p->vec = *(Vec4 *)(f + 1356);
        }
    }

    if (cam[4762] != 0) {
        SF_SCRATCHPAD_CALL1(iGameCameraCut, cam);
        SF_SCRATCHPAD_CALL1(iGameCameraUpdateTargetCollisionOffset, cam);
        iGetTarget(cam, &t);
        t.mask.w[0] = 1;
        t.mask.w[1] = 1;
        t.mask.w[2] = 1;
        move = (MoveInfo *)(cam + 168);
        move->vec = t.vec;
        move->mask = t.mask;
        info = *(uint8_t **)(cam + 164);
        CameraSetMoveValue(info + 1308, 0, *(uint32_t *)(info + 1300), (MoveInfo *)(cam + 168));
        *(int32_t *)(info + 1324) = 0;
        *(int32_t *)(info + 1328) = 0;
        *(int32_t *)(info + 1332) = 0;
        *(int32_t *)(info + 1340) = 0;
        *(int32_t *)(info + 1344) = 0;
        *(int32_t *)(info + 1348) = 0;
    } else {
        SF_SCRATCHPAD_CALL1(iGameCameraNoCut, cam);
        SF_SCRATCHPAD_CALL1(iGameCameraUpdateTargetCollisionOffset, cam);
    }
    if (*(int32_t *)(cam + 5352) != 0) {
        if (*(int32_t *)(cam + 5352) > 0)
            *(int32_t *)(cam + 5352) -= 1;
    }
    cam[4763] = cam[4762];
    cam[4762] = 0;
    cam[312] = 0;
    return 1;
}

/* SF3 unit: game_camera_update_shake | iGameCameraUpdateShake */
/* SF3 MAIN 0x8003570C. Own SF3 C reconstruction (main-a draft, 5 words off; closed by passing the position through a
 * pointer local, which gives the retail argument order and register choice).
 * iGameCameraUpdateShake: name from the SF2 prototype SYPHON.MAP (0x800347F8, 200 B, shape ratio 1.000). Offsets the camera frame position by the current
 * shake displacement (camera +5336..+5344; frame y axis flipped) - written straight into a root frame (+32 == NULL),
 * else through EGSFrameSetPosition. Field names are guesses. */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } SfVector;
extern void EGSFrameSetPosition(uint8_t *frame, int32_t flags, SfVector *pos);

void iGameCameraUpdateShake(uint8_t *camera)
{
    SfVector pos;
    uint8_t *frame = **(uint8_t ***)camera;
    SfVector *pp = &pos;

    pos.vx = *(int32_t *)(frame + 20);
    pos.vy = *(int32_t *)(frame + 24);
    pos.vz = *(int32_t *)(frame + 28);
    pos.vy = -pos.vy;
    pos.vx += *(int32_t *)(camera + 5336);
    pos.vy += *(int32_t *)(camera + 5340);
    pos.vz += *(int32_t *)(camera + 5344);
    {
        uint8_t *f = **(uint8_t ***)camera;
        if (*(int32_t *)(f + 32) == 0) {
            *(int32_t *)(f + 20) = pos.vx;
            *(int32_t *)(f + 24) = -pos.vy;
            *(int32_t *)(f + 28) = pos.vz;
        } else {
            EGSFrameSetPosition(f, 0, pp);
        }
    }
}
/* SF3 unit: game_camera_update_shake_before_display | GameCameraUpdateShakeBeforeDisplay */
#include "sf3/recovered.h"

/* GameCameraUpdateShakeBeforeDisplay (SF3 0x800357D4, 2400 bytes).
 * Ported from SF2 GameCameraUpdateShakeBeforeDisplay (0x80034CB4); SF3 camera offsets +76 (shake list 4988, shake axes 5332-5334,
 * offset vector 5336). SF2's four register hints and two empty asm statements are not needed for SF3: the plain C relinks exactly.
 */
/* Generic element swap (same helper as SF2's recovered header). */
static inline void iCollisionSwap(void *first, void *second, uint32_t size)
{
    uint8_t *a = first;
    uint8_t *b = second;
    uint32_t align = (uint32_t)a | (uint32_t)b | size;
    int32_t unit;
    uint32_t count;

    if (align & 1)
        unit = 1;
    else if (align & 2)
        unit = 2;
    else
        unit = 4;
    count = size / unit;
    while (count--) {
        switch (unit) {
        case 4: {
            uint32_t t = *(uint32_t *)a;
            *(uint32_t *)a = *(uint32_t *)b;
            *(uint32_t *)b = t;
            break;
        }
        case 2: {
            uint16_t t = *(uint16_t *)a;
            *(uint16_t *)a = *(uint16_t *)b;
            *(uint16_t *)b = t;
            break;
        }
        case 1: {
            uint8_t t = *a;
            *a = *b;
            *b = t;
            break;
        }
        }
        a += unit;
        b += unit;
    }
}

/* Accumulate active shakes, attenuate by distance and project onto the horizontal camera axes.
 * The frame matrix and pulse vectors occupy the same temporary storage. */
void GameCameraUpdateShakeBeforeDisplay(uint8_t *camera)
{
    typedef struct {
        int x, y, z, pad;
    } Vec;
    typedef struct {
        short m[3][3];
        int x, y, z;
    } Frame;
    typedef struct {
        uint8_t active;
        int ticks, kind, x, y, z, pad;
        Frame *source;
    } Shake;
    typedef struct Node {
        Shake *data;
        struct Node *prev, *next;
    } Node;
    extern const Vec D_8010C114;
    extern int PlayerGetJoystickFromGameCamera(void *);
    extern int rand(void);
    extern int EGSMath_VectorModulus(int *, int *);
    extern int32_t gExeTick;
    Vec position, sum = D_8010C114, right, forward;
    union {
        Frame mat;
        struct {
            Vec pulse, original;
        } v;
    } scratch;
    Vec origin, delta, distance, original;
    int strength;
    int pad = *(uint8_t *)PlayerGetJoystickFromGameCamera(camera);
    uint8_t vibrate;
    Node *node, *next;
#define mtx scratch.mat.m
#define pulse scratch.v.pulse
#define old scratch.v.original
#define CLAMP_HIGH(v, c)                                                                                   \
    ({                                                                                                     \
        int r = (c);                                                                                       \
        if ((v) < r)                                                                                       \
            r = (v);                                                                                       \
        r;                                                                                                 \
    })
#define CLAMP_LOW(v, c)                                                                                    \
    ({                                                                                                     \
        int r = (c);                                                                                       \
        if ((v) > r)                                                                                       \
            r = (v);                                                                                       \
        r;                                                                                                 \
    })
#define SIGN(x) ((x) > 0 ? 1 : ((x) < 0 ? -1 : 0))
#define KEEP(x, y)                                                                                         \
    if (!(x))                                                                                              \
    (x) = SIGN(y)
#define SCALE(dst, src, k)                                                                                 \
    dst.x = EGSMathFIXMul(src.x, k);                                                                       \
    dst.y = EGSMathFIXMul(src.y, k);                                                                       \
    dst.z = EGSMathFIXMul(src.z, k)
    {
        Frame *f = **(Frame ***)camera;
        position.x = f->x;
        position.y = f->y;
        position.z = f->z;
        position.y = -position.y;
    }
    {
        Frame *f = **(Frame ***)camera;
        mtx[0][0] = f->m[0][0];
        mtx[0][1] = -f->m[0][1];
        mtx[0][2] = f->m[0][2];
        mtx[1][0] = -f->m[1][0];
        mtx[1][1] = f->m[1][1];
        mtx[1][2] = -f->m[1][2];
        mtx[2][0] = f->m[2][0];
        mtx[2][1] = -f->m[2][1];
        mtx[2][2] = f->m[2][2];
    }
    right.x = mtx[0][0];
    right.y = mtx[1][0];
    right.z = mtx[2][0];
    vibrate = 0;
    if (right.y) {
        right.y = 0;
        GTEMath_VectorNormal((uint32_t *)&right, (uint32_t *)&right);
    }
    forward.x = -right.z;
    forward.y = 0;
    forward.z = right.x;
    for (node = *(Node **)(camera + 4988); node; node = next) {
        Shake *s = node->data;
        next = node->next;
        if (s->kind != 3)
            vibrate = 1;
        if (!s->ticks) {
            int factor = s->kind == 2 ? 0 : 3481;
            SCALE((*s), (*s), factor);
        }
        pulse.x = (int8_t)camera[5332] * s->x * (rand() % 4096);
        pulse.y = (int8_t)camera[5333] * s->y * 4096;
        pulse.z = (int8_t)camera[5334] * s->z * (rand() % 4096);
        old = pulse;
        if (s->source) {
            int d;
            Frame *f = s->source;
            int px = position.x;
            int py = position.y;
            int ax;
            int dx;
            origin.x = f->x;
            dx = origin.x - px;
            origin.y = f->y;
            ax = abs(dx);
            distance.x = ax;
            origin.z = f->z;
            origin.y = -origin.y;
            delta.y = origin.y - py;
            delta.x = dx;
            distance.y = abs(delta.y);
            delta.z = origin.z - position.z;
            distance.z = abs(delta.z);
            if (distance.x < distance.y)
                iCollisionSwap(&distance.x, &distance.y, 4);
            if (distance.x < distance.z)
                iCollisionSwap(&distance.x, &distance.z, 4);
            d = distance.x + ((distance.y + distance.z) >> 2) + 256;
            SCALE(pulse, pulse, 4096 - CLAMP_HIGH(d, 4096));
        }
        KEEP(pulse.x, old.x);
        KEEP(pulse.y, old.y);
        KEEP(pulse.z, old.z);
        sum.x += pulse.x;
        sum.y += pulse.y;
        sum.z += pulse.z;
        if (s->ticks > 0)
            --s->ticks;
        if (!s->ticks && !s->x && !s->y && !s->z) {
            s->active = 0;
            EGSListRemove((SfAddress *)(camera + 4988), (SfListNode *)node);
        }
    }
    SCALE(old, right, sum.x);
    SCALE(delta, forward, sum.z);
    distance.x = old.x + delta.x;
    distance.y = old.y + delta.y;
    distance.z = old.z + delta.z;
    distance.y = sum.y;
    original = distance;
    distance.x /= 2;
    distance.y /= 2;
    distance.z /= 2;
    distance.x /= 4096;
    distance.y /= 4096;
    distance.z /= 4096;
    if (gExeTick & 1) {
        KEEP(distance.x, original.x);
    } else {
        KEEP(distance.z, original.z);
    }
    KEEP(distance.y, original.y);
    *(Vec *)(camera + 5336) = distance;
    sum.x /= 2;
    sum.y /= 2;
    sum.z /= 2;
    if (vibrate) {
        int capped;
        EGSMath_VectorModulus(&sum.x, &strength);
        strength = SquareRoot12(strength);
        strength = EGSMathFIXMul(strength, 53);
        capped = CLAMP_HIGH(strength, 255);
        strength = CLAMP_LOW(capped, 56);
        EGSDeviceControllerVibrate(1, pad | 0x10000, (uint8_t)strength, 1);
    }
    camera[5332] = -camera[5332];
    camera[5333] = -camera[5333];
    camera[5334] = -camera[5334];
#undef mtx
#undef pulse
#undef old
#undef CLAMP_HIGH
#undef CLAMP_LOW
#undef SIGN
#undef KEEP
#undef SCALE
}

/* SF3 unit: i_game_camera_mode_update_display_scratch_pad | iGameCameraModeUpdateDisplay_ScratchPad */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_game_camera_mode_update_display_scratch_pad.c; names from the SF2 SYPHON.MAP. */

int iGameCameraModeUpdateDisplay_ScratchPad(uint8_t *camera)
{
    struct vec4 { int x, y, z, w; };
    extern void EGSCameraSetProjectionAngle(uint8_t *, int);
    extern void GameCameraGetCurrentPosition(uint8_t *, struct vec4 *);
    extern void GameCameraGetCurrentOrientation(uint8_t *, struct vec4 *, int *);
    extern void EGSFrameSetOrientation(uint8_t *, int, struct vec4 *, int);
    extern void iGameCameraUpdateShake(uint8_t *);
    extern void iGameCameraScrimUpdate(uint8_t *);
    extern void EGSLensFlareUpdateCamera(uint8_t *);
    uint8_t *mode = *(uint8_t **)(camera + 164);
    struct vec4 pos;
    struct { struct vec4 v; int pad[2]; int roll; } orientation;
    struct { int x, y; } proj;
    uint8_t *frame;
    if (!*(int *)(mode + 4))
        proj.x = *(int *)(mode + 12);
    else
        *(struct vec4 *)&proj = *(struct vec4 *)(mode + 12);
    EGSCameraSetProjectionAngle(*(uint8_t **)camera, proj.x);
    frame = **(uint8_t ***)camera;
    GameCameraGetCurrentPosition(camera, &pos);
    EGSFrameSetPosition((SfFrame *)frame, 0, (void *)&pos);
    GameCameraGetCurrentOrientation(camera, &orientation.v, &orientation.roll);
    EGSFrameSetOrientation(frame, 0, &orientation.v, orientation.roll);
    iGameCameraUpdateShake(camera);
    iGameCameraScrimUpdate(camera);
    EGSLensFlareUpdateCamera(*(uint8_t **)camera);
    return 1;
}

/* SF3 unit: game_camera_mode_update_display | iGameCameraModeUpdateDisplay */
#include <stdint.h>
#include <stddef.h>
#include "sf3/scratchpad.h"

/* Runs the display update on the scratchpad stack (0x1F8003DC), saving the
 * caller's SP at 0x1F8003FC, as retail does (sf3/scratchpad.h): the stack switch and the call
 * form one asm block. Names from the SF2 prototype SYPHON.MAP; the camera's
 * mode table pointer at +8 holds two callbacks (authored view). */

extern void iGameCameraModeUpdateDisplay_ScratchPad(char *camera);

int iGameCameraModeUpdateDisplay(char *camera)
{
    SF_SCRATCHPAD_CALL1(iGameCameraModeUpdateDisplay_ScratchPad, camera);
    return 1;
}
/* SF3 unit: game_camera_activate | GameCameraActivate */
#include <stdint.h>
#include <stddef.h>

/* Adapted from SF1 camera_calls.c to SF3's per-camera signature; names from
 * the SF2 prototype SYPHON.MAP. The activation object lives at +0xdc. */
extern int GameCameraSetMode(char *camera, int mode, int object, int a3, int a4, int a5, int a6, int a7, int a8);
extern int CameraActivate(char *camera, unsigned char enable);

int GameCameraActivate(char *camera, unsigned char enable, int object)
{
    int result;
    if (enable) {
        if (object == 0) {
            result = *(int *)(camera + 0xdc);
            if (result == 0)
                goto finished;
        } else
            *(int *)(camera + 0xdc) = object;
        GameCameraSetMode(camera, 0, object, 0, 0, 0, 0, 1, 1);
    }
    result = CameraActivate(camera, enable);
finished:
    return result;
}
/* SF3 unit: game_camera_display | GameCameraDisplay */
#include "sf3/recovered.h"

void GameCameraDisplay(const SfCameraDisplayView *camera, uint32_t flags)
{
    CameraDisplay(camera, flags & 255u);
}

/* SF3 unit: game_camera_activate_and_display | GameCameraActivateAndDisplay */
#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. */
extern void GameCameraActivate(int camera, unsigned char enable);
extern void GameCameraDisplay(int camera, unsigned char enable);

void GameCameraActivateAndDisplay(int camera, unsigned char enable)
{
    GameCameraActivate(camera, enable);
    GameCameraDisplay(camera, enable);
}
/* SF3 unit: camera_cut | GameCameraRequestCut GameCameraSetCollision */
#include "sf3/recovered.h"

void GameCameraRequestCut(uint8_t *camera)
{
    camera[0x129a] = 1;
}

void GameCameraSetCollision(uint8_t *camera, uint8_t collision)
{
    camera[0x1298] = collision;
}

/* SF3 unit: sf_func_80036380 | sf_func_80036380 */
/* sf_func_80036380 (address name; SF2-side guess: the 228-B helper SF2 retail 0x80035860, which SF2 claude-main calls
 * CameraAdjustMultiplayerCollision - a descriptive name, not a SYPHON.MAP name; the SF2 body is multiplayer collision code,
 * so the SF3 body does not correspond and the name is not claimed). Formerly credited as iGameCameraUpdateTargetCollisionOffset
 * by position; that name belongs to the 1,660-B routine at 0x80036390 (orchestrator ruling 2026-12-13).
 * SF3 retail keeps only an empty body with its 48-byte local frame. */
void sf_func_80036380(void)
{
    int unused[12]; /* FORCED: unused local that only pads the frame to retail's 48 bytes (publisher flag, r8) */
}


/* SF3 unit: i_game_camera_update_target_collision_offset | iGameCameraUpdateTargetCollisionOffset */
/* iGameCameraUpdateTargetCollisionOffset (SF3 US 0x80036390, 1660 bytes): game-camera target collision offset update.
 * Name: SF2 prototype SYPHON.MAP (disc4 0x80035488, 1,640 B; disc8_1 0x80035B10, 1,612 B) directly after GameCameraSetCollision
 * SF2 counterpart: SF2 0x80035944 (credited in SF2 claude-main with heavy forcing; not used here). SF3 calls the
 * 0x80036380 stub (sf_func_80036380) where SF2 calls its 0x80035860 helper (SF2 alias CameraAdjustMultiplayerCollision).
 * Fresh SF3 C (claude match-main rounds 17-19). FORCED MATCH (3 constructs, all marked FORCED below and listed in the
 * manifest row's forced_match): the CoBasis scheduling wrapper, the temp stack-slot union and the threshold vector write
 * through a 4-byte int. No register hints, asm statements, volatile or extra flags.
 * Notes: the per-mode table is read through the SfCoCam struct view (camera + mode*60 operand order); the pivot sign
 * tests are if/else statements.
 */
#include <stdint.h>

typedef struct SfCoVec { int32_t x, y, z, pad; } SfCoVec;
typedef struct SfCoSVec { int16_t x, y, z, pad; } SfCoSVec;
typedef struct SfCoMat { int16_t m[3][3]; int32_t t[3]; } SfCoMat;

extern void sf_func_80036380(uint8_t *camera);
extern int32_t iGameCameraGetAdditionalYOffsetDuringHang(uint8_t *camera, int32_t flag);
extern void *memset(void *p, int c, unsigned int n);
extern void RotMatrixYXZ(SfCoSVec *r, SfCoMat *m);
extern uint8_t GameCameraCollide(uint8_t *camera, SfCoVec *origin, SfCoVec *ray, SfCoVec *direction, SfCoVec *target, uint8_t *collision);
extern void EGSGeometry_VectorToRotationMatrix(SfCoVec *v, int32_t mode, SfCoMat *m);
extern void ApplyTransposeMatrixLV(SfCoMat *m, SfCoVec *in, SfCoVec *out);
extern void ApplyMatrixLV(SfCoMat *m, SfCoVec *in, SfCoVec *out);
extern void CameraSetTarget(uint8_t *settings, uint8_t *target);

extern int abs(int);

typedef struct SfCoMode { int32_t kind; uint8_t pad[56]; } SfCoMode;

typedef struct SfCoCam { uint8_t pad[3684]; SfCoMode modes[8]; } SfCoCam;
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define PTR(p, n) (*(uint8_t **)((p) + (n)))
#define VEC(p, n) (*(SfCoVec *)((p) + (n)))
#define SIGN(v) ((v) > 0 ? 1 : (v) >> 31)

/* FORCED: wrapper that exists only to change code generation - passing &matrix through an inline parameter makes the
 * hit block recompute the address like retail (the direct call EGSGeometry_VectorToRotationMatrix(axis, 0, &matrix)
 * CSEs it into a callee-saved register: 1664 bytes). */
static inline void CoBasis(SfCoVec *axis, SfCoMat *m)
{
    EGSGeometry_VectorToRotationMatrix(axis, 0, m);
}

void iGameCameraUpdateTargetCollisionOffset(uint8_t *camera)
{
    SfCoVec origin, base, target, ray, direction, rotation;
    SfCoMat matrix;
    /* FORCED: stack-slot union - the int work vector and the two short angle vectors share one 16-byte frame slot
     * (sp+152) as in retail; separate locals give a different frame. */
    union { SfCoVec v; struct { SfCoSVec angles, scratch; } s; } temp;
    uint8_t collision[8];
    SfCoVec previous, next, delta, pivot;
    int32_t threshold;
    uint8_t *settings;
    int32_t mode;
    uint8_t hit;
    int32_t s;
    SfCoVec *axis;

    settings = PTR(camera, 164);
    if (WORD(settings, 328) == 0)
        base.x = WORD(settings, 384);
    else
        base = VEC(settings, 384);
    target = base;
    camera[4761] = 0;
    WORD(PTR(camera, 164), 1304) = 1;
    sf_func_80036380(camera);
    if (camera[4760] != 0) {
        mode = WORD(camera, 308);
        if (mode != 6 && mode != 17 && mode != 5) {
            if (((SfCoCam *)camera)->modes[mode].kind == 5)
                origin = VEC(PTR(camera, 156), 144);
            else
                origin = VEC(PTR(camera, 156), 4);
            origin.y += iGameCameraGetAdditionalYOffsetDuringHang(camera, 1);
            ray.x = target.x - origin.x;
            ray.y = target.y - origin.y;
            ray.z = target.z - origin.z;
            settings = PTR(camera, 164);
            if (WORD(settings, 2272) == 0)
                rotation.x = WORD(settings, 2328);
            else
                rotation = VEC(settings, 2328);
            memset(&temp.s.scratch, 0, sizeof(SfCoSVec));
            temp.s.scratch.x = rotation.x;
            temp.s.scratch.y = rotation.y;
            temp.s.scratch.z = rotation.z;
            temp.s.angles = temp.s.scratch;
            RotMatrixYXZ(&temp.s.angles, &matrix);
            direction.x = matrix.m[0][2];
            direction.y = matrix.m[1][2];
            direction.z = matrix.m[2][2];
            hit = GameCameraCollide(camera, &origin, &ray, &direction, &target, collision);
            if (ray.x || ray.y || ray.z)
                axis = &ray;
            else
                axis = &direction;
            CoBasis(axis, &matrix);
            previous = VEC(camera, 4780);
            if (hit) {
                camera[4761] = 1;
                temp.v.x = target.x - base.x;
                temp.v.y = target.y - base.y;
                temp.v.z = target.z - base.z;
                ApplyTransposeMatrixLV(&matrix, &temp.v, &next);
                if (collision[0]) {
                    int32_t dy, py;

                    settings = PTR(camera, 164);
                    if (WORD(settings, 1300) == 0)
                        pivot.x = WORD(settings, 1308);
                    else
                        pivot = VEC(settings, 1308);
                    dy = (target.y - base.y) / 16;
                    py = (target.y - pivot.y) / 16;
                    if (py != 0) {
                        int32_t sdy, spy;

                        if (dy > 0)
                            sdy = 1;
                        else
                            sdy = dy >> 31;
                        if (py > 0)
                            spy = 1;
                        else
                            spy = py >> 31;
                        if (sdy == spy)
                            WORD(PTR(camera, 164), 1304) = 0;
                    }
                }
            } else {
                next.x = 0;
                next.y = 0;
                next.z = 0;
            }
            delta.x = next.x - previous.x;
            delta.y = next.y - previous.y;
            delta.z = next.z - previous.z;
            settings = PTR(camera, 164);
            if (WORD(settings, 1948) == 0)
                threshold = WORD(settings, 2004);
            else
                /* FORCED: write through a mismatched type - retail copies the whole 16-byte tagged vector into the
                 * 4-byte threshold slot (sp+240), overrunning into the s0/s1 save slots; a real vector local changes the frame. */
                *(SfCoVec *)&threshold = VEC(settings, 2004);
            if (threshold >= 352 && camera[4762] == 0) {
                if (abs(next.x) < abs(previous.x) && abs(delta.x) > 16) {
                    s = SIGN(delta.x);
                    delta.x = s * 16;
                }
                if (abs(next.y) < abs(previous.y) && abs(delta.y) > 16) {
                    s = SIGN(delta.y);
                    delta.y = s * 16;
                }
                if (abs(next.z) < abs(previous.z) && abs(delta.z) > 16) {
                    s = SIGN(delta.z);
                    delta.z = s * 16;
                }
            }
            VEC(camera, 4780).x += delta.x;
            VEC(camera, 4780).y += delta.y;
            VEC(camera, 4780).z += delta.z;
            ApplyMatrixLV(&matrix, &VEC(camera, 4780), &temp.v);
            target.x = base.x + temp.v.x;
            target.y = base.y + temp.v.y;
            target.z = base.z + temp.v.z;
        }
    }
    previous.x = 1;
    previous.y = 1;
    previous.z = 1;
    VEC(camera, 176) = target;
    VEC(camera, 196) = previous;
    camera[212] = 0;
    CameraSetTarget(PTR(camera, 164) + 1296, camera + 168);
}
/* SF3 unit: game_camera_mode_get_default_lead_offset | GameCameraModeGetDefaultLeadOffset */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_game_camera_mode_get_default_lead_offset.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void GameCameraModeGetDefaultLeadOffset(int camera, int unused, int offset)
{
    extern int iGameCameraGetGobjFromFrameNumber(int, int);
    extern void GameCameraGobjGetDefaultFrameOffset(int, int, int);
    GameCameraGobjGetDefaultFrameOffset(camera, iGameCameraGetGobjFromFrameNumber(camera, 0), offset);
}

/* SF3 unit: game_camera_mode_get_default_watch_offset | GameCameraModeGetDefaultWatchOffset */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_game_camera_mode_get_default_watch_offset.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void GameCameraModeGetDefaultWatchOffset(int camera, int unused, int offset)
{
    extern int iGameCameraGetGobjFromFrameNumber(int, int);
    extern void GameCameraGobjGetDefaultFrameOffset(int, int, int);
    GameCameraGobjGetDefaultFrameOffset(camera, iGameCameraGetGobjFromFrameNumber(camera, 1), offset);
}

/* SF3 unit: camera_defaults | GameCameraCurrentModeGetDefaultDistance GameCameraCurrentModeGetDefaultPitchAngle */
#include "sf3/recovered.h"

uint32_t GameCameraCurrentModeGetDefaultDistance(const uint8_t *camera,
                                                  uint32_t *output)
{
    uint32_t mode = *(const uint32_t *)(camera + 0x134);
    const uint8_t *slot = camera + mode * 60;
    uint32_t profile = *(const uint32_t *)(slot + 0xe60);
    uint32_t result;
    camera += profile * 224;
    result = *(const uint32_t *)(camera + 0x164);
    *output = result;
    return result;
}

uint32_t GameCameraCurrentModeGetDefaultPitchAngle(const uint8_t *camera,
                                                    uint32_t *output)
{
    uint32_t mode = *(const uint32_t *)(camera + 0x134);
    const uint8_t *slot = camera + mode * 60;
    uint32_t profile = *(const uint32_t *)(slot + 0xe60);
    uint32_t result;
    camera += profile * 224;
    result = *(const uint32_t *)(camera + 0x154);
    *output = result;
    return result;
}

/* SF3 unit: game_camera_set_follow_springiness | gameCameraSetFollowSpringiness */
#include "sf3/camera_move.h"

/* gameCameraSetFollowSpringiness: SF2 SYPHON.MAP name by position (before gameCameraSetFollowMaxAcceleration, 656
 * bytes in both games). Writes a follow springiness into the game camera's move channels through the camera's scratch
 * packet (+168): a vector into the first follow channel (+576/+624) and, scaled per positive component by 'scale'
 * (12-bit fixed point), into the second (+1548/+1596); and/or a scalar replicated to x/y/z (mask
 * sf_camera_xyz_mask_8010C124 = {1,1,1,0}) into the third (+1224/+1272). */
void gameCameraSetFollowSpringiness(uint8_t *cam, SfOffset4 *vec, SfOffset4 *scale, int32_t *scalar, SfOffset4 *mask, uint8_t enabled)
{
    extern SfOffset4 sf_camera_xyz_mask_8010C124;
    uint8_t *mode;
    SfOffset4 v;

    if (vec) {
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 576), (SfOffset4 *)(mode + 624), *(uint32_t *)(mode + 328), (SfCameraMoveScratch *)(cam + 168));
        v = *vec;
        if (scale) {
            if ((int32_t)v.word[0] > 0)
                v.word[0] = (int32_t)(v.word[0] * scale->word[0]) / 4096;
            if ((int32_t)v.word[1] > 0)
                v.word[1] = (int32_t)(v.word[1] * scale->word[1]) / 4096;
            if ((int32_t)v.word[2] > 0)
                v.word[2] = (int32_t)(v.word[2] * scale->word[2]) / 4096;
        }
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = v;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1548), (SfOffset4 *)(mode + 1596), *(uint32_t *)(mode + 1300), (SfCameraMoveScratch *)(cam + 168));
    }
    if (scalar) {
        SfOffset4 m = sf_camera_xyz_mask_8010C124;
        v.word[0] = *scalar;
        v.word[1] = *scalar;
        v.word[2] = *scalar;
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = v;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = m;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1224), (SfOffset4 *)(mode + 1272), *(uint32_t *)(mode + 976), (SfCameraMoveScratch *)(cam + 168));
    }
}
/* SF3 unit: game_camera_set_follow_max_acceleration | gameCameraSetFollowMaxAcceleration */
#include "sf3/camera_move.h"

/* gameCameraSetFollowMaxAcceleration: SF2 SYPHON.MAP name by position (after gameCameraSetFollowSpringiness, 460 bytes
 * in both games). Writes a follow max-acceleration into the game camera's move channels through the camera's scratch
 * packet (+168): a vector (with its component mask) into the two follow channels (+560/+608, +1532/+1580), and/or a
 * scalar replicated to x/y/z (mask sf_camera_xyz_mask_8010C124 = {1,1,1,0}) into the third (+1208/+1256). */
void gameCameraSetFollowMaxAcceleration(uint8_t *cam, SfOffset4 *vec, int32_t *scalar, SfOffset4 *mask, uint8_t enabled)
{
    extern SfOffset4 sf_camera_xyz_mask_8010C124;
    uint8_t *mode;

    if (vec) {
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 560), (SfOffset4 *)(mode + 608), *(uint32_t *)(mode + 328), (SfCameraMoveScratch *)(cam + 168));
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1532), (SfOffset4 *)(mode + 1580), *(uint32_t *)(mode + 1300), (SfCameraMoveScratch *)(cam + 168));
    }
    if (scalar) {
        SfOffset4 v;
        SfOffset4 m = sf_camera_xyz_mask_8010C124;
        v.word[0] = *scalar;
        v.word[1] = *scalar;
        v.word[2] = *scalar;
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = v;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = m;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1208), (SfOffset4 *)(mode + 1256), *(uint32_t *)(mode + 976), (SfCameraMoveScratch *)(cam + 168));
    }
}
/* SF3 unit: game_camera_set_follow_max_velocity | gameCameraSetFollowMaxVelocity */
#include "sf3/camera_move.h"

/* gameCameraSetFollowMaxVelocity: SF2 SYPHON.MAP name by position (after gameCameraSetFollowMaxAcceleration, 460 bytes
 * in both games). Writes a follow max-velocity into the game camera's move channels through the camera's scratch
 * packet (+168): a vector (with its component mask) into the two follow channels (+544/+592, +1516/+1564), and/or a
 * scalar replicated to x/y/z (mask sf_camera_xyz_mask_8010C124 = {1,1,1,0}) into the third (+1192/+1240). */
void gameCameraSetFollowMaxVelocity(uint8_t *cam, SfOffset4 *vec, int32_t *scalar, SfOffset4 *mask, uint8_t enabled)
{
    extern SfOffset4 sf_camera_xyz_mask_8010C124;
    uint8_t *mode;

    if (vec) {
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 544), (SfOffset4 *)(mode + 592), *(uint32_t *)(mode + 328), (SfCameraMoveScratch *)(cam + 168));
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = *vec;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = *mask;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1516), (SfOffset4 *)(mode + 1564), *(uint32_t *)(mode + 1300), (SfCameraMoveScratch *)(cam + 168));
    }
    if (scalar) {
        SfOffset4 v;
        SfOffset4 m = sf_camera_xyz_mask_8010C124;
        v.word[0] = *scalar;
        v.word[1] = *scalar;
        v.word[2] = *scalar;
        ((SfCameraMoveScratch *)(cam + 168))->packet_08 = v;
        ((SfCameraMoveScratch *)(cam + 168))->components_1c = m;
        ((SfCameraMoveScratch *)(cam + 168))->enabled_2c = enabled;
        mode = *(uint8_t **)(cam + 164);
        CameraSetMoveValue((SfOffset4 *)(mode + 1192), (SfOffset4 *)(mode + 1240), *(uint32_t *)(mode + 976), (SfCameraMoveScratch *)(cam + 168));
    }
}
/* SF3 unit: game_camera_apply_stack_value | iGameCameraApplyStackValue */
#include "sf3/recovered.h"

void iGameCameraApplyStackValue(uint8_t *cam, int32_t *stack, int32_t value, uint32_t which)
{
    struct v4 { int32_t v[4]; };
    extern void CameraSetTarget(uint8_t *camera, uint8_t *target);
    struct v4 target;
    struct v4 axis;

    switch (which) {
    case 0:
        stack[5] = value;
        target.v[0] = value;
        axis.v[0] = 1;
        axis.v[1] = 0;
        axis.v[2] = 0;
        *(struct v4 *)(cam + 176) = target;
        *(struct v4 *)(cam + 196) = axis;
        cam[212] = 1;
        CameraSetTarget(*(uint8_t **)(cam + 164) + 2592, cam + 168);
        break;
    case 1:
        stack[9] = value;
        *(int32_t *)(cam + 176) = value;
        cam[212] = 1;
        CameraSetTarget(*(uint8_t **)(cam + 164) + 1944, cam + 168);
        break;
    case 2:
        stack[10] = value;
        *(int32_t *)(cam + 176) = value;
        cam[212] = 1;
        CameraSetTarget(*(uint8_t **)(cam + 164), cam + 168);
        break;
    case 3:
        stack[1] = value;
        target.v[0] = value;
        axis.v[0] = 1;
        axis.v[1] = 0;
        axis.v[2] = 0;
        *(struct v4 *)(cam + 176) = target;
        *(struct v4 *)(cam + 196) = axis;
        cam[212] = 1;
        CameraSetTarget(*(uint8_t **)(cam + 164) + 648, cam + 168);
        break;
    case 4:
        break;
    }
}

/* SF3 unit: game_camera_push_stack_value | GameCameraPushStackValue */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_game_camera_push_stack_value.c; names from the SF2 SYPHON.MAP. */

void GameCameraPushStackValue(uint8_t *camera, int value, int index, unsigned char flag)
{
    struct stack { unsigned int count; int values[4]; };
    extern void iGameCameraApplyStackValue(uint8_t *, uint8_t *, int, int);
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    struct stack *s = (struct stack *)(camera + (index * 20 + 4796));
    int *values = s->values;
    int i;
    if (s->count >= 4)
        return;
    values[s->count++] = value;
    for (i = 0; i < 15; i++) {
        if (iBitArrayTest(index, (uint32_t *)(camera + i * 224 + 320)))
            iGameCameraApplyStackValue(camera, camera + 320 + i * 224, value, index);
    }
    if (flag)
        camera[4762] = 1;
}
//



/* SF3 unit: game_camera_pop_stack_value | GameCameraPopStackValue */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_game_camera_pop_stack_value.c; names from the SF2 SYPHON.MAP. */

void GameCameraPopStackValue(uint8_t *camera, int index, unsigned char flag)
{
    struct stack { unsigned int count; int values[4]; };
    extern void iGameCameraApplyStackValue(uint8_t *, uint8_t *, int, int);
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    struct stack *s = (struct stack *)(camera + (index * 20 + 4796));
    int *values = s->values;
    int i;
    if (s->count - 2 >= 3)
        return;
    s->count--;
    for (i = 0; i < 15; i++) {
        if (iBitArrayTest(index, (uint32_t *)(camera + i * 224 + 320)))
            iGameCameraApplyStackValue(camera, camera + 320 + i * 224, values[s->count - 1], index);
    }
    if (flag)
        camera[4762] = 1;
}

/* SF3 unit: game_camera_shake_start | GameCameraShakeStart */
#include "sf3/recovered.h"

void GameCameraShakeStart(uint8_t *cam, uint8_t *shake, int32_t magnitude, int32_t duration, int32_t *amplitude, uint8_t *frame, int32_t *position)
{
    typedef struct {
        uint8_t active;
        uint8_t pad1[3];
        int32_t magnitude;
        int32_t duration;
        int32_t amplitude[4];
        uint8_t *frame;
        uint8_t ownFrame[20];
        int32_t pos[3];
        int32_t hasParent;
    } CameraShake;
    typedef struct { int32_t v[4]; } Vec4;
    extern void EGSFrameSetPosition_l(void *frame, int mode, int32_t *pos) __asm__("EGSFrameSetPosition");
    extern int EGSListFind_l(void *list, int key, void *item) __asm__("EGSListFind");
    extern void *EGSListAdd_l(void *list, void *item) __asm__("EGSListAdd");
    CameraShake *s;
    int i;

    if (magnitude == 0 || duration == 0 || amplitude == 0) {
        return;
    }
    if (magnitude < 0 && shake == 0) {
        return;
    }
    s = 0;
    if (shake != 0) {
        s = (CameraShake *)shake;
    } else {
        for (i = 0; i < 5; i++) {
            CameraShake *e = (CameraShake *)(cam + 4992 + i * 68);
            if (!e->active) {
                s = e;
                break;
            }
            if (s == 0 || e->magnitude < s->magnitude) {
                s = e;
            }
        }
    }
    s->active = 1;
    s->magnitude = magnitude;
    s->duration = duration;
    *(Vec4 *)s->amplitude = *(Vec4 *)amplitude;
    if (frame != 0) {
        s->frame = frame;
    } else if (position != 0) {
        s->frame = s->ownFrame;
        if (s->hasParent == 0) {
            s->pos[0] = position[0];
            s->pos[1] = -position[1];
            s->pos[2] = position[2];
        } else {
            EGSFrameSetPosition_l(s->ownFrame, 0, position);
        }
    } else {
        s->frame = 0;
    }
    if (!EGSListFind_l(cam + 4988, 0, s)) {
        *(void **)(cam + 4988) = EGSListAdd_l(cam + 4988, s);
    }
}

/* SF3 unit: game_camera_shake_stop | GameCameraShakeStop */
#include "sf3/recovered.h"

/* GameCameraShakeStop: SYPHON.MAP name (SF2 positional + byte-identical to SF2). Clears the shake's active word (+4). */
void GameCameraShakeStop(uint8_t *shake)
{
    *(int32_t *)(shake + 4) = 0;
}
/* SF3 unit: i_game_camera_find_first_fixed_cam_with_matching_camera_mode | iGameCameraFindFirstFixedCamWithMatchingCameraMode */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/core_round9.c with the SF3 camera offset (0x14a0->0x14ec); names from the SF2 SYPHON.MAP. */

uint8_t *iGameCameraFindFirstFixedCamWithMatchingCameraMode(const uint8_t *camera,
                                                            uint32_t mode)
{
    uint8_t *node = (uint8_t *)(uintptr_t)*(const uint32_t *)(camera + 0x14ec);
    while (node) {
        uint8_t *fixed = (uint8_t *)(uintptr_t)*(const uint32_t *)node;
        if (*(uint32_t *)fixed == mode)
            return fixed;
        node = (uint8_t *)(uintptr_t)*(uint32_t *)(node + 8);
    }
    return 0;
}
/* SF3 unit: camera_fixed_entry | iGameCameraFindFixedCamListEntry */
#include "sf3/recovered.h"

uint8_t *iGameCameraFindFixedCamListEntry(const uint8_t *camera, uint32_t mode,
                                          const uint8_t *frame, SfAddress wanted)
{
    register uint8_t *entry __asm__("$9") =
        (uint8_t *)(uintptr_t)*(const volatile SfAddress *)(camera + 0x14ec);
    if (!frame && !wanted) {
        return 0;
    }
    while (entry) {
        SfAddress candidate = *(const SfAddress *)entry;
        if (candidate == wanted) {
            return entry;
        }
        if (!wanted && *(const uint32_t *)(uintptr_t)candidate == mode) {
            register uint32_t same __asm__("$8") =
                *(const uint32_t *)((uintptr_t)candidate + 0x18) ==
                    *(const uint32_t *)(frame + 0x14) &&
                *(const uint32_t *)((uintptr_t)candidate + 0x1c) ==
                    *(const uint32_t *)(frame + 0x18) &&
                *(const uint32_t *)((uintptr_t)candidate + 0x20) ==
                    *(const uint32_t *)(frame + 0x1c);
            register uint32_t comparison __asm__("$2") = same;
            /* Retain equality materialization and delay-slot copies. */
            __asm__("" : "=r"(comparison) : "0"(comparison), "r"(same));
            if (comparison) {
                return entry;
            }
        }
        entry = (uint8_t *)(uintptr_t)*(const SfAddress *)(entry + 8);
    }
    return entry;
}

/* SF3 unit: i_game_camera_handle_fixed_cam | iGameCameraHandleFixedCam */
#include "sf3/recovered.h"

/* iGameCameraHandleFixedCam: name from the SF2 prototype SYPHON.MAP (positional, SF2 size 264 =
 * SF3 size). Parameter names are guesses. */
typedef struct FixedCamNode {
    int32_t *data;
    int32_t pad;
    struct FixedCamNode *next;
} FixedCamNode;

extern uint8_t iGameCameraAddFixedCam(uint8_t *cam, int id, int arg, int32_t *entry);
extern uint8_t iGameCameraRemoveFixedCam(uint8_t *cam, int id, int arg, int32_t *entry);

uint8_t iGameCameraHandleFixedCam(uint8_t *cam, uint8_t *active, int id, int arg, int32_t **entry)
{
    FixedCamNode *n;
    int32_t *data;

    if (*active && iGameCameraAddFixedCam(cam, id, arg, *entry))
        goto found;
    if (*active)
        return 0;
    if (!iGameCameraRemoveFixedCam(cam, id, arg, *entry))
        return 0;
found:
    if (!*active) {
        for (n = *(FixedCamNode **)(cam + 5356); n != NULL; n = n->next) {
            data = n->data;
            if (*data == id)
                goto matched;
        }
    }
done:
    return 1;
matched:
    *active = 1;
    *entry = data;
    goto done;
}
/* SF3 unit: i_game_camera_add_fixed_cam | iGameCameraAddFixedCam */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_game_camera_add_fixed_cam.c with SF3 field offsets/constants (5284->5360, 5280->5356); names from the SF2 SYPHON.MAP. */

int iGameCameraAddFixedCam(uint8_t *camera, int id, int *data, int *entry)
{
    struct fixed { int w[8]; };
    struct slot { int id; struct fixed data; };
    struct slot *e = 0;
    int i;
    if (!data)
        return 0;
    if (entry)
        e = (struct slot *)entry;
    else {
        for (i = 0; i < 4; i++) {
            struct slot *p = (struct slot *)(camera + 5360 + i * 36);
            if (p->id == -1) {
                e = p;
                break;
            }
        }
    }
    if (!e)
        return 0;
    if (iGameCameraFindFixedCamListEntry(camera, id, (uint8_t *)data, (SfAddress)entry))
        return 0;
    e->id = id;
    e->data = *(struct fixed *)data;
    *(SfAddress *)(camera + 5356) = EGSListAdd((SfAddress *)(camera + 5356), (uint32_t)e);
    return 1;
}

/* SF3 unit: i_game_camera_remove_fixed_cam | iGameCameraRemoveFixedCam */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_game_camera_remove_fixed_cam.c with SF3 field offsets/constants (5280->5356); names from the SF2 SYPHON.MAP. */

int iGameCameraRemoveFixedCam(uint8_t *camera, uint32_t mode, const uint8_t *frame, SfAddress wanted)
{
    uint8_t *entry = iGameCameraFindFixedCamListEntry(camera, mode, frame, wanted);
    if (entry) {
        EGSListRemove((SfAddress *)(camera + 0x14ec), (SfListNode *)entry);
        **(int **)entry = -1;
        return 1;
    }
    return 0;
}

