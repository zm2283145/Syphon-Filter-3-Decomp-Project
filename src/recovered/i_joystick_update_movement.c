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
