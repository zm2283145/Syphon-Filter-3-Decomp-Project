#include <stdint.h>

/* iGameSysGobjForceFemaleSkeletonHackStep2 (SF3 retail MAIN 0x800C2054, 2,432 bytes; SF2 0x800B953C; SYPHON.MAP name). Fresh C written from the SF3 retail
   disassembly (claude match-ovl rounds 19-20), with the SF2 claude-main game_sys_force_female_skeleton_step2.c read for orientation.
   Female skeleton hack, step 2: scales the arm bones by the skeleton type's arm lengths (not for type 4), in single player shifts the bone groups
   around the hip/shoulder pivots by the tilt rotation, then (when the gobj state is mode 1 with flag bit 3) blends the hip angles toward the turn
   rotation by the type's butt-sway clamp (quaternion slerp, flipped matrix), undoes the tilt on bone 14 (through the flipped model frame when
   adjusting) and finishes with iBonesModRotateLegsAndArms.
   FORCED (see the FORCED comments): model/adjust/inline-result/slerp-start register hints, an unused spare local sizing the blend helper frame,
   two empty asm statements keeping retail's two discarded field reloads after EGSQuatSlerp, a volatile asm barrier keeping the adjust copy at
   the join, the model re-read through gobj, and the staged temp vector add in SF_FF_SHIFT. */

typedef struct SfFfVec { int32_t x, y, z, pad; } SfFfVec;
typedef struct SfFfShortVec { int16_t x, y, z, pad; } SfFfShortVec;
typedef struct SfFfMatrix { int16_t m[3][3]; int32_t x, y, z; } SfFfMatrix;
typedef struct SfFfFrame { SfFfMatrix mat; uint8_t pad[12]; uint8_t dirty; } SfFfFrame;
typedef struct SfFfBone { SfFfMatrix mat; SfFfFrame *frame; } SfFfBone;
typedef struct SfFfSlerp { int32_t data[10]; uint32_t flags; int32_t ref[4]; int32_t t; int32_t amount; } SfFfSlerp;
typedef struct SfFfModel { uint8_t pad00[12]; SfFfMatrix *frame; uint8_t pad10[8]; SfFfBone **bones; uint8_t pad1c[8]; int16_t *angles; } SfFfModel;
typedef struct SfFfState { uint8_t pad00[12]; uint8_t mode; } SfFfState;
typedef struct SfFfGobj { uint8_t pad00[8]; SfFfModel *model; uint8_t pad0c[4]; SfFfState *state; } SfFfGobj;

extern uint8_t gMultiPlayerFlag;
extern int32_t EGSFrameTransformVector(SfFfVec *in, SfFfMatrix *frame, int32_t flags, SfFfVec *out);
extern uint8_t mBonesModArmLength[][4];
extern int16_t mBonesModButtSwayClamp[];
extern SfFfVec D_8010E30C;
extern SfFfVec D_8010E31C;
extern SfFfVec D_8010E32C;
extern int32_t iBonesModGetSkeletonType(SfFfGobj *gobj);
extern void EGSGeometry_VectorRotateYXZ(SfFfVec *in, SfFfVec *angles, SfFfVec *out);
extern void EGSQuatFromYXZ(int32_t *angles, SfFfVec *quat);
extern void EGSQuatSlerpInfoResetStartAndEnd(SfFfSlerp *info, SfFfVec *start, SfFfVec *end);
extern void EGSQuatSlerp(SfFfSlerp *info, SfFfVec *out);
extern void EGSQuatToMatrixRot(SfFfVec *quat, SfFfMatrix *m);
extern void *memset(void *p, int c, unsigned int n);
extern void RotMatrixYXZ(SfFfShortVec *angles, SfFfMatrix *m);
extern void MulMatrix0(SfFfMatrix *a, SfFfMatrix *b, SfFfMatrix *out);
extern void iBonesModRotateLegsAndArms(SfFfGobj *gobj);

static inline int32_t SfFfBitTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    {
        int32_t word = index >> 5;
        uint32_t mask = 1 << (index & 0x1f);
        return bits[word] & mask;
    }
}

