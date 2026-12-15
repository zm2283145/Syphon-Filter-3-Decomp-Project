/* SF3 unit: i_joystick_update_strafe_state | iJoystickUpdateStrafeState */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80052ABC (476 bytes). iJoystickUpdateStrafeState: SF2 prototype SYPHON.MAP name (0x8004F248, unique best
 * opcode-shape twin, ratio 1.000). Port of SF2 iJoystickUpdateStrafeState (zm2283145/Syphon-Filter-2-Decomp-Project
 * branch claude/sf2-match-main cced30b, src/recovered/sf2_claude_main_r10.c, SF2 0x8005155C, 476 bytes, all opcodes
 * equal) with the SF3 layout shift only: the strafe state block is player-info +0xF4 (SF2 +0xDC). One documented
 * register hint (st in $9), as in SF2. records the previous strafe state (+0x1F0) and picks the new one (+0x1F4):
 * unless the controller type (+12 of the pad block) is 8, scans the first three of four 28-byte stick records for a
 * non-zero direction (bit 7 of each word cleared on a stack copy through the tagged bit-array macro) with a non-zero
 * vector, then sets 1 (found, or mode 3/4), the mode itself (2) or 3 when the strafe mode byte (+0x1A) is set;
 * otherwise keeps a 2/3 state for pad types 1/2 when nothing was found, else clears it. The register-asm hint on st
 * ($9) emits no instruction; it keeps the state block in t1 as retail does */
void iJoystickUpdateStrafeState(uint8_t *joy)
{
    #define BIT_CLEAR(ptr, idx) { \
            uint32_t *bits_ = (uint32_t *)(ptr); \
            int32_t index_ = (idx); \
            int32_t word_; \
            uint32_t mask_; \
            uint32_t tag_ = (uint32_t)bits_ & 3; \
            if (tag_) { \
                index_ += tag_ << 3; \
                bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
            } \
            word_ = index_ >> 5; \
            mask_ = 1 << (index_ & 0x1f); \
            bits_[word_] &= ~mask_; \
        }
    /* Register hint: retail keeps the strafe state block in t1. */
    register uint8_t *st __asm__("$9") = *(uint8_t **)(*(uint8_t **)(joy + 0x20) + 0xF4);
    uint8_t found;
    int32_t i;
    int32_t *base;
    uint8_t mode;

    *(int32_t *)(st + 0x1F0) = *(int32_t *)(st + 0x1F4);
    found = 0;
    base = *(int32_t **)(st + 0x60);
    if ((*(uint8_t **)(joy + 0x10))[0xC] != 8) {
        for (i = 0; i < 4; i++) {
            int32_t *e = &base[i * 7];
            int32_t a = e[0], b = e[1];
            BIT_CLEAR(&a, 7);
            BIT_CLEAR(&b, 7);
            if (i != 3 && (a != 0 || b != 0) && (e[2] != 0 || e[3] != 0 || e[4] != 0)) {
                found = 1;
                break;
            }
        }
        mode = st[0x1A];
        if (mode != 0) {
            if (found || mode == 3 || mode == 4)
                *(int32_t *)(st + 0x1F4) = 1;
            else if (mode == 2)
                *(int32_t *)(st + 0x1F4) = mode;
            else
                *(int32_t *)(st + 0x1F4) = 3;
            return;
        }
        if (!found) {
            uint8_t c = (*(uint8_t **)(joy + 0x10))[0xC];
            if ((c == 1 || c == 2) && (*(int32_t *)(st + 0x1F4) == 2 || *(int32_t *)(st + 0x1F4) == 3))
                return;
        }
    }
    *(int32_t *)(st + 0x1F4) = 0;
}

/* SF3 unit: joystick_look_state | iJoystickUpdateLookState */
#include "sf3/recovered.h"

void iJoystickUpdateLookState(const uint8_t *object)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    uint8_t *input =
        (uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0xf4);
    *(uint32_t *)(input + 0x1f8) = 0;
}

/* SF3 unit: i_joystick_convert_xz_camera_relative_vector | iJoystickConvertBetweenXZCameraRelativeVectorAndXZWorldVector */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/sf2_joystick_camera_basis.c,
 * blob 0585eca8da68454aabf04aaf1f101f623c42d498.
 * MIT License, Copyright (c) 2026 Timur Gagiev.
 * See plasma_run.c for the full notice covering both adaptations.
 */
#include "sf3/recovered.h"

void iJoystickConvertBetweenXZCameraRelativeVectorAndXZWorldVector(
    uint8_t *context, int32_t *local, int32_t *world, uint32_t mode)
{
    struct {
        int32_t x[4], y[4], z[4];
        volatile int16_t rotation[9];
        uint8_t pad[14];
    } scratch;
    register int32_t *input __asm__("$18") = local;
    register int32_t *output __asm__("$19") = world;
    register uint32_t direction __asm__("$16") = mode;
    register const volatile uint16_t *matrix __asm__("$2");
    register int32_t xX __asm__("$7");
    register int32_t yX __asm__("$6");
    register int32_t zX __asm__("$10");
    register int32_t xY __asm__("$5");
    register int32_t yY __asm__("$8");
    register int32_t zY __asm__("$9");
    register int32_t xZ __asm__("$4");
    register int32_t yZ __asm__("$3");
    register int32_t zZ __asm__("$2");
    register int32_t *xAxis __asm__("$6");
    register int32_t threshold __asm__("$5");
    register uint32_t finalMode __asm__("$3");

    __asm__ ("" : "=r"(input), "=r"(output), "=r"(direction)
                : "0"(input), "1"(output), "2"(direction));
    if ((uint8_t)direction == 1) {
        if (!input[0] && !input[2]) {
            output[0] = 0;
            output[1] = 0;
            output[2] = 0;
            return;
        }
    }
    if ((uint8_t)direction == 0 && !output[0] && !output[2]) {
        input[0] = 0;
        input[1] = 0;
        input[2] = 0;
        return;
    }

    matrix = **(const volatile uint16_t ***)context;
    __asm__ ("" : "=r"(matrix) : "0"(matrix));
#define SAVE_HALFWORD(v, i) do { \
        scratch.rotation[i] = v; \
        v = (uint32_t)v << 16; \
        __asm__ ("" : "=r"(v) : "0"(v) : "memory"); \
    } while (0)
    xX = matrix[0];
    SAVE_HALFWORD(xX, 0);
    yX = matrix[1];
    xX >>= 16;
    yX = -yX;
    SAVE_HALFWORD(yX, 1);
    zX = matrix[2];
    yX >>= 16;
    SAVE_HALFWORD(zX, 2);
    xY = matrix[3];
    zX >>= 16;
    xY = -xY;
    SAVE_HALFWORD(xY, 3);
    yY = matrix[4];
    xY >>= 16;
    SAVE_HALFWORD(yY, 4);
    zY = matrix[5];
    yY >>= 16;
    zY = -zY;
    SAVE_HALFWORD(zY, 5);
    xZ = matrix[6];
    zY >>= 16;
    SAVE_HALFWORD(xZ, 6);
    yZ = matrix[7];
    xZ >>= 16;
    yZ = -yZ;
    SAVE_HALFWORD(yZ, 7);
    zZ = matrix[8];
    yZ >>= 16;
    __asm__ ("" : "=r"(zZ), "=r"(yZ) : "0"(zZ), "1"(yZ));

    scratch.y[0] = yX;
    xAxis = scratch.x;
    __asm__ ("" : "=r"(xAxis) : "0"(xAxis));
    *(volatile int32_t *)&scratch.x[1] = xY;
    if (xY < 0)
        xY = -xY;
    threshold = xY < 2896;
    __asm__ ("" : "=r"(threshold) : "0"(threshold) : "memory");
    scratch.x[0] = xX;
    scratch.x[2] = xZ;
    scratch.y[1] = yY;
    scratch.y[2] = yZ;
    scratch.z[0] = zX;
    scratch.z[1] = zY;
    __asm__ ("" : : : "memory");
    SAVE_HALFWORD(zZ, 8);
    scratch.z[2] = zZ >> 16;
