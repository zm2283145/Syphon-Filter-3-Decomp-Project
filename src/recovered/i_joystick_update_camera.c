/* iJoystickUpdateCamera (SF3 US 0x80053954, 4516 bytes; SF2 SYPHON.MAP name via the SF2 twin 0x800523F4).
 * Per-frame player camera control: sniper zoom buttons (joy+516, CameraShiftTarget), lean/peek (joy+472 states 9-11:
 * LOS override, CameraSetTarget), the camera turn velocity at joy+204..212 from the stick (speed 0x4C000, x1.5 when
 * not aiming/climbing, scaled by the stick angle), its limits (scope zoom / walk / aim) and the along/across
 * approach; ends with iJoystickUpdateTargetAngle, iJoystickAdjustCameraPitchAndDistance, iJoystickAdjustCameraLag.
 * Fresh SF3 C (claude match-main round 23; derived independently, cross-checked against the SF2 matcher-B twin
 * sf2_i_joystick_update_camera.c, same structure). The joystick/camera records are honest struct views used for
 * every access (MEM_IN_STRUCT scheduling as retail). Field and helper names are guesses.
 * FORCED MATCH (8 constructs, marked FORCED below and listed in the manifest row's forced_match): unused
 * address-taken local (frame slot sp+104), address-taking helpers JcScale(&rate) and JcDot(.., &out) keeping
 * rate/along/across in the frame, identical-arm speed selection (keeps retail's dead STATE[12] load and stops CSE
 * folding speed * 3 / 2), three single-use temporaries (sx, active, fov) that only reorder, register hint on anim. */
#include <stdint.h>

typedef struct JcVec { int32_t x, y, z, pad; } JcVec;

typedef struct JcTrack {        /* joy + 160 */
    int32_t dir;                /* +0 */
    int32_t pad4[3];
    JcVec move;                 /* +16 */
    int32_t gain;               /* +32 */
    int32_t pad36[2];
    JcVec vel;                  /* +44 */
} JcTrack;

typedef struct JcStick {        /* joy + 220 */
    int32_t x;                  /* +0 */
    int32_t pad4;
    int32_t z;                  /* +8 */
    int32_t pad12;
    int32_t mx, my, mz;         /* +16 */
    int32_t pad28;
    int32_t gain;               /* +32 */
    int32_t modeA, modeB;       /* +36 */
} JcStick;

typedef struct JcJoy {
    uint8_t port;               /* 0 */
    uint8_t pad1[23];
    unsigned int invert : 1;    /* 24 */
    unsigned int bit1 : 1;
    unsigned int noAuto : 1;
    unsigned int bits3 : 13;
    uint8_t lean;               /* 26 */
    uint8_t pad27[5];
    int32_t btnIn;              /* 32 */
    uint8_t pad36[12];
    int32_t btnOut;             /* 48 */
    uint8_t pad52[108];
    JcTrack track;              /* 160 */
    JcStick stick;              /* 220 */
    uint8_t pad264[208];
    int32_t camMode;            /* 472 */
    int32_t pad476;
    int32_t want, have;         /* 480, 484 */
    int32_t pad488;
    uint32_t facing;            /* 492 */
    uint8_t pad496[20];
    int32_t zoom;               /* 516 */
    int32_t leanTime;           /* 520 */
    uint8_t pad524[5];
    uint8_t moveMode;           /* 529 */
    uint8_t pad530[50];
    uint32_t view;              /* 580 */
    int32_t pad584;
    int32_t aimMode;            /* 588 */
} JcJoy;

typedef struct JcChan {
    int32_t pad0;
    int32_t active;             /* 4 */
    int32_t pad8;
    JcVec zoom;                 /* 12 */
} JcChan;

typedef struct JcCamScratch {   /* camera + 168 */
    int32_t pad0[2];
    JcVec target;               /* +8 */
    int32_t pad24;
    JcVec up;                   /* +28 */
    uint8_t kind;               /* +44 */
} JcCamScratch;

typedef struct JcCam {
    uint8_t pad0[164];
    JcChan *channel;            /* 164 */
    JcCamScratch scratch;       /* 168 */
} JcCam;