#define SF_FF_SCALE(n, amount, divisor)                                                  \
    bone = model->bones[n];                                                              \
    for (row = 0; row < 3; row++) {                                                      \
        bone->mat.m[row][axis] = bone->mat.m[row][axis] * (amount) / (divisor);          \
    }                                                                                    \
    bone->frame->dirty = 1

/* FORCED: the bone add is staged through temp (load, add, store) - 'bone->mat.x += delta.x' compiles 92 bytes shorter with other registers */
#define SF_FF_SHIFT(n, match)                                                            \
    bone = model->bones[n];                                                              \
    frame = bone->frame;                                                                 \
    pos.x = frame->mat.x;                                                                \
    pos.y = frame->mat.y;                                                                \
    pos.z = frame->mat.z;                                                                \
    EGSGeometry_VectorRotateYXZ(&pos, &tilt, &rotated);                                  \
    delta.x = rotated.x - pos.x;                                                         \
    delta.y = rotated.y - pos.y;                                                         \
    delta.z = rotated.z - pos.z;                                                         \
    EGSFrameTransformVector(&delta, model->frame, 0, &delta);           \
    for (i = 0; i < 15; i++) {                                                           \
        if (match) {                                                                     \
            bone = model->bones[i];                                                      \
            temp.x = bone->mat.x;                                                        \
            temp.y = bone->mat.y;                                                        \
            temp.z = bone->mat.z;                                                        \
            temp.x += delta.x;                                                           \
            temp.y += delta.y;                                                           \
            temp.z += delta.z;                                                           \
            bone->mat.x = temp.x;                                                        \
            bone->mat.y = temp.y;                                                        \
            bone->mat.z = temp.z;                                                        \
        }                                                                                \
    }

#define SF_FF_FLIP(mtx)                                                                  \
    (mtx).m[0][1] = -(mtx).m[0][1];                                                      \
    (mtx).m[1][0] = -(mtx).m[1][0];                                                      \
    (mtx).m[1][2] = -(mtx).m[1][2];                                                      \
    (mtx).m[2][1] = -(mtx).m[2][1]
static inline uint8_t SfFfHipAdjust(SfFfState *state)
{
    register int32_t r asm("$6") = 0; /* FORCED: register hint */
    if (state->mode == 1 && SfFfBitTest((uint32_t *)state, 3)) {
        r = 1;
    }
    return r;
}

static inline void SfFfSlerpSetAmount(SfFfSlerp *info, int32_t amount, int32_t limit)
{
    info->t = 0;
    info->amount = amount;
    info->t = amount;
    if (amount > limit) {
        info->t = limit;
    } else if (amount < -limit) {
        info->t = -limit;
    } else {
        info->t = amount;
    }
}

/* Rotation matrix of a 12-bit YXZ angle vector. */
static inline void SfFfRotMatrix(SfFfVec *v, SfFfMatrix *m)
{
    SfFfShortVec angles = { v->x, v->y, v->z };

    RotMatrixYXZ(&angles, m);
}

/* Blend start toward end by amount (clamped to one turn); the result replaces start. */
static inline void SfFfQuatBlend(SfFfSlerp *info, SfFfVec *start, SfFfVec *end, int32_t amount)
{
    register SfFfVec *from asm("$16") = start; /* FORCED */

    info->flags &= ~2;
    EGSQuatSlerpInfoResetStartAndEnd(info, from, end);
    {
        register SfFfVec *dst asm("$5") = from; /* FORCED */
        SfFfSlerpSetAmount(info, amount, 4096);
        EGSQuatSlerp(info, dst);
    }
    {
        /* FORCED: retail reloads both fields and discards them */
        register int32_t step asm("$3") = info->amount;
        register int32_t current asm("$4");
        __asm__("" : : "r"(step));
        current = info->t;
        __asm__("" : : "r"(step), "r"(current));
    }
}