#undef SAVE_HALFWORD
    if (!threshold) {
        __asm__ ("" : : : "$5");
        if (zY != 0) {
            scratch.z[1] = 0;
            GTEMath_VectorNormal((uint32_t *)scratch.z, (uint32_t *)scratch.z);
        }
        scratch.x[1] = 0;
        scratch.x[0] = scratch.z[2];
        scratch.x[2] = -scratch.z[0];
    } else {
        if (*(volatile int32_t *)&scratch.x[1] != 0) {
            scratch.x[1] = 0;
            GTEMath_VectorNormal((uint32_t *)xAxis, (uint32_t *)xAxis);
        }
        scratch.z[1] = 0;
        scratch.z[0] = -scratch.x[2];
        scratch.z[2] = scratch.x[0];
    }
    finalMode = (uint8_t)direction;
    __asm__ ("" : "=r"(finalMode) : "0"(finalMode));
    if (finalMode == 1) {
        register int32_t next __asm__("$4");
        register int32_t scale __asm__("$5");
        register int32_t product __asm__("$2");
        product = EGSMathFIXMul(scratch.x[0], input[0]);
        next = scratch.x[1];
        scale = input[0];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        scratch.x[0] = product;
        product = EGSMathFIXMul(next, scale);
        next = scratch.x[2];
        __asm__ ("" : "=r"(next), "=r"(product) : "0"(next), "1"(product));
        scratch.x[1] = product;
        product = EGSMathFIXMul(next, input[0]);
        next = scratch.z[0];
        __asm__ ("" : "=r"(next), "=r"(product) : "0"(next), "1"(product));
        scratch.x[2] = product;
        product = EGSMathFIXMul(next, input[2]);
        next = scratch.z[1];
        scale = input[2];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        scratch.z[0] = product;
        product = EGSMathFIXMul(next, scale);
        next = scratch.z[2];
        __asm__ ("" : "=r"(next), "=r"(product) : "0"(next), "1"(product));
        scratch.z[1] = product;
        product = EGSMathFIXMul(next, input[2]);
        scratch.z[2] = product;
        output[0] = scratch.x[0] + scratch.z[0];
        output[1] = scratch.x[1] + scratch.z[1];
        output[2] = scratch.x[2] + scratch.z[2];
    } else {
        register int32_t x __asm__("$16");
        register int32_t y __asm__("$17");
        register int32_t product __asm__("$2");
        register int32_t next __asm__("$4");
        register int32_t scale __asm__("$5");
        int32_t z;
        product = EGSMathFIXMul(output[0], scratch.x[0]);
        next = output[1];
        scale = scratch.x[1];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        x = product;
        product = EGSMathFIXMul(next, scale);
        next = output[2];
        scale = scratch.x[2];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        y = product;
        z = EGSMathFIXMul(next, scale);
        x += y;
        x += z;
        input[0] = x;
        input[1] = 0;
        product = EGSMathFIXMul(output[0], scratch.z[0]);
        next = output[1];
        scale = scratch.z[1];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        x = product;
        product = EGSMathFIXMul(next, scale);
        next = output[2];
        scale = scratch.z[2];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        y = product;
        z = EGSMathFIXMul(next, scale);
        x += y;
        x += z;
        input[2] = x;
    }
}

/* SF3 unit: joystick_run_animation | iJoystickGobjIsInRegularOrFallingRunAnimation */
#include "sf3/recovered.h"

int32_t iJoystickGobjIsInRegularOrFallingRunAnimation(uint8_t *object)
{
    uint8_t *animation = *(uint8_t **)(object + 0x10);
    uint32_t type = animation[0x0c];
    register int32_t result __asm__("$5") = 0;
    register uint32_t one __asm__("$6") = 1;

    if (type == one || type == 10) {
        register uintptr_t aligned __asm__("$4") = (uintptr_t)animation;
        register int32_t bit __asm__("$3") = 3;
        uint32_t offset = aligned & 3;
        int32_t word_index;
        uint32_t word;
        if (offset) {
            register uint32_t shifted __asm__("$2") = offset << 3;
            __asm__ volatile ("" : "+r" (shifted));
            bit = shifted + 3;
            aligned &= ~(uintptr_t)3;
        }
        word_index = bit >> 5;
        bit &= 31;
        word = *(uint32_t *)(aligned + word_index * 4);
        if (word & (one << bit))
            result = 1;
    }
    return result;
}

/* SF3 unit: i_joystick_update_movement | iJoystickUpdateMovement */
/* iJoystickUpdateMovement (SF3 US 0x80053064, 2288 bytes).
 * Player stick -> movement mode: builds the camera-relative move vector (stick, analog run animation or none),
 * stores it at joy+708, chooses the movement mode (6 walk/none, 7 run, 8, 9/10 sidle) from the animation state,
 * facing dot product and joy state words, registers it with MovementGobjRegisterCharacterMovement and ramps the
 * run speed at joy+524. Name from the SF2 counterpart iJoystickUpdateMovement (SF2 0x8004F7F0, same callees).
 * Fresh SF3 C (claude match-main rounds 18-19). FORCED MATCH (2 constructs, marked FORCED below and listed in the manifest
 * row's forced_match): JmFlip(&dot) takes dot's address only to keep it in the frame, and reads the facing word through
 * the JmJoy struct view (a second access form for joy+492) only for scheduling. No register hints, asm statements,
 * volatile or extra flags. The angle/matrix temporaries are block-scoped locals (gcc shares their frame slots itself).
 * Notes: dirBit is the SF2/SF3 state bit test with the pointer and index parameters modified in place; the joy[529]
 * switch lists case 6 with the default.
 */
#include <stdint.h>

typedef struct JmVec { int32_t x, y, z, pad; } JmVec;
typedef struct JmSVec { int16_t x, y, z, pad; } JmSVec;
typedef struct JmMat { int16_t m[3][3]; int32_t t[3]; } JmMat;

extern JmVec D_8010D0A8;
extern void *memset(void *p, int c, unsigned int n);
extern void RotMatrixYXZ(JmSVec *r, JmMat *m);
extern void iJoystickConvertBetweenXZCameraRelativeVectorAndXZWorldVector(uint8_t *camera, JmVec *in, JmVec *out, int32_t mode);
extern uint8_t iJoystickGobjIsInRegularOrFallingRunAnimation(uint8_t *obj);
extern void GTEMath_VectorNormal(JmVec *in, JmVec *out);
extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
extern void CASRequestAction(int32_t id, int32_t action);
extern void MovementGobjRegisterCharacterMovement(uint8_t *obj, JmVec *move, int32_t mode);
extern uint8_t JoystickIsDirInputDeactivated(uint8_t *obj);

extern int abs(int);

#define P(o, n) (*(uint8_t **)((o) + (n)))
#define W(o, n) (*(int32_t *)((o) + (n)))
#define U(o, n) (*(uint32_t *)((o) + (n)))
#define H(o, n) (*(int16_t *)((o) + (n)))
#define VEC(o, n) (*(JmVec *)((o) + (n)))
#define STATE P(obj, 16)
#define FLAGS (*(uint32_t **)(obj + 16))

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

static inline int32_t JmDot(JmVec *a, JmVec *b)
{
    return EGSMathFIXMul(a->x, b->x) + EGSMathFIXMul(a->y, b->y) + EGSMathFIXMul(a->z, b->z);
}

/* FORCED: JmJoy is a second access form for the facing word (joy+492, read elsewhere as U(joy, 492)); the struct view
 * (MEM_IN_STRUCT) lets the load schedule above the dot store as in retail. U(joy, 492) here: 2292 bytes. */
typedef struct JmJoy { uint8_t pad[492]; uint32_t facing; } JmJoy;

/* FORCED: takes the address of dot only so dot lives in the frame (sw/negu/sw/lw at sp+144 like retail);
 * 'if (U(joy, 492) >= 2) dot = -dot;' gives 2296 bytes. */
static inline void JmFlip(int32_t *v, uint8_t *joy)
{
    if (((JmJoy *)joy)->facing >= 2)
        *v = -*v;
}

int32_t iJoystickUpdateMovement(uint8_t *obj)
{
    JmVec move, dir, stick, drift, rot;
    uint8_t *joy, *camera, *track;
    int32_t speed, arm;
    uint32_t mode;
    uint8_t prev, type, back;

    arm = 0;
    joy = P(P(obj, 32), 244);
    camera = P(P(obj, 32), 248);
    move = D_8010D0A8;
    prev = joy[529];
    track = joy + 100;
    if (!obj || !P(obj, 12) || !W(P(obj, 12), 344))
        return 0;
    {
    JmVec spin;

    spin.x = W(P(obj, 12), 208) / 4096;
    spin.y = W(P(obj, 12), 212) / 4096;
    spin.z = W(P(obj, 12), 216) / 4096;
    rot.x = (W(P(obj, 12), 192) + spin.x) & 0xfff;
    if (rot.x > 2048)
        rot.x -= 4096;
    rot.y = (W(P(obj, 12), 196) + spin.y) & 0xfff;
    if (rot.y > 2048)
        rot.y -= 4096;
    rot.z = (W(P(obj, 12), 200) + spin.z) & 0xfff;
    if (rot.z > 2048)
        rot.z -= 4096;
    }
    {
    JmSVec angles, tmp;
    JmMat matrix;

    memset(&tmp, 0, sizeof(JmSVec));
    tmp.x = rot.x;
    tmp.y = rot.y;
    tmp.z = rot.z;
    angles = tmp;
    RotMatrixYXZ(&angles, &matrix);
    dir.x = matrix.m[0][2];
    dir.y = matrix.m[1][2];
    dir.z = matrix.m[2][2];
    }
    stick = VEC(joy, 116);
    drift = VEC(joy, 236);
    if (STATE[12] == 8) {
        move = VEC(joy, 116);
        speed = W(joy, 132);
    } else if (W(joy, 116) || W(joy, 120) || W(joy, 124)) {
        iJoystickConvertBetweenXZCameraRelativeVectorAndXZWorldVector(camera, (JmVec *)(track + 16), &move, 1);
        speed = W(track, 32);
    } else if (W(joy, 524) > 0 && iJoystickGobjIsInRegularOrFallingRunAnimation(obj)) {
        uint8_t *a = P(P(obj, 8), 12);

        move.x = H(a, 4);
        move.y = H(a, 10);
        move.z = H(a, 16);
        move.y = -move.y;
        if (move.y) {
            move.y = 0;
            GTEMath_VectorNormal(&move, &move);
        }
        speed = 4096;
    } else {
        speed = 0;
        move.x = 0;
        move.y = 0;
        move.z = 0;
    }
    H(joy, 708) = move.x;
    H(joy, 710) = move.y;
    H(joy, 712) = move.z;
    if (W(camera, 308) == 10 || (*P(P(obj, 12), 352) == 1 && STATE[12] != 8) || !(move.x || move.y || move.z)) {
        mode = 6;
    } else {
        type = STATE[12];
        if (type == 8) {
            if (abs(stick.z) < 3850)
                mode = 7;
            else
                mode = 6;
        } else if (type == 1 || type == 2 || type == 9 || type == 4 || type == 10 || type == 12) {
            int32_t dot;

            dot = JmDot(&dir, &move);
            JmFlip(&dot, joy);
            back = dot < 3548;
            if (prev == 1 && W(joy, 580) == 0 && ((W(P(obj, 12), 340) & 0x2000000) || (drift.z >= -2633 && drift.z <= 2633)) && drift.x != 0) {
                if (!dirBit(FLAGS, 1))
                    CASRequestAction(H(obj, 2), 6);
                if (drift.x > 0)
                    mode = 10;
                else
                    mode = 9;
            } else if (W(P(obj, 12), 340) & 0x2000000) {
                mode = 6;
            } else if (prev == 1 && W(joy, 580) != 0 && back && !(W(joy, 500) == 2 || W(joy, 500) == 3)) {
                mode = 6;
            } else if (U(joy, 488) >= 2 ? U(joy, 492) < 2 : U(joy, 492) >= 2) {
                mode = 6;
            } else if (H(joy, 92) >= speed || (dirBit(FLAGS, 38) && dirBit(FLAGS, 20))) {
                mode = 7;
                arm = 2;
            } else if (U(joy, 492) < 2) {
                mode = 8;
            } else {
                mode = 7;
                arm = 3;
            }
        } else {
            mode = 6;
        }
    }
    MovementGobjRegisterCharacterMovement(obj, &move, mode);
    joy[528] = prev;
    if (arm == 0) {
        switch (mode) {
        case 7:
            joy[529] = 2;
            break;
        case 8:
            joy[529] = 3;
            break;
        case 6:
        default:
            joy[529] = 1;
            break;
        }
    } else {
        joy[529] = arm;
    }
    if (iJoystickGobjIsInRegularOrFallingRunAnimation(obj)) {
        if (stick.x || stick.y || stick.z) {
            W(joy, 524) += 819;
            W(joy, 524) = speed < W(joy, 524) ? speed : W(joy, 524);
            if (W(joy, 524) > 4096)
                W(joy, 524) = 4096;
        } else if (!JoystickIsDirInputDeactivated(obj)) {
            W(joy, 524) -= 1638;
            if (W(joy, 524) < 0)
                W(joy, 524) = 0;
        } else {
            W(joy, 524) = 0;
        }
    } else {
        int32_t kind = STATE[12];

        if ((kind == 1 || kind == 2) && (dirBit(FLAGS, 2) || (kind == 2 && dirBit(FLAGS, 3))) && U(joy, 492) < 2)
            W(joy, 524) = 1024;
        else
            W(joy, 524) = 0;
    }
    return 1;
}