extern JcVec D_8010D0A8;
extern uint8_t gMultiPlayerFlag;
extern uint8_t SniperModeHasZoomScope(uint8_t *obj);
extern uint8_t SniperModeHasScope(uint8_t *obj);
extern int32_t EGSDeviceControllerRead(uint8_t **out, uint32_t port);
extern int32_t CameraShiftTarget(JcChan *channel, JcCamScratch *scratch);
extern int32_t CameraSetTarget(uint8_t *channel, JcCamScratch *scratch);
extern void LOSGetGobjLOSTestPoint(uint8_t *obj, JcVec *point);
extern void LOSOverride(JcVec *point, int32_t mode);
extern void CASRequestAction(int32_t id, int32_t action);
extern void iJoystickHandleTransitionToCameraBehindTheBack(uint8_t *obj);
extern int32_t ratan2(int32_t y, int32_t x);
extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
extern void GTEMath_VectorNormal(JcVec *in, JcVec *out);
extern void iJoystickUpdateTargetAngle(uint8_t *obj, JcVec *delta, uint8_t force);
extern void iJoystickAdjustCameraPitchAndDistance(uint8_t *obj);
extern void iJoystickAdjustCameraLag(uint8_t *obj);

extern int abs(int);

#define P(o, n) (*(uint8_t **)((o) + (n)))
#define W(o, n) (*(int32_t *)((o) + (n)))
#define H(o, n) (*(int16_t *)((o) + (n)))
#define VEC(o, n) (*(JcVec *)((o) + (n)))
#define STATE P(obj, 16)
#define FLAGS (*(uint32_t **)(obj + 16))
#define AIMING (joy->moveMode == 1 || dirBit(FLAGS, 1))
#define JC_RUN_SPEED 0x4C000
#define JC_AIM_SPEED 0x4C000
#define JC_SCOPE_SPEED 0x2D000

static inline int32_t dirBit(uint32_t *bits, int32_t idx)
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

static inline int32_t JcSign(int32_t a)
{
    return a > 0 ? 1 : a < 0 ? -1 : 0;
}

static inline int32_t JcMin(int32_t a, int32_t b)
{
    int32_t r = b;

    if (a < r)
        r = a;
    return r;
}

static inline int32_t JcMax(int32_t a, int32_t b)
{
    int32_t r = b;

    if (a > r)
        r = a;
    return r;
}

/* FORCED: takes rate's address only so rate lives in the frame (sp+108) like retail. */
static inline void JcScale(int32_t *v, int32_t a)
{
    *v = *v / 1024 * a / 4096 * 4096;
}

/* FORCED: returns through a pointer only so along/across live in the frame (sp+160/164) like retail. */
static inline void JcDot(JcVec *a, JcVec *b, int32_t *out)
{
    *out = EGSMathFIXMul(a->x, b->x) + EGSMathFIXMul(a->y, b->y) + EGSMathFIXMul(a->z, b->z);
}