/* Rotation part-way (amount, clamped to one turn) from the angles to the target turn. */
static inline void SfFfBlendRotation(SfFfVec *from, SfFfVec *to, SfFfSlerp *blend, int32_t amount, SfFfMatrix *out)
{
    SfFfVec q;
    SfFfVec target;
    SfFfVec spare; /* FORCED: unused local that only sizes the helper frame (retail shares 48 bytes with SfFfUndoTilt) */

    EGSQuatFromYXZ(&from->x, &q);
    EGSQuatFromYXZ(&to->x, &target);
    SfFfQuatBlend(blend, &q, &target, amount);
    EGSQuatToMatrixRot(&q, out);
}
void iGameSysGobjForceFemaleSkeletonHackStep2(SfFfGobj *gobj)
{
    SfFfVec tilt;
    SfFfVec pos;
    SfFfVec rotated;
    SfFfVec delta;
    SfFfVec temp;
    SfFfSlerp blend;
    SfFfVec turn;
    SfFfMatrix local;
    SfFfMatrix world;
    int32_t type;
    register SfFfModel *model asm("$18"); /* FORCED: register hint (retail model s2, type s1) */
    SfFfBone *bone;
    SfFfFrame *frame;
    int32_t male;
    int32_t axis;
    int32_t row;
    int32_t i;
    uint8_t adjust;

    model = gobj->model;
    type = iBonesModGetSkeletonType(gobj);
    axis = 1;
    male = type == 4;
    if (!male) {
        SF_FF_SCALE(5, mBonesModArmLength[type][0], 31);
        SF_FF_SCALE(11, mBonesModArmLength[type][1], 34);
        SF_FF_SCALE(3, mBonesModArmLength[type][2], 29);
        SF_FF_SCALE(9, mBonesModArmLength[type][3] - 2, 28);
    }
    if (!gMultiPlayerFlag) {
        tilt = D_8010E30C;
        SF_FF_SHIFT(13, i == 13 || i == 0 || i == 5 || i == 11 || i == 3 || i == 9 || i == 2 || i == 8);
        SF_FF_SHIFT(6, i == 6 || i == 4 || i == 1);
        SF_FF_SHIFT(12, i == 12 || i == 10 || i == 7);
    }
    turn = D_8010E31C;
    {
        /* FORCED: register hint + barrier keep the adjust copy at the join in s3 (retail schedule) */
        register uint8_t enabled asm("$19") = SfFfHipAdjust(gobj->state);
        __asm__ volatile("" : "=r"(enabled) : "0"(enabled));
        adjust = enabled;
    }
    type = mBonesModButtSwayClamp[type];
    if (adjust) {
        temp.x = -model->angles[56];
        temp.y = model->angles[57];
        temp.z = -model->angles[58];
        SfFfBlendRotation(&temp, &turn, &blend, type, &local);
        SF_FF_FLIP(local);
    }
    bone = model->bones[14];
    {
        SfFfVec undo;
        SfFfMatrix rotation;

        undo = D_8010E32C;
        SfFfRotMatrix(&undo, &rotation);
        if (!adjust) {
            MulMatrix0(&bone->mat, &rotation, &bone->mat);
        } else {
            SfFfMatrix *m;

            MulMatrix0(&local, &rotation, &bone->mat);
            m = gobj->model->frame; /* FORCED: re-read of the model the local holds (model->frame: 2,424 B) */
            world.m[0][0] = m->m[0][0];
            world.m[0][1] = -m->m[0][1];
            world.m[0][2] = m->m[0][2];
            world.m[1][0] = -m->m[1][0];
            world.m[1][1] = m->m[1][1];
            world.m[1][2] = -m->m[1][2];
            world.m[2][0] = m->m[2][0];
            world.m[2][1] = -m->m[2][1];
            world.m[2][2] = m->m[2][2];
            world.x = m->x;
            world.y = -m->y;
            world.z = m->z;
            SF_FF_FLIP(world);
            MulMatrix0(&world, &bone->mat, &bone->mat);
        }
    }
    bone->frame->dirty = 1;
    iBonesModRotateLegsAndArms(gobj);
}