/* SF3 unit: i_joystick_update_camera | iJoystickUpdateCamera */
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

/* SF3 unit: i_joystick_handle_transition_to_camera_behind_the_back | iJoystickHandleTransitionToCameraBehindTheBack */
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

/* SF3 unit: i_joystick_update_target_angle | iJoystickUpdateTargetAngle */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } Vec;

extern void func_8002FCD0(void *a, void *b);
extern void func_8002FD4C(void *a, void *b);
extern void func_8005584C(uint8_t *js, Vec *ang);
extern void func_800558BC(uint8_t *js, Vec *ang);


void iJoystickUpdateTargetAngle(uint8_t *obj, Vec *delta, uint8_t force)
{
    uint8_t *p = *(uint8_t **)(obj + 0x20);
    uint8_t *js = *(uint8_t **)(p + 0xF4);
    uint8_t *cam = *(uint8_t **)(p + 0xF8);
    auto inline void wrap(int32_t *a);
    auto inline void wrap(int32_t *a) { *a &= 0xFFF; if (*a > 0x800) *a -= 0x1000; }
    Vec ang;
    Vec scale;
    Vec cur;
    int32_t diff;
    int32_t mode;

    cur = *(Vec *)(*(uint8_t **)(obj + 0xC) + 0x80);
    if (*(int32_t *)(js + 0x234) != 0 || *(int32_t *)(js + 0x238) != 0 || *(int32_t *)(js + 0x23C) != 0)
        ang = *(Vec *)(js + 0x224);
    else
        ang = cur;

    mode = *(int32_t *)(js + 0x24C);
    if (mode == 1) {
        if (*(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x8E0) == 0)
            ang.vx = *(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x918);
        else
            ang = *(Vec *)(*(uint8_t **)(cam + 0xA4) + 0x918);
    } else if ((uint32_t)(mode - 2) < 2) {
        scale.vx = 1;
        scale.vy = 1;
        scale.vz = 0;
        *(Vec *)(cam + 0xB0) = *delta;
        *(Vec *)(cam + 0xC4) = scale;
        *(uint8_t *)(cam + 0xD4) = 1;
        func_8002FD4C(*(uint8_t **)(cam + 0xA4) + 0x8DC, cam + 0xA8);
        if (*(int32_t *)(js + 0x24C) == 3) {
            if (*(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x8E0) == 0)
                ang.vx = *(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x918);
            else
                ang = *(Vec *)(*(uint8_t **)(cam + 0xA4) + 0x918);
        } else {
            ang = cur;
        }
    } else if ((uint32_t)(mode - 4) < 2) {
        int32_t sub = *(int32_t *)(js + 0x248);
        if (sub == 1) {
            if ((*(uint8_t *)(js + 0x211) != sub
                 || (uint32_t)(*(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) - 1) >= 2
                 || *(uint8_t *)(cam + 0x129A) != 0)
                && !(*(int32_t *)(js + 0x18) & 4)
                && ((uint32_t)(*(int32_t *)(js + 0x1F4) - 2) >= 2
                    || (*(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) != 1
                        && *(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) != 2
                        && *(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) != 9))) {
                ang = *(Vec *)(*(uint8_t **)(obj + 0xC) + 0x80);
                if (*(uint32_t *)(js + 0x1EC) >= 2) {
                    ang.vy += 0x800;
                    wrap(&ang.vy);
                }
            } else {
                uint8_t *c = *(uint8_t **)(cam + 0xA4);
                if (*(int32_t *)(c + 0x8E0) == 0)
                    ang.vx = *(int32_t *)(c + 0x918);
                else
                    ang = *(Vec *)(c + 0x918);
            }
        } else if (sub == 3) {
            uint8_t *c = *(uint8_t **)(cam + 0xA4);
            if (*(int32_t *)(c + 0x8E0) == 0)
                ang.vx = *(int32_t *)(c + 0x918);
            else
                ang = *(Vec *)(c + 0x918);
        }
        ang.vx += delta->vx;
        wrap(&ang.vx);
        ang.vy += delta->vy;
        wrap(&ang.vy);
        ang.vz += delta->vz;
        wrap(&ang.vz);
        if (*(int32_t *)(js + 0x18) & 4) {
            diff = *(int16_t *)(js + 0x2DC) - ang.vy;
            wrap(&diff);
            if (*(uint8_t *)(js + 0x211) != 1 && diff != 0) {
                int32_t a, b;
                a = diff;
                if (a > 0)
                    a = 1;
                else
                    a >>= 31;
                b = delta->vy;
                if (b > 0)
                    b = 1;
                else
                    b >>= 31;
                if (a == b)
                    goto done;
            }
            *(int32_t *)(js + 0x18) &= ~4;
        done:;
        }
        if (*(int32_t *)(js + 0x24C) == 5) {
            scale.vx = 1;
            scale.vy = 1;
            scale.vz = 0;
            *(Vec *)(cam + 0xB0) = ang;
            *(Vec *)(cam + 0xC4) = scale;
            *(uint8_t *)(cam + 0xD4) = 1;
            func_8002FCD0(*(uint8_t **)(cam + 0xA4) + 0x8DC, cam + 0xA8);
        }
    }
    if (*(int32_t *)(js + 0x24C) != *(int32_t *)(js + 0x248))
        force = 1;
    if (!force)
        func_800558BC(js, &ang);
    else
        func_8005584C(js, &ang);
}

/* SF3 unit: i_joystick_adjust_camera_pitch_and_distance | iJoystickAdjustCameraPitchAndDistance */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_joystick_adjust_camera_pitch_and_distance.c with SF3 field offsets/constants (220->244, 224->248); names from the SF2 SYPHON.MAP. */

void iJoystickAdjustCameraPitchAndDistance(uint8_t *joy)
{
    struct q { int v[4]; };
    struct mv { struct q a; struct q b; };
    extern struct q sf_joystick_camera_move_8010a3f0;
    extern void CameraSetTarget(uint8_t *, uint8_t *);
    extern void CameraSetMoveValue(uint8_t *, uint8_t *, int, uint8_t *);
    uint8_t *p = *(uint8_t **)(joy + 32);
    uint8_t *cam = *(uint8_t **)(p + 248);

    if (*(uint32_t *)(*(uint8_t **)(p + 244) + 492) >= 2
        && (*(int *)(cam + 308) == 0 || *(int *)(cam + 308) == 3)) {
        uint8_t *move;
        uint8_t *ref;
        int dist;
        GameCameraCurrentModeGetDefaultDistance(cam, (uint32_t *)&dist);
        move = cam + 168;
        ref = *(uint8_t **)(cam + 164) + 1944;
        dist /= 2;
        *(int *)(move + 8) = dist;
        move[44] = 0;
        CameraSetTarget(ref, move);
    }
    if (*(int *)(cam + 308) == 0) {
        uint8_t *move = cam + 168;
        struct mv m;
        m.a = sf_joystick_camera_move_8010a3f0;
        m.b.v[0] = 1;
        m.b.v[1] = 0;
        m.b.v[2] = 0;
        *(struct q *)(move + 8) = m.a;
        *(struct q *)(move + 28) = m.b;
        move[44] = 0;
        CameraSetMoveValue(*(uint8_t **)(cam + 164) + 2424, *(uint8_t **)(cam + 164) + 2456, *(int *)(*(uint8_t **)(cam + 164) + 2272), move);
    }
}

