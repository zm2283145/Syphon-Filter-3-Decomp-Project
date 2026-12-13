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