int32_t iJoystickUpdateCamera(uint8_t *obj)
{
    JcVec ang, move;
    uint8_t *ctrl;
    JcJoy *joy;
    JcCam *cam;
    JcTrack *track;
    JcStick *stick;
    uint8_t *ch;
    JcChan *chan;
    uint8_t scope;
    int32_t speed, rate, along, across, a, cap, sx, sz, active, fov;
    /* FORCED: register hint - global-alloc priority tie gives scope s6 and anim s7; retail has anim in s6. */
    register int32_t anim __asm__("$22");
    uint8_t aiming, first, force, crouch;

    aiming = 0;
    joy = (JcJoy *)P(P(obj, 32), 244);
    cam = (JcCam *)P(P(obj, 32), 248);
    move = D_8010D0A8;
    track = &joy->track;
    stick = &joy->stick;
    if (AIMING)
        aiming = 1;
    force = 0;
    crouch = 0;
    scope = joy->view == 4;
    first = joy->view < 2;
    anim = W(P(obj, 32), 540);
    if (anim == 5 || anim == 8 || anim == 9)
        crouch = 1;
    if (joy->have != joy->want) {
        track->vel.x = 0;
        track->vel.y = 0;
        track->vel.z = 0;
    }
    if (SniperModeHasZoomScope(obj)) {
        EGSDeviceControllerRead(&ctrl, joy->port);
        if (dirBit((uint32_t *)(ctrl + 4), joy->btnIn)) {
            if (joy->zoom > 0)
                joy->zoom = 0;
            else
                joy->zoom = JcMax(joy->zoom - 45, -45);
        } else if (dirBit((uint32_t *)(ctrl + 4), joy->btnOut)) {
            if (joy->zoom < 0)
                joy->zoom = 0;
            else
                joy->zoom = JcMin(joy->zoom + 45, 45);
        } else {
            joy->zoom = 0;
        }
        cam->scratch.target.x = joy->zoom;
        cam->scratch.kind = 1;
        CameraShiftTarget(cam->channel, &cam->scratch);
    } else {
        joy->zoom = 0;
    }
    {
    JcVec vel, los, view;
    int32_t spare;

    /* FORCED: spare is never used; taking its address reserves the retail frame slot sp+104 before rate (sp+108). */
    (void)&spare;

    if (joy->camMode == 9 || joy->camMode == 10 || joy->camMode == 11) {
        vel = D_8010D0A8;
        LOSGetGobjLOSTestPoint(obj, &los);
        /* FORCED (publisher r10): re-derived from obj while cam holds the same pointer; **(uint8_t ***)cam is not exact. */
        ch = *(uint8_t **)*(uint8_t **)P(P(obj, 32), 248);
        view.x = W(ch, 20);
        view.y = W(ch, 24);
        view.z = W(ch, 28);
        view.y = -view.y;
        los.x = view.x;
        los.z = view.z;
        a = abs(joy->leanTime);
        /* FORCED (publisher r10): W(P(obj, 32), 540) re-read while anim holds it; anim == 9 is not exact. */
        if (a == 0 || gMultiPlayerFlag || W(P(obj, 32), 540) == 9)
            LOSOverride(0, -1);
        else if (a > 0 && a < 20)
            LOSOverride(&los, 0);
        else
            LOSOverride(&los, 1);
        if (joy->lean == 1) {
            if (gMultiPlayerFlag) {
                CASRequestAction(H(obj, 2), 136);
            } else {
                vel.x = 128;
                if (joy->leanTime <= 0)
                    joy->leanTime = 1;
                else if (joy->leanTime < 20)
                    joy->leanTime++;
            }
        } else if (joy->lean == 2) {
            if (gMultiPlayerFlag) {
                CASRequestAction(H(obj, 2), 135);
            } else {
                vel.x = -128;
                if (joy->leanTime >= 0)
                    joy->leanTime = -1;
                else if (joy->leanTime > -20)
                    joy->leanTime--;
            }
        } else {
            vel.x = 0;
            joy->leanTime = 0;
            if (gMultiPlayerFlag && (dirBit(FLAGS, 41) || dirBit(FLAGS, 40)))
                CASRequestAction(H(obj, 2), 137);
        }
        if (joy->leanTime) {
            move.x = 1;
            move.y = 0;
            move.z = 0;
            cam->scratch.target = vel;
            cam->scratch.up = move;
            cam->scratch.kind = 0;
            CameraSetTarget((uint8_t *)cam->channel + 648, &cam->scratch);
        }
    } else {
        joy->leanTime = 0;
        LOSOverride(0, -1);
        if (gMultiPlayerFlag && (dirBit(FLAGS, 41) || dirBit(FLAGS, 40)))
            CASRequestAction(H(obj, 2), 137);
    }
    iJoystickHandleTransitionToCameraBehindTheBack(obj);
    if (SniperModeHasScope(obj)) {
        speed = JC_SCOPE_SPEED;
        rate = speed;
    } else {
        if (!scope && first) {
            /* FORCED: both arms set the same value (JC_AIM_SPEED == JC_RUN_SPEED); the deleted compare leaves retail's dead
             * STATE[12] load and the join keeps CSE from folding speed * 3 / 2. */
            if (AIMING && (STATE[12] == 1 || STATE[12] == 2 || STATE[12] == 9))
                speed = JC_AIM_SPEED;
            else
                speed = JC_RUN_SPEED;
            if (STATE[12] != 10 && !dirBit(FLAGS, 15) && STATE[12] != 12 && STATE[12] != 7 && !dirBit(FLAGS, 13) && STATE[12] != 4 && !dirBit(FLAGS, 12))
                speed = speed * 3 / 2;
        } else {
            speed = JC_RUN_SPEED;
        }
        rate = speed;
        if (stick->mx || stick->my || stick->mz) {
            if (STATE[12] == 10 || dirBit(FLAGS, 15) || STATE[12] == 12 || STATE[12] == 7 || dirBit(FLAGS, 13) || (STATE[12] == 1 && AIMING)) {
                if (abs(stick->mz) >= 2634 && (!(W(P(obj, 12), 340) & 0x2000000) || !stick->mx))
                    rate = 0;
            } else if (STATE[12] == 4 || dirBit(FLAGS, 12)) {
                rate = 0;
            } else if (joy->aimMode == 3 || !aiming) {
                sx = stick->x; /* FORCED: single-use temporary; loads stick->x before the facing test as retail */
                sz = stick->z;
                if (joy->facing >= 2)
                    sz = -sz;
                a = abs(ratan2(sx, sz));
                if (stick->modeA == 0 || stick->modeA == 2 || stick->modeB == 0 || stick->modeB == 2) {
                    if (joy->aimMode == 3) {
                        if (a <= 284 || a >= 1764)
                            a = 0;
                        else
                            a -= 284;
                    } else {
                        a -= 227;
                        a = JcMax(a, 0);
                    }
                }
                a = JcMin(a, 1024);
                JcScale(&rate, a);
            }
        }
    }
    if (scope)
        rate = EGSMathFIXMul(rate, track->gain);
    else
        rate = EGSMathFIXMul(rate, stick->gain);
    if ((stick->modeA == 0 || stick->modeB == 0 || stick->modeA == 2 || stick->modeB == 2) && !aiming && first
        && joy->aimMode != 3 && !joy->noAuto) {
        track->vel.z = 0;
        track->vel.x = JcSign(track->dir) * rate;
    } else {
        JcVec limits, dir, side;

        if (scope) {
            if (SniperModeHasScope(obj)) {
                chan = cam->channel;
                limits.y = 294;
                active = chan->active; /* FORCED: single-use temporary; reads the zoom flag between the limits stores */
                limits.z = 4096;
                if (active == 0)
                    limits.x = chan->zoom.x;
                else
                    limits = chan->zoom;
                fov = limits.x; /* FORCED: single-use temporary; loads limits.x first (retail register order) */
                limits.y = limits.y * fov / 827;
            } else if (anim == 7) {
                limits.y = 256;
                limits.z = 3072;
            } else if (crouch) {
                limits.y = 341;
                limits.z = 4096;
            } else {
                limits.y = 128;
                limits.z = 614;
            }
        } else if (AIMING && (STATE[12] == 1 || STATE[12] == 2 || STATE[12] == 9)) {
            if (dirBit(FLAGS, 36)) {
                limits.y = 4096;
                limits.z = 4096;
            } else {
                limits.y = 409;
                limits.z = 4096;
            }
        } else {
            limits.y = 307;
            limits.z = 4096;
        }
        limits.y = JcMin(limits.y, 4096);
        limits.z = JcMin(limits.z, 4096);
        cap = limits.z;
        limits.y = EGSMathFIXMul(limits.y, rate);
        limits.z = EGSMathFIXMul(limits.z, speed);
        if (rate && limits.y < 61)
            limits.y = 61;
        if (speed && limits.z < 61)
            limits.z = 61;
        vel = track->vel;
        dir = track->move;
        if (!dir.x && !dir.y && !dir.z && (vel.x || vel.y || vel.z)) {
            GTEMath_VectorNormal(&vel, &dir);
            dir.x = -dir.x;
            dir.y = -dir.y;
            dir.z = -dir.z;
        }
        side.x = dir.z;
        side.y = 0;
        side.z = -dir.x;
        JcDot(&vel, &dir, &along);
        JcDot(&vel, &side, &across);
        if (along > rate)
            along = JcMax(along - limits.z, rate);
        else if (along >= 0)
            along = JcMin(along + limits.y, rate);
        else if (cap < 4096)
            along = JcMin(along + limits.z, limits.y);
        else
            along = limits.y;
        if (across > 0)
            across = JcMax(across - limits.y, 0);
        else if (across < 0)
            across = JcMin(across + limits.y, 0);
        dir.x = EGSMathFIXMul(dir.x, along);
        dir.y = EGSMathFIXMul(dir.y, along);
        dir.z = EGSMathFIXMul(dir.z, along);
        side.x = EGSMathFIXMul(side.x, across);
        side.y = EGSMathFIXMul(side.y, across);
        side.z = EGSMathFIXMul(side.z, across);
        track->vel.x = dir.x + side.x;
        track->vel.y = dir.y + side.y;
        track->vel.z = dir.z + side.z;
    }
    }
    ang.x = track->vel.z;
    ang.y = track->vel.x;
    ang.z = 0;
    if (abs(ang.x) > 4096)
        ang.x = ang.x / 4096;
    else
        ang.x = JcSign(ang.x);
    if (abs(ang.y) > 4096)
        ang.y = ang.y / 4096;
    else
        ang.y = JcSign(ang.y);
    if (!joy->invert)
        ang.x = -ang.x;
    if (joy->facing == 3) {
        ang.y = 2048;
        force = 1;
    }
    iJoystickUpdateTargetAngle(obj, &ang, force);
    iJoystickAdjustCameraPitchAndDistance(obj);
    iJoystickAdjustCameraLag(obj);
    return 1;
}