/* SF3 unit: i_joystick_adjust_camera_lag | iJoystickAdjustCameraLag */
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

/* SF3 unit: joystick_set_flight_controls | JoystickSetFlightControls */
#include "sf3/recovered.h"

void JoystickSetFlightControls(char *gobj, int flag)
{
    extern struct { char *gobj; char pad[0x590]; } gPlayerInfo[];
    extern struct { int a, b; unsigned int flags; char pad[56]; } gMpGameInfo[];
    int player = gobj == gPlayerInfo[0].gobj ? 0 : gobj == gPlayerInfo[1].gobj ? 1 : -1;
    unsigned int *joystick = *(unsigned int **)(*(char **)(gobj + 0x20) + 0xf4);
    joystick[6] = (joystick[6] & ~1) | (flag & 1);
    gMpGameInfo[player].flags = (gMpGameInfo[player].flags & ~0x200) | ((flag & 1) << 9);
}

/* SF3 unit: joystick_update_flight_controls | iJoystickUpdateFlightControls */
#include "sf3/recovered.h"

void iJoystickUpdateFlightControls(uint8_t *joystick)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfFlightVector;
    typedef struct {
        SfFlightVector target;
        int32_t unknown_10[5];
        int32_t mode_24;
        int32_t mode_28;
        SfFlightVector current;
    } SfFlightControls;
    extern void EGSMathFIX_VectorClipToLength(SfFlightVector *vector, int32_t length, SfFlightVector *out);
    SfFlightControls *fc = (SfFlightControls *)(*(uint8_t **)(*(uint8_t **)(joystick + 32) + 244) + 400);
    SfFlightVector delta;

    if (fc->target.vx != 0 || fc->target.vy != 0 || fc->target.vz != 0 ||
        fc->current.vx != 0 || fc->current.vy != 0 || fc->current.vz != 0) {
        if ((fc->mode_24 == 0 || fc->mode_24 == 2) && (fc->mode_28 == 0 || fc->mode_28 == 2)) {
            fc->current = fc->target;
        } else {
            delta.vx = fc->target.vx - fc->current.vx;
            delta.vy = fc->target.vy - fc->current.vy;
            delta.vz = fc->target.vz - fc->current.vz;
            EGSMathFIX_VectorClipToLength(&delta, 1638, &delta);
            fc->current.vx += delta.vx;
            fc->current.vy += delta.vy;
            fc->current.vz += delta.vz;
        }
    }
}
/* SF3 unit: i_joystick_reset_rotation_info | iJoystickResetRotationInfo */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_joystick_reset_rotation_info.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iJoystickResetRotationInfo(char *joystick, int *rotation)
{
    struct vec4 { int w[4]; };
    extern void EGSGeometry_AngleToVectorYX(int *, char *);
    if (rotation) {
        *(struct vec4 *)(joystick + 0x224) = *(struct vec4 *)rotation;
        EGSGeometry_AngleToVectorYX(rotation, joystick + 0x234);
    }
    *(int *)(joystick + 0x214) = 0;
    *(int *)(joystick + 0x218) = *(int *)(joystick + 0x228);
    *(int *)(joystick + 0x21c) = 0;
    *(int *)(joystick + 0x220) = *(int *)(joystick + 0x228);
}

/* SF3 unit: i_joystick_update_rotation_info | iJoystickUpdateRotationInfo */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_joystick_update_rotation_info.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iJoystickUpdateRotationInfo(char *joystick, int *rotation)
{
    struct vec4 { int w[4]; };
    extern void EGSGeometry_AngleToVectorYX(int *, char *);
    int delta;
    *(int *)(joystick + 0x218) = *(int *)(joystick + 0x228);
    *(int *)(joystick + 0x214) = *(int *)(joystick + 0x21c);
    if (rotation)
        *(int *)(joystick + 0x220) = rotation[1];
    delta = (-*(int *)(joystick + 0x218) + *(int *)(joystick + 0x220)) & 0xfff;
    *(int *)(joystick + 0x21c) = delta;
    if (delta > 2048)
        *(int *)(joystick + 0x21c) = delta - 4096;
    if (rotation) {
        *(struct vec4 *)(joystick + 0x224) = *(struct vec4 *)rotation;
        EGSGeometry_AngleToVectorYX(rotation, joystick + 0x234);
    }
}

/* SF3 unit: i_joystick_gobj_prepare_get_behind | iJoystickGobjPrepareGetBehind */
#include <stdint.h>
/* Adapted from SF2 src/recovered/sf2_i_joystick_gobj_prepare_get_behind.c: SF3 player records are 0x594 bytes and the field is at +0xf4. Names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iJoystickGobjPrepareGetBehind(char *gobj)
{
    struct vec4 { int w[4]; };
    extern struct { char *gobj; char pad[0x590]; } gPlayerInfo[];
    extern void iJoystickResetRotationInfo(int, struct vec4 *);
    struct vec4 rotation;
    int info;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        info = *(int *)(*(char **)(gobj + 0x20) + 0xf4);
        rotation = *(struct vec4 *)(*(char **)(gobj + 12) + 0x80);
        iJoystickResetRotationInfo(info, &rotation);
    }
}

/* SF3 unit: i_joystick_update_retreat_state | iJoystickUpdateRetreatState */
#include "sf3/recovered.h"

/* iJoystickUpdateRetreatState: SYPHON.MAP name by position (SF2: iJoystickGobjPrepareGetBehind ->
 * iJoystickUpdateRetreatState, same 448-byte size). Retreat state machine for the joystick block (+492 state,
 * previous state written to +488): a locked target kind 3 at +504 keeps the retreat (4, or 5 when it was 5);
 * otherwise, for an object kind 1..2 with no camera override (+308) and no joystick lock (+26), a moving stick
 * (vector copied from +296) whose third component crosses -2633 (from idle/arm) or stays at or below 2633 (from
 * retreat) steps idle -> arm (counter +332 = -1) -> retreat (counter decremented until below -2) and settles in 4/5;
 * a centred stick arms (1), or ends a retreat (3). Fresh C from the disassembly and the main-a r11 draft. Keys:
 * the body is a do { } while (0) block whose exits are breaks, so loop.c hoists the two thresholds into
 * registers ahead of it (retail li before the state test and in its delay slot, compared with slt); every exit
 * through a break re-sets state 0; the bit test of the object's flag word (+16, bit 1) assigns a state that every
 * path overwrites, so only its condition survives. Two documented local register hints (no instructions): the
 * joystick block in $6 and the low threshold in $4 fix the leftover allocation order. */
void iJoystickUpdateRetreatState(uint8_t *gobj)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    struct v4 { int32_t a, b, c, d; };
    uint8_t *info = *(uint8_t **)(gobj + 32);
    register uint8_t *joy asm("$6") = *(uint8_t **)(info + 244);
    uint8_t *cam = *(uint8_t **)(info + 248);
    uint32_t old = *(uint32_t *)(joy + 492);
    struct v4 s = *(struct v4 *)(joy + 296);
    uint8_t *sub = joy + 280;
    uint32_t state;
    register int32_t lo asm("$4");
    int32_t hi;

    if (joy[529] != 1 && BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 1))
        state = 0;
    lo = -2633;
    hi = 2633;
    do {
        if (*(uint32_t *)(joy + 492) >= 2 && *(int32_t *)(joy + 504) == 3) {
            state = 4;
            if (old == 5)
                state = 5;
        } else {
            state = 0;
            if ((uint32_t)((*(uint8_t **)(gobj + 16))[12] - 1) < 2 && *(int32_t *)(cam + 308) == 0 && joy[26] == 0) {
                if (s.a || s.b || s.c) {
                    if (old < 2) {
                        if (s.c >= lo) {
                            state = 0;
                            break;
                        }
                    } else {
                        if (s.c > hi) {
                            state = 0;
                            break;
                        }
                    }
                    if (old == 1) {
                        *(int32_t *)(sub + 52) = -1;
                        state = 2;
                    } else if (old == 2) {
                        if (*(int32_t *)(sub + 52) < -2) {
                            state = 4;
                        } else {
                            *(int32_t *)(sub + 52) = *(int32_t *)(sub + 52) - 1;
                            state = 2;
                        }
                    } else {
                        state = 5;
                        if (old == 4)
                            state = 4;
                    }
                } else {
                    state = 1;
                    if (old == 2)
                        state = 3;
                }
            }
        }
    } while (0);
    *(uint32_t *)(joy + 488) = old;
    *(uint32_t *)(joy + 492) = state;
#undef BIT_ARRAY_TEST
}

/* SF3 unit: i_joystick_update_movement_direction | iJoystickUpdateMovementDirection */
#include "sf3/recovered.h"

/* iJoystickUpdateMovementDirection (SF3 0x80055B84, 2344 bytes).
 * Adapted from SF2 iJoystickUpdateMovementDirection (0x80054624). SF2 forced retail's recomputed &transform (addiu a0,sp,120 after
 * RotMatrixYXZ) with a register asm variable and an inline 'la'; here the angle-to-matrix-and-apply step is a file-scope static inline
 * helper (rotateVector) whose own local matrix gives the same code. The dot product is stored to a write-only local because retail
 * performs that store (sw s0,112(sp) at 0x80056060). No asm, register hints or volatile.
 */
/* The initial rotation matrix shares its stack space with the camera vectors. */
typedef struct {
    int x, y, z, pad;
} JmdVec;
typedef struct {
    short x, y, z, pad;
} JmdShortVec;
typedef struct {
    short m[3][3];
    short pad;
    int t[3];
} JmdMatrix;

extern JmdMatrix *RotMatrixYXZ(JmdShortVec *, JmdMatrix *);

static inline void rotateVector(void *angle, void *in, void *out)
{
    JmdVec *a = (JmdVec *)angle;
    JmdMatrix transform;
    JmdShortVec angles, tmp;

    memset(&tmp, 0, 8);
    tmp.x = a->x;
    tmp.y = a->y;
    tmp.z = a->z;
    angles = tmp;
    RotMatrixYXZ(&angles, &transform);
    ApplyMatrixLV((uint8_t *)&transform, (uint32_t *)in, (uint32_t *)out);
}
static inline int32_t dirBit(void *ptr, int32_t idx) { uint32_t *bits = (uint32_t *)ptr; int32_t index = idx; uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask; if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = index >> 5; mask = 1u << (index & 0x1f); return (bits[word] & mask) != 0; } void iJoystickUpdateMovementDirection(uint8_t *obj)
{
    typedef JmdVec Vec;
    typedef JmdShortVec ShortVec;
    typedef JmdMatrix Matrix;
    typedef struct {
        int state[2];
        Vec move, face, last;
    } Motion;
    extern uint8_t *gPlayerInfo, *gOtherPlayerInfo;
    extern uint8_t statusTable[];
    extern Vec D_8010D0D8;
    extern void GameCameraGetDirectionToTarget(uint8_t *, int32_t *);
    extern void OuterProduct12(Vec *, Vec *, Vec *);
#define P(o, n) (*(uint8_t **)((o) + (n)))
#define W(o, n) (*(int32_t *)((o) + (n)))
#define H(o, n) (*(int16_t *)((o) + (n)))
#define STATE P(obj, 16)
#define BIT(n) dirBit(STATE, n)
#define COPYTO(v, p)                                                                                       \
    {                                                                                                      \
        H(joy, p) = v.x;                                                                                   \
        H(joy, p + 2) = v.y;                                                                               \
        H(joy, p + 4) = v.z;                                                                               \
    }
#define COPYFROM(v, p)                                                                                     \
    {                                                                                                      \
        v.x = H(joy, p);                                                                                   \
        v.y = H(joy, p + 2);                                                                               \
        v.z = H(joy, p + 4);                                                                               \
    }
#define NEG(v, u)                                                                                          \
    {                                                                                                      \
        v.x = -u.x;                                                                                        \
        v.y = -u.y;                                                                                        \
        v.z = -u.z;                                                                                        \
    }
#define NONZERO(v) (v.x || v.y || v.z)
#define V(v) ((uint32_t *)&(v))
#define MATRIX(a, m)                                                                                       \
    {                                                                                                      \
        ShortVec angles, tmp;                                                                              \
        memset(&tmp, 0, 8);                                                                                \
        tmp.x = a.x;                                                                                       \
        tmp.y = a.y;                                                                                       \
        tmp.z = a.z;                                                                                       \
        angles = tmp;                                                                                      \
        RotMatrixYXZ(&angles, &m);                                                                         \
    }
    uint8_t *joy = P(P(obj, 32), 244);
    uint8_t *camera = P(P(obj, 32), 248);
    Motion *motion;
    Vec rot, front, right;
    union {
        Matrix matrix;
        struct {
            Vec dir, angle;
        } v;
    } work;
    Motion *initial;
    if (!obj || !P(obj, 12) || !(initial = (Motion *)P(P(obj, 12), 344)))
        return;
    motion = initial;
    rot = *(Vec *)(joy + 548);
    rot.x = 0;
    rot.z = 0;
    {
        MATRIX(rot, work.matrix);
        front.x = work.matrix.m[0][2];
        front.y = work.matrix.m[1][2];
        front.z = work.matrix.m[2][2];
        right.x = front.z;
        right.y = 0;
        right.z = -front.x;
    }
    if ((uint8_t)iJoystickGobjShouldAllowTurning(obj)) {
        if (BIT(32)) {
            COPYFROM(motion->face, 600);
        } else if (STATE[12] != 4 && !BIT(12) && !BIT(23) && !BIT(15) && STATE[12] != 17 && !BIT(34) &&
                   !(P(obj, 12) && P(P(obj, 12), 352) && *P(P(obj, 12), 352) == 1) &&
                   !(STATE[12] == 9 && BIT(10) && joy[529] == 1)) {
            if (W(joy, 588) == 1 || W(joy, 588) == 3) {
                if (NONZERO(motion->move))
                    motion->face = motion->move;
                else if (W(joy, 588) == 3)
                    motion->face = front;
                else if (W(joy, 472) == 2) {
                    int mode = obj == gPlayerInfo || obj == gOtherPlayerInfo
                                   ? W(P(obj, 32), 228)
                                   : (*(uint16_t *)(gameObjectsInfo + H(obj, 2) * 76 + 36) & 63);
                    int skip = 0;
                    if (mode == 0 || mode == 29 || mode == 30 || !statusTable[mode * 36] || mode == 31 ||
                        mode == 32)
                        skip = 1;
                    if (!skip) {
                        Vec cross;
                        int dot;
                        int dotResult[2]; /* retail stores the dot product here (sw s0,112(sp) at 0x80056060) and never reads it */
                        GameCameraGetDirectionToTarget(camera, &work.v.dir.x);
                        dot = EGSMathFIXMul(motion->face.x, work.v.dir.x) +
                              EGSMathFIXMul(motion->face.y, work.v.dir.y) +
                              EGSMathFIXMul(motion->face.z, work.v.dir.z);
                        dotResult[0] = dot;
                        if (dot < 0) {
                            work.v.angle = D_8010D0D8;
                            if (work.v.dir.y) {
                                work.v.dir.y = 0;
                                GTEMath_VectorNormal(V(work.v.dir), V(work.v.dir));
                            }
                            OuterProduct12(&work.v.dir, &motion->face, &cross);
                            if (cross.y) {
                                if (cross.y < 0)
                                    work.v.angle.y = -work.v.angle.y;
                                rotateVector(&work.v.angle, &work.v.dir, &motion->face);
                            }
                        }
                    }
                }
                if (STATE[12] == 9 || BIT(10)) {
                    if (W(joy, 500) == 2) {
                        NEG(motion->face, right);
                    } else if (W(joy, 500) == 3)
                        motion->face = right;
                }
            } else if (!(W(joy, 24) & 4))
                motion->face = front;
        }
    }
    if (W(joy, 588) == 5 && !(W(joy, 24) & 4) && NONZERO(motion->move)) {
        if ((uint32_t)W(joy, 492) < 2)
            motion->move = front;
        else
            NEG(motion->move, front);
    }
    COPYTO(motion->move, 716);
    COPYTO(motion->face, 724);
    if ((W(P(obj, 12), 340) & 0x4000002) == 0x4000002 && joy[529] != 1 && !BIT(1) &&
        !(uint8_t)JoystickIsDirInputDeactivated(obj)) {
        COPYFROM(work.v.angle, 700);
        EGSGeometry_VectorProjectOnPlane(V(motion->face), V(work.v.angle), V(motion->face));
        GTEMath_VectorNormal(V(motion->face), V(motion->face));
        EGSGeometry_VectorProjectOnPlane(V(motion->move), V(work.v.angle), V(motion->move));
        GTEMath_VectorNormal(V(motion->move), V(motion->move));
    }
    if (NONZERO(motion->move))
        motion->last = motion->move;
#undef MATRIX
#undef V
#undef NONZERO
#undef NEG
#undef COPYFROM
#undef COPYTO
#undef BIT
#undef STATE
#undef H
#undef W
#undef P
}

/* SF3 unit: i_joystick_handle_long_jump | iJoystickHandleLongJump */
#include "sf3/recovered.h"

/* iJoystickHandleLongJump: SYPHON.MAP name (SF2 claude/sf2-match-main d406acf twin, opcode shape identical; SF3
 * shifts: joystick record pointer +0xF4 (SF2 +0xDC), weapon field +0xE4 (SF2 +0xCC), taser weapon id 23 (SF2 18);
 * claude match-main round 9). long-jump request for a player at a grab edge: clears jump flag 8 (+0x18 of the jump
 * record at +0x20 -> +0xF4); when type bit 35 is set, control flag 0x40000 (+0x154) is set, the jump vector (+0x2C4)
 * is nonzero and the forward edge test passes, it takes the stick vector (when strafing and nonzero) or the frame
 * facing (y negated) as the direction, aligns it with the stored jump direction (+0x260, flipped when the XZ dot
 * product is negative) or tests it against the grab edge normal, and when the dot product reaches 0x800 flattens and
 * normalises it, stores it at +0x258, sets flag 8, releases the taser pause for weapon 23 (SF2 18) and requests action
 * 109. Fresh C; the direction and its dot product share one stack record (retail keeps the dot product in memory right
 * after the vector) */
void iJoystickHandleLongJump(uint8_t *gobj)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    typedef struct { int32_t x, y, z, pad; } SfLjVec;
    typedef struct { SfLjVec dir; int32_t dot; } SfLjDir;
    extern uint8_t sfEdge(uint8_t *gobj, int32_t dir, int32_t flag) __asm__("FriendlyGobjEdgeProcess");
    extern int32_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *gobj);
    extern void sfNormal(SfLjVec *in, SfLjVec *out) __asm__("GTEMath_VectorNormal");
    extern void sfAction(int16_t id, int32_t action) __asm__("CASRequestAction");
    extern int16_t particleTaserState;
    uint8_t *jmp = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 244);
    SfLjVec stick;
    SfLjDir jd;
    SfLjVec v;
    int32_t *edge;
    int16_t *f;
    uint8_t ok;

    *(uint32_t *)(jmp + 24) &= ~8;
    if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 35) && (*(uint32_t *)(*(uint8_t **)(gobj + 12) + 340) & 0x40000)
        && (*(int16_t *)(jmp + 708) != 0 || *(int16_t *)(jmp + 710) != 0 || *(int16_t *)(jmp + 712) != 0)
        && sfEdge(gobj, 3, 0)) {
        ok = 0;
        stick = *(SfLjVec *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 8);
        sfEdge(gobj, 3, 1);
        edge = EdgeGobjGetUpdatedGrabEdge(gobj);
        if ((uint8_t)JoystickGobjIsStrafeKeyPressedAndInPureStrafe(gobj) && (stick.x != 0 || stick.y != 0 || stick.z != 0)) {
            jd.dir = stick;
        } else {
            f = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
            jd.dir.x = f[2];
            jd.dir.y = f[5];
            jd.dir.z = f[8];
            jd.dir.y = -jd.dir.y;
        }
        if (*(int16_t *)(jmp + 608) != 0 || *(int16_t *)(jmp + 610) != 0 || *(int16_t *)(jmp + 612) != 0) {
            v.x = *(int16_t *)(jmp + 608);
            v.y = *(int16_t *)(jmp + 610);
            v.z = *(int16_t *)(jmp + 612);
            
jd.dot = EGSMathFIXMul(jd.dir.x, v.x) + EGSMathFIXMul(jd.dir.z, v.z);

            jd.dir = v;
            if (jd.dot < 0) {
                jd.dot = -jd.dot;
                jd.dir.x = -jd.dir.x;
                jd.dir.y = -jd.dir.y;
                jd.dir.z = -jd.dir.z;
            }
            if (jd.dot >= 2048)
                goto edgetest;
        } else {
        edgetest:
            
jd.dot = EGSMathFIXMul(jd.dir.x, edge[8]) + EGSMathFIXMul(jd.dir.z, edge[10]);

            ok = jd.dot >= 2048;
        }
        if (ok) {
            if (jd.dir.y != 0) {
                jd.dir.y = 0;
                sfNormal(&jd.dir, &jd.dir);
            }
            *(uint32_t *)(jmp + 24) |= 8;
            *(int16_t *)(jmp + 600) = jd.dir.x;
            *(int16_t *)(jmp + 602) = jd.dir.y;
            *(int16_t *)(jmp + 604) = jd.dir.z;
            if (*(int32_t *)(*(uint8_t **)(gobj + 32) + 228) == 23 && particleTaserState != 0)
                WeaponTaser((SfAddress)gobj, 0);
            sfAction(*(int16_t *)(gobj + 2), 109);
        }
    }
#undef BIT_ARRAY_TEST
}

/* SF3 unit: joystick_handle_directional_input | iJoystickHandleDirectionalInput */
/* Adapted from SF2 src/recovered/sf2_i_joystick_handle_directional_input.c.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

#ifdef SF_PS1_MATCHING
#define JOY_REGISTER(reg) __asm__(reg)
#define JOY_BEFORE(a, b) ((int32_t)(uintptr_t)(a) < (int32_t)(uintptr_t)(b))
#define JOY_KEEP(v) __asm__ ("" : "=r"(v) : "0"(v))
#define JOY_KEEP_AFTER(v, prior) __asm__ ("" : "=r"(v) : "0"(v), "r"(prior))
#define JOY_KEEP_AFTER_TWO(v, a, b) __asm__ ("" : "=r"(v) : "0"(v), "r"(a), "r"(b))
#define JOY_KEEP_PAIR(a, b) __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
#else
#define JOY_REGISTER(reg)
#define JOY_BEFORE(a, b) ((a) < (b))
#define JOY_KEEP(v) ((void)0)
#define JOY_KEEP_AFTER(v, prior) ((void)0)
#define JOY_KEEP_AFTER_TWO(v, a, b) ((void)0)
#define JOY_KEEP_PAIR(a, b) ((void)0)
#endif

/* Map controller input into six directional slots before updating movement state. */
void iJoystickHandleDirectionalInput(uint8_t *object, const uint8_t *input)
{
    typedef struct {
        int32_t x, y, z, pad;
    } AxisVector;
    typedef struct {
        AxisVector value, normal;
        int32_t length, xSource, zSource;
        uint8_t rest[16];
    } MappedAxis;
    typedef struct {
        uint32_t firstMask, secondMask;
        int32_t x, unused, z;
        uint8_t rest[8];
    } InputAxes;
    typedef struct {
        uint8_t unused0[24];
        uint32_t flags;
        int32_t directionalBit;
        uint8_t unused1[64];
        uint8_t *axisState;
        MappedAxis axes[6];
        uint8_t unused2[20];
        int32_t previousAngle, angle;
    } Controller;
    extern void iJoystickUpdateStrafeDir(uint8_t *, uint8_t *);
    extern void iJoystickRescaleDirectionalInput(uint8_t *, int32_t *, int32_t, int32_t *);
    extern void iJoystickHandleDirectionalInputDeactivation(uint8_t *);
    extern void JoystickSetCamtrollerModeStrafe(int, unsigned char, unsigned char);
    extern void iJoystickModifyVirtualStickDestination(uint8_t *);
    extern int32_t EGSMath_VectorModulus(int32_t *, int32_t *);
    extern void iJoystickModifyVirtualStickTurn(uint8_t *);
    extern void iJoystickUpdateStrafeState(uint8_t *);
    extern void iJoystickUpdateRetreatState(uint8_t *);
    extern void iJoystickUpdateMovement(uint8_t *);
    extern void iJoystickUpdateCamera(uint8_t *);
    extern void iJoystickUpdateMovementDirection(uint8_t *);
    extern void iJoystickUpdateFlightControls(uint8_t *);
    extern void iJoystickHandleLongJump(uint8_t *);
    extern void PlayerCollisionWithWall(SfAddress);
    extern void MovementGobjMoveCAS(int16_t, void *);
    register uint8_t *gobj JOY_REGISTER("$18") = object;
    const uint8_t *argPad = input;
    register const uint8_t *pad JOY_REGISTER("$19");
    uint8_t *movement;
    Controller *controller;
    uint8_t *angles;
    int32_t oldAngle;
    int32_t bit;
    uint8_t *state;
    const uint8_t *buttons;
    MappedAxis *axes;
    MappedAxis *axis;
    int32_t bank;
    const InputAxes *mapped;
    register MappedAxis *current JOY_REGISTER("$16");
    MappedAxis *end;
    int32_t i;
    uintptr_t alignedMask;
    uint32_t bitOne;

#define WORD_AT(ptr, offset) (*(int32_t *)((ptr) + (offset)))
#define BIT_OFFSET(ptr) ((uintptr_t)(ptr) & 3)
    JOY_KEEP(gobj);
    movement = *(uint8_t *volatile *)(gobj + 32);
    pad = argPad;
    controller = *(Controller **)(movement + 244);
    angles = *(uint8_t **)(movement + 248);
    bit = *(volatile int32_t *)&controller->directionalBit;
    oldAngle = *(volatile int32_t *)&controller->angle;
    state = *(uint8_t *volatile *)&controller->axisState;
    JOY_KEEP_AFTER_TWO(pad, oldAngle, state);
    buttons = pad + 4;
    controller->previousAngle = oldAngle;
    controller->angle = WORD_AT(angles, 308);
    {
        uint32_t misalignment = BIT_OFFSET(buttons);
        axes = controller->axes;
        if (misalignment) {
            bit += misalignment * 8;
            buttons = (const uint8_t *)((uintptr_t)buttons & ~3u);
        }
    }
    {
        uint8_t *argObject = gobj;
        const uint8_t *argInput = pad;
        int32_t clearFlag = ~16;
        uint32_t flags = *(volatile uint32_t *)&controller->flags;
        int32_t set;
        register uint32_t one JOY_REGISTER("$3");
        uint32_t *field;
        int32_t wordIndex;
        JOY_KEEP(argObject);
        JOY_KEEP(argInput);
        JOY_KEEP(clearFlag);
        JOY_KEEP(flags);
        one = 1;
        flags &= clearFlag;
        wordIndex = bit >> 5;
        bit &= 31;
        field = (uint32_t *)((uintptr_t)(wordIndex * 4) + (uintptr_t)buttons);
        set = (*field & (one << bit)) != 0;
        controller->flags = flags | (set << 4);
        iJoystickUpdateStrafeDir(argObject, (uint8_t *)argInput);
    }
    bank = 0;
    {
        int32_t unassigned = -1;
        axis = axes;
        do {
            axis->value.x = 0;
            axis->value.y = 0;
            axis->value.z = 0;
            axis->zSource = unassigned;
            axis->xSource = unassigned;
            JOY_KEEP(axis);
            ++bank;
            ++axis;
        } while (bank < 6);
    }
    iJoystickRescaleDirectionalInput((uint8_t *)controller, (int32_t *)(pad + 12), 0, (int32_t *)(state + 36));
    {
        int32_t mode = ((uint8_t *)controller)[26];
        if (mode == 1)
            WORD_AT(state, 92) = 4096;
        else if (mode == 2)
            WORD_AT(state, 92) = -4096;
        else
            WORD_AT(state, 92) = 0;
    }
    *(volatile int32_t *)(state + 96) = 0;
    *(volatile int32_t *)(state + 100) = 0;
    {
        int32_t kind;
        JOY_KEEP(state);
        kind = pad[2];
        JOY_KEEP(kind);
        if (kind) {
            iJoystickRescaleDirectionalInput((uint8_t *)controller, (int32_t *)(pad + 28), 1, (int32_t *)(state + 8));
            iJoystickRescaleDirectionalInput((uint8_t *)controller, (int32_t *)(pad + 44), 1, (int32_t *)(state + 64));
        } else {
            WORD_AT(state, 8) = 0;
            WORD_AT(state, 12) = 0;
            WORD_AT(state, 16) = 0;
            WORD_AT(state, 64) = 0;
            WORD_AT(state, 68) = 0;
            WORD_AT(state, 72) = 0;
        }
    }
    iJoystickHandleDirectionalInputDeactivation((uint8_t *)controller);
    {
        uint8_t *argObject;
        int32_t strafe;
        if (((uint8_t *)controller)[26] || WORD_AT(state, 64) ||
            WORD_AT(state, 68) || WORD_AT(state, 72)) {
            argObject = gobj;
            strafe = 1;
            goto set_strafe;
        }
        strafe = 0;
        argObject = gobj;
set_strafe:
        JoystickSetCamtrollerModeStrafe((int)(uintptr_t)argObject, strafe, 0);
    }
    iJoystickModifyVirtualStickDestination(gobj);
    bank = 0;
    alignedMask = ~(uintptr_t)3;
    bitOne = 1;
    mapped = (const InputAxes *)state;
    do {
        register const InputAxes *values JOY_REGISTER("$8");
        const uint8_t *secondMask;
        register MappedAxis *slot JOY_REGISTER("$10");
        i = 0;
        values = mapped;
        secondMask = (const uint8_t *)&mapped->secondMask;
        slot = axes;
        do {
            const uint8_t *zMask;
            uint32_t xAllowed;
            register uint32_t zAllowed JOY_REGISTER("$3");
            uint8_t coupled;
            register int32_t isCoupled JOY_REGISTER("$2");
            {
                const uint8_t *xMask = (const uint8_t *)&values->firstMask;
                int32_t xBit;
                uint32_t *field;
                uint32_t mask;
                register uint32_t bits JOY_REGISTER("$2");
                uint32_t misalignment;
                misalignment = BIT_OFFSET(values);
                xBit = i;
                if (misalignment) {
                    misalignment *= 8;
                    xBit = i + misalignment;
                    xMask = (const uint8_t *)((uintptr_t)values & alignedMask);
                }
                zMask = secondMask;
                {
                    int32_t wordIndex = xBit >> 5;
                    xBit &= 31;
                    field = (uint32_t *)((uintptr_t)(wordIndex * 4) + (uintptr_t)xMask);
                }
                bits = *field;
                mask = bitOne << xBit;
                JOY_KEEP_PAIR(bits, mask);
                xAllowed = bits & mask;
                JOY_KEEP(xAllowed);
            }
            {
                register int32_t zBit JOY_REGISTER("$5");
                uint32_t *field;
                uint32_t mask;
                uint32_t bits;
                uint32_t misalignment;
                misalignment = BIT_OFFSET(zMask);
                zBit = i;
                if (misalignment) {
                    misalignment *= 8;
                    JOY_KEEP(misalignment);
                    zBit = i + misalignment;
                    zMask = (const uint8_t *)((uintptr_t)zMask & alignedMask);
                }
                coupled = 0;
                {
                    register int32_t wordIndex JOY_REGISTER("$2") = zBit >> 5;
                    mask = zBit & 31;
                    JOY_KEEP_AFTER(wordIndex, mask);
                    field = (uint32_t *)((uintptr_t)(wordIndex * 4) + (uintptr_t)zMask);
                }
                bits = *field;
                mask = bitOne << mask;
                zAllowed = bits & mask;
            }
            if (xAllowed && zAllowed && (values->x || values->z))
                coupled = 1;
            isCoupled = coupled;
            if (isCoupled)
                goto copy_x;
            JOY_KEEP(coupled);
            if (!xAllowed) {
                isCoupled = coupled;
                goto select_z;
            }
            {
                int32_t xValue = values->x;
                if (!xValue) {
                    isCoupled = coupled;
                    goto select_z;
                }
            }
copy_x:
            {
                register int32_t xValue JOY_REGISTER("$2") = values->x;
                slot->xSource = bank;
                slot->value.x = xValue;
            }
            isCoupled = coupled;
select_z:
            if (isCoupled || (zAllowed && values->z)) {
                slot->zSource = bank;
                slot->value.z = values->z;
            }
            ++i;
            JOY_KEEP(i);
            ++slot;
        } while (i < 6);
        ++bank;
        ++mapped;
    } while (bank < 4);
    current = axes;
    end = current + 6;
    do {
        EGSMath_VectorModulus(&current->value.x, &current->length);
        if (current->length)
            GTEMath_VectorNormal((const uint32_t *)&current->value, (uint32_t *)&current->normal);
        else {
            current->normal.x = 0;
            current->normal.y = 0;
            current->normal.z = 0;
        }
        if (current->length > 4096)
            current->value = current->normal;
        ++current;
    } while (JOY_BEFORE(current, end));
    iJoystickModifyVirtualStickTurn((uint8_t *)controller);
    iJoystickUpdateStrafeState(gobj);
    iJoystickUpdateLookState(gobj);
    iJoystickUpdateRetreatState(gobj);
    iJoystickUpdateMovement(gobj);
    iJoystickUpdateCamera(gobj);
    iJoystickUpdateMovementDirection(gobj);
    iJoystickUpdateFlightControls(gobj);
    iJoystickHandleLongJump(gobj);
    PlayerCollisionWithWall((SfAddress)(uintptr_t)gobj);
    MovementGobjMoveCAS(*(int16_t *)(gobj + 2), (void *)(uintptr_t)5);
#undef BIT_OFFSET
#undef WORD_AT
}

#undef JOY_BEFORE
#undef JOY_REGISTER
#undef JOY_KEEP
#undef JOY_KEEP_AFTER
#undef JOY_KEEP_AFTER_TWO
#undef JOY_KEEP_PAIR

/* SF3 unit: joystick_gobj_turn | JoystickGobjTurn */
#include <stdint.h>

/* JoystickGobjTurn: SF2 prototype SYPHON.MAP name (SF2 entry after iJoystickHandleDirectionalInput, same
 * 0x524-byte size; SF2's iMovementGobjTurn calls it with the controller's direction vector). Fresh C.
 * Copies the pad's direction into *dir and, unless it is zero, accumulates a yaw velocity into the
 * object's +0xF0 vector: direct ratan2 steering when object flag 0x24 is set, otherwise the eased
 * turn toward the stick angle relative to the (optionally lock-on-offset) facing, with the 1/32,
 * 1/20 or 1/26 blends selected by controller mode. Field names are guesses.
 * Frame notes: the unused 24-byte array reproduces retail's empty slot at sp+0x10, and the 8-byte
 * yaw array is retail's sp+0x48 slot; wrap() is the same nested auto inline helper used by
 * i_joystick_update_target_angle.c, which is why the wrapped angles live in memory. */

#define OBJ_FLAG(g, n) ({ uint32_t f_ = *(uint32_t *)((g) + 0x10); uint32_t *b_ = (uint32_t *)f_; int32_t i_ = (n); int32_t x_; if (f_ & 3) { i_ = (f_ & 3) * 8 + (n); b_ = (uint32_t *)(f_ & ~3); } x_ = i_ >> 5; i_ &= 0x1F; { uint32_t m_ = 1 << i_; b_[x_] & m_; } })

typedef struct { int32_t vx, vy, vz, pad; } Vec;
typedef struct { int16_t vx, vy, vz, pad; } SVec;
typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;

extern int32_t ratan2(int32_t y, int32_t x);
extern void *memset(void *p, int32_t c, uint32_t n);
extern Mat *RotMatrixYXZ(SVec *r, Mat *m);
extern Vec D_8010D0A8;

void JoystickGobjTurn(uint8_t *gobj, Vec *dir)
{
    uint8_t *js = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xF4);
    auto inline void wrap(int32_t *a);
    auto inline void wrap(int32_t *a) { *a &= 0xFFF; if (*a > 0x800) *a -= 0x1000; }
    int32_t unused[6];
    Vec turn;
    Vec cur;
    int32_t yaw[2];
    uint8_t *pad;

    if (gobj == 0 || *(uint8_t **)(gobj + 0xC) == 0)
        return;
    pad = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158);
    if (pad == 0)
        return;
    *dir = *(Vec *)(pad + 0x18);
    if (dir->vx == 0 && dir->vy == 0 && dir->vz == 0)
        return;
    turn = D_8010D0A8;
    if (OBJ_FLAG(gobj, 0x24)) {
        cur = *(Vec *)(*(uint8_t **)(gobj + 0xC) + 0x80);
        yaw[0] = ratan2(dir->vx, dir->vz);
        turn.vy = (yaw[0] - cur.vy) << 12;
    } else {
        uint8_t lock;
        Vec pos;
        Vec fwd;
        Mat m;
        SVec rot;
        SVec tmp;
        int32_t ang;
        int32_t d;
        int32_t amt;
        int32_t ad;
        int32_t py;
        uint8_t near;

        lock = 0;
        if (*(int32_t *)(js + 0x24C) == 5 || *(int32_t *)(js + 0x24C) == 3)
            lock = 1;
        cur = *(Vec *)(*(uint8_t **)(gobj + 0xC) + 0xA0);
        pos = *(Vec *)(*(uint8_t **)(gobj + 0xC) + 0x80);
        if (lock) {
            pos.vy = -*(int32_t *)(js + 0x218) + pos.vy;
            wrap(&pos.vy);
            cur.vy -= *(int32_t *)(js + 0x214) << 12;
        }
        memset(&tmp, 0, 8);
        tmp.vx = pos.vx;
        tmp.vy = pos.vy;
        tmp.vz = pos.vz;
        rot = tmp;
        RotMatrixYXZ(&rot, &m);
        fwd.vx = m.m[0][2];
        fwd.vy = m.m[1][2];
        fwd.vz = m.m[2][2];
        py = pos.vy;
        ang = ratan2(dir->vx, dir->vz);
        if (lock) {
            ang -= *(int32_t *)(js + 0x220);
            wrap(&ang);
        }
        d = ang - py;
        wrap(&d);
        amt = d << 12;
        if ((d < 0 ? -d : d) >= 0x78F) {
            if (*(uint8_t *)(*(uint8_t **)(gobj + 0x10) + 0xC) == 9)
                amt = 0;
            else if ((uint32_t)(*(int32_t *)(js + 0x1F4) - 2) < 2
                     && ((*(uint8_t *)(js + 0x1A) == 1 && d < 0) || (*(uint8_t *)(js + 0x1A) == 2 && d > 0)))
                amt = -amt;
        }
        if (*(uint8_t *)(js + 0x211) != 1) {
            near = 0;
            if (*(int32_t *)(js + 0x88) == 0 || *(int32_t *)(js + 0x88) == 2
                || *(int32_t *)(js + 0x8C) == 0 || *(int32_t *)(js + 0x8C) == 2)
                near = 1;
            ad = (d >= 0) ? d : -d;
            if (*(int32_t *)(js + 0x24C) == 1 && ad < 0x438 && !near)
                turn.vy = (cur.vy * 8 + amt * 3) / 32;
            else if ((uint32_t)(*(int32_t *)(js + 0x1F4) - 2) < 2 || (*(int32_t *)(js + 0x1F4) != 0 && ad >= 0x3C8))
                turn.vy = (cur.vy * 8 + amt * 3) / 20;
            else
                turn.vy = (cur.vy * 5 + amt * 10) / 26;
        } else
            turn.vy = (cur.vy * 5 + amt * 10) / 26;
        if (lock)
            turn.vy += *(int32_t *)(js + 0x21C) << 12;
    }
    *(int32_t *)(*(uint8_t **)(gobj + 0xC) + 0xF0) += turn.vx;
    *(int32_t *)(*(uint8_t **)(gobj + 0xC) + 0xF4) += turn.vy;
    *(int32_t *)(*(uint8_t **)(gobj + 0xC) + 0xF8) += turn.vz;
}

/* SF3 unit: i_joystick_do_weapon_sel | iJoystickDoWeaponSel */
#include "sf3/recovered.h"

#include "sf3/recovered.h"

/* iJoystickDoWeaponSel: SYPHON.MAP name. Weapon-select input for a player: a new press of the previous/next buttons
 * (joystick map bits +40/+44) gives the scroll direction; the select flag is set while the joystick-map entry for
 * weapon slot 8 is held without button 11 on a connected pad. Feeds both to InterfaceWeaponSelect. */
int iJoystickDoWeaponSel(uint8_t *gobj)
{
    typedef struct { int map[9]; } JoyMap;
    extern JoyMap gJoyMap[];
    extern uint16_t sf_joystick_prev_weapon_buttons_8011f120[];
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern int32_t EGSDeviceControllerRead_l(uint8_t **out, uint32_t port) __asm__("EGSDeviceControllerRead");
    extern void InterfaceWeaponSelect_l(int iface, int select, int dir) __asm__("InterfaceWeaponSelect");
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *p_ = (uint32_t *)(ptr); \
        int32_t i_ = (idx); \
        int32_t w_; \
        uint32_t m_; \
        uint32_t t_ = (uint32_t)p_ & 3; \
        uint32_t *b_ = p_; \
        if (t_) { \
            i_ += t_ << 3; \
            b_ = (uint32_t *)((uint32_t)p_ & ~3u); \
        } \
        w_ = i_ >> 5; \
        m_ = 1 << (i_ & 0x1f); \
        (b_[w_] & m_); \
    })
    uint8_t *joy = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 244);
    uint8_t *ctrl;
    int p;
    int dir = 0;
    uint32_t i;
    uint8_t prev;
    uint8_t next;

    p = (gobj == gPlayerInfo[0]) ? 0 : (gobj == sf_gPlayer2Info) ? 1 : -1;
    EGSDeviceControllerRead_l(&ctrl, joy[0]);
    if (sf_joystick_prev_weapon_buttons_8011f120[p] != *(uint16_t *)(ctrl + 4)) {
        prev = BIT_ARRAY_TEST(ctrl + 4, *(int *)(joy + 40));
        next = BIT_ARRAY_TEST(ctrl + 4, *(int *)(joy + 44));
        if (prev) {
            if (!next) {
                dir = -1;
            }
        } else if (next) {
            dir = 1;
        }
        sf_joystick_prev_weapon_buttons_8011f120[p] = *(uint16_t *)(ctrl + 4);
    }
    for (i = 0; i < 9; i++) {
        if (((JoyMap *)((int)gJoyMap + p * 36))->map[i] == 8) {
            break;
        }
    }
    if (i >= 9 || !BIT_ARRAY_TEST(ctrl + 4, i) || BIT_ARRAY_TEST(ctrl + 4, 11) || ctrl[0] == 255) {
        InterfaceWeaponSelect_l(*(int *)(*(uint8_t **)(gobj + 32) + 240), 0, dir);
    } else {
        InterfaceWeaponSelect_l(*(int *)(*(uint8_t **)(gobj + 32) + 240), 1, dir);
    }
    return 1;
}





/* SF3 unit: joystick_camera_request_get_behind | JoystickCameraRequestGetBehind */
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

/* SF3 unit: joystick_camera_request_cut_to_behind | JoystickCameraRequestCutToBehind */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_joystick_camera_request_cut_to_behind.c with SF3 field offsets/constants (224->248); names from the SF2 SYPHON.MAP. */

void JoystickCameraRequestCutToBehind(char *joystick)
{
    extern void JoystickCameraRequestGetBehind(char *);
    GameCameraRequestCut(*(uint8_t **)(*(char **)(joystick + 0x20) + 0xf8));
    JoystickCameraRequestGetBehind(joystick);
}

/* SF3 unit: joystick_gobj_prepare_teleport | JoystickGobjPrepareTeleport */
#include <stdint.h>
/* Adapted from SF2 src/recovered/sf2_joystick_gobj_prepare_teleport.c: SF3 player records are 0x594 bytes and the field is at +0xf4. Names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickGobjPrepareTeleport(char *gobj)
{
    extern struct { char *gobj; char pad[0x590]; } gPlayerInfo[];
    extern void JoystickCameraRequestCutToBehind(char *);
    extern void iJoystickGobjReset(int);
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        JoystickCameraRequestCutToBehind(gobj);
        iJoystickGobjReset(*(int *)(*(char **)(gobj + 0x20) + 0xf4));
    }
}

/* SF3 unit: i_joystick_set_camtroller_mode | iJoystickSetCamtrollerMode */
#include <stdint.h>

/* SF2 disc4 SYPHON.MAP names this helper. SetOrClearState writes the
 * highest active mode back through &mode. The caller stores that return
 * value at offset 472 in its camera state. */
extern int SetOrClearState(uint32_t *states, int count, int index, unsigned char set, int *highest);
extern int JoystickSetMode(uint8_t *joy, int mode);

int iJoystickSetCamtrollerMode(uint8_t *joy, int mode, int on)
{
    if ((unsigned char)SetOrClearState((uint32_t *)(joy + 0x1dc), 19, mode, (uint8_t)on, &mode))
        JoystickSetMode(joy,
             *(int *)(*(uint8_t **)(joy + 0x1d4) + mode * 12));
    *(int *)(joy + 0x244) = *(int *)(*(uint8_t **)(joy + 0x1d4) + mode * 12 + 8);
    return mode;
}

/* SF3 unit: joystick_set_camtroller_mode | JoystickSetCamtrollerMode */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode.c with SF3 field offsets/constants (220->244, 224->248); names from the SF2 SYPHON.MAP. */

void JoystickSetCamtrollerMode(uint8_t *joy, int index, int mode, int a, int b, int c, int d, int e, unsigned char f, unsigned char g)
{
    struct camentry { int a; int mode; int c; };
    extern int iJoystickSetCamtrollerMode(uint8_t *, int, int);
    extern void GameCameraSetMode(uint8_t *, int, int, int, int, int, int, int, int);
    uint8_t *cam = *(uint8_t **)(*(uint8_t **)(joy + 32) + 244);
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(joy + 32) + 248);
    if (mode == -1)
        mode = (*(struct camentry **)(cam + 468))[index].mode;
    *(int *)(cam + 472) = iJoystickSetCamtrollerMode(cam, index, f);
    GameCameraSetMode(info, mode, a, b, c, d, e, f, g);
}

