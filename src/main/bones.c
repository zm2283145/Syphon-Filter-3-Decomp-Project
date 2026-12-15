/* SF3 unit: game_sys_force_female_skeleton | iGameSysGobjForceFemaleSkeletonHackStep1 */
#include "sf3/recovered.h"

/* iGameSysGobjForceFemaleSkeletonHackStep1: SYPHON.MAP name (SF2 counterpart by size 336 and references iBonesModGetSkeletonType, mBonesModShoulderWidth, mBonesModArmLength). Writes per-skeleton shoulder width and arm lengths into the bone frames. The comparison kept in a boolean local reproduces retail's xori/beqz. */

typedef struct SfBoneFrame {
    uint8_t pad_00[0x14];
    int32_t x_14;
    int32_t y_18;
    uint8_t pad_1c[0x10];
    uint8_t dirty_2c;
} SfBoneFrame;
typedef struct SfBone {
    uint8_t pad_00[0x20];
    SfBoneFrame *frame_20;
} SfBone;

void iGameSysGobjForceFemaleSkeletonHackStep1(uint8_t *gobj)
{
    extern uint8_t mBonesModShoulderWidth[];
    extern uint8_t mBonesModArmLength[][4];
    extern int32_t iBonesModGetSkeletonType(uint8_t *gobj);
    uint8_t *model = *(uint8_t **)(gobj + 8);
    int32_t type = iBonesModGetSkeletonType(gobj);
    SfBone *bone;

    int32_t male = type == 4;
    if (male)
        return;
    bone = (*(SfBone ***)(model + 0x18))[5];
    bone->frame_20->x_14 = mBonesModShoulderWidth[type];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[11];
    bone->frame_20->x_14 = -mBonesModShoulderWidth[type];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[3];
    bone->frame_20->y_18 = mBonesModArmLength[type][0];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[9];
    bone->frame_20->y_18 = mBonesModArmLength[type][1];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[2];
    bone->frame_20->y_18 = mBonesModArmLength[type][2];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[8];
    bone->frame_20->y_18 = mBonesModArmLength[type][3];
}

/* SF3 unit: game_sys_force_female_skeleton_step2 | iGameSysGobjForceFemaleSkeletonHackStep2 */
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
/* SF3 unit: shrink_player_when_crawling | iShrinkPlayerWhenCrawling */
#include "sf3/recovered.h"

/* iShrinkPlayerWhenCrawling: SYPHON.MAP name (SF2 order: after iGameSysGobjForceFemaleSkeletonHackStep2, before BonesModLengths, which calls it). */

typedef struct SfShrinkVector { int32_t vx, vy, vz, pad; } SfShrinkVector;

/* iShrinkPlayerWhenCrawling (SYPHON.MAP; gPlayerInfo, EGSFrameGetPosition, EGSFrameSetPositionParent,
 * EGSMathFIXMul). For a player game object in a crawl-capable state (model flag bit 36 set, animation slot 0
 * free) it saves the 15 skeleton frame positions (work +0x128) on entering the crawl and sets them to a quarter
 * (FIX 0x400) while crawling; leaving the crawl restores the saved positions. The crawl flag lives at work +0x124.
 * The first scaled component is written through an integer-cast address (a non-aggregate store, so the next
 * load may pass it as in retail). */

void iShrinkPlayerWhenCrawling(uint8_t *gobj)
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
    extern struct { uint8_t *gobj_000; uint8_t pad_004[0x590]; uint8_t *gobj_594; } gPlayerInfo;
    extern void EGSFrameSetPositionParent(uint8_t *frame, int32_t *position);
    uint8_t *work;
    uint8_t *crawl;
    SfShrinkVector *saved;
    uint8_t *anim;
    uint8_t *info;
    uint8_t shrink;
    int32_t *pos;
    int32_t i;
    int32_t scaled[3];

    if (gobj == gPlayerInfo.gobj_000 || gobj == gPlayerInfo.gobj_594) {
        work = *(uint8_t **)(gobj + 32);
        if (gobj != 0) {
            info = *(uint8_t **)(gobj + 8);
            if (info != 0 && (uint8_t)(gobj[38] - 1) < 2 && (*(uint32_t *)(*(uint8_t **)(info + 16) + 40) & 0x400000)
                && *(int32_t *)(gobj + 12) != 0 && !(info[8] & 0x10) && *(int32_t *)(info + 24) != 0) {
                shrink = 0;
                crawl = work + 292;
                saved = (SfShrinkVector *)(work + 296);
                anim = info;
                if (BIT_ARRAY_TEST(*(uint32_t **)(gobj + 16), 36) && *(int32_t *)anim == 0) {
                    shrink = 1;
                }
                if (*crawl == 0) {
                    if (shrink) {
                        for (i = 0, pos = (int32_t *)saved; i < 15; i++) {
                            uint8_t *frame = (*(uint8_t ***)(anim + 24))[i];
                            EGSFrameGetPosition((SfFrame *)frame, *(SfFrame **)(*(uint8_t **)(frame + 32) + 32), (uint32_t *)pos);
                            pos += 4;
                        }
                    }
                } else if (!shrink) {
                    for (i = 0, pos = (int32_t *)saved; i < 15; i++) {
                        EGSFrameSetPositionParent((*(uint8_t ***)(anim + 24))[i], pos);
                        pos += 4;
                    }
                }
                if (shrink) {
                    for (i = 0; i < 15; i++) {
                        *(int32_t *)((uint32_t)scaled + 0) = EGSMathFIXMul(saved[i].vx, 1024);
                        scaled[1] = EGSMathFIXMul(saved[i].vy, 1024);
                        scaled[2] = EGSMathFIXMul(saved[i].vz, 1024);
                        EGSFrameSetPositionParent((*(uint8_t ***)(anim + 24))[i], scaled);
                    }
                }
                *crawl = shrink;
            }
        }
    }
#undef BIT_ARRAY_TEST
}


/* SF3 unit: bones_mod_lengths | BonesModLengths */
#include "sf3/script.h"

/* SF2 prototype SYPHON.MAP names (BonesMod* sequence). The "applies to a player or to a gobj with
 * state bit 30" test is an inline helper returning uint8_t: the narrow return type gives retail's copy
 * of the result into v0 before the test. gPlayer2Info (second player record) and the helper name are guesses. */
extern SfAddress gPlayer2Info;

static inline uint8_t iBonesModApplies(SfAddress gobj)
{
    uint32_t result = 0;

    if (gobj == gPlayerInfo || gobj == gPlayer2Info
        || iBitArrayTest(30, *(uint32_t **)(uintptr_t)(gobj + 0x10u))) {
        result = 1;
    }
    return result;
}
void iGameSysGobjForceFemaleSkeletonHackStep1(SfAddress gobj);
void iShrinkPlayerWhenCrawling(SfAddress gobj);

void BonesModLengths(SfAddress gobj)
{
    if (iBonesModApplies(gobj)) {
        iGameSysGobjForceFemaleSkeletonHackStep1(gobj);
        iShrinkPlayerWhenCrawling(gobj);
    }
}
/* SF3 unit: bones_mod_scales_and_angles | BonesModScalesAndAngles */
#include "sf3/script.h"

/* SF2 prototype SYPHON.MAP names (BonesMod* sequence). The "applies to a player or to a gobj with
 * state bit 30" test is an inline helper returning uint8_t: the narrow return type gives retail's copy
 * of the result into v0 before the test. gPlayer2Info (second player record) and the helper name are guesses. */
extern SfAddress gPlayer2Info;

static inline uint8_t iBonesModApplies(SfAddress gobj)
{
    uint32_t result = 0;

    if (gobj == gPlayerInfo || gobj == gPlayer2Info
        || iBitArrayTest(30, *(uint32_t **)(uintptr_t)(gobj + 0x10u))) {
        result = 1;
    }
    return result;
}
void iGameSysGobjForceFemaleSkeletonHackStep2(SfAddress gobj);

void BonesModScalesAndAngles(SfAddress gobj)
{
    if (iBonesModApplies(gobj)) {
        iGameSysGobjForceFemaleSkeletonHackStep2(gobj);
    }
}
/* SF3 unit: bones_mod_undo | BonesModUndo */
#include "sf3/script.h"

/* SF2 prototype SYPHON.MAP names (BonesMod* sequence). The "applies to a player or to a gobj with
 * state bit 30" test is an inline helper returning uint8_t: the narrow return type gives retail's copy
 * of the result into v0 before the test. gPlayer2Info (second player record) and the helper name are guesses. */
extern SfAddress gPlayer2Info;

static inline uint8_t iBonesModApplies(SfAddress gobj)
{
    uint32_t result = 0;

    if (gobj == gPlayerInfo || gobj == gPlayer2Info
        || iBitArrayTest(30, *(uint32_t **)(uintptr_t)(gobj + 0x10u))) {
        result = 1;
    }
    return result;
}
void EGSFrameUpdateHierarchy(SfAddress frame);

void BonesModUndo(SfAddress gobj)
{
    if (iBonesModApplies(gobj)) {
        EGSFrameUpdateHierarchy(*(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 8u) + 0xcu));
    }
}
/* SF3 unit: matrix_180_around_y | MATRIX_180_AROUND_Y */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/bones_matrix_transforms.c, SF2 retail 0x800C0020); names from the SF2 SYPHON.MAP. */

void MATRIX_180_AROUND_Y(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[0][0];
    m[3] = v[0][1];
    m[6] = v[0][2];
    m[1] = v[1][0];
    m[4] = v[1][1];
    m[7] = v[1][2];
    m[2] = v[2][0];
    m[5] = v[2][1];
    m[8] = v[2][2];
}

/* SF3 unit: legs_matrix_transform_after_get | LEGS_MATRIX_TRANSFORM_AFTER_GET */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/bones_matrix_transforms.c, SF2 retail 0x800C0118); names from the SF2 SYPHON.MAP. */

void LEGS_MATRIX_TRANSFORM_AFTER_GET(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[0][0];
    m[3] = v[0][1];
    m[6] = v[0][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

/* SF3 unit: legs_matrix_transform_before_set | LEGS_MATRIX_TRANSFORM_BEFORE_SET */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/bones_matrix_transforms.c, SF2 retail 0x800C021C); names from the SF2 SYPHON.MAP. */

void LEGS_MATRIX_TRANSFORM_BEFORE_SET(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[0][0];
    m[3] = v[0][1];
    m[6] = v[0][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

/* SF3 unit: ruarm_matrix_transform_after_get | RUARM_MATRIX_TRANSFORM_AFTER_GET */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/bones_matrix_transforms.c, SF2 retail 0x800C0320); names from the SF2 SYPHON.MAP. */

void RUARM_MATRIX_TRANSFORM_AFTER_GET(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    m[0] = v[2][0];
    m[3] = v[2][1];
    m[6] = v[2][2];
    m[1] = v[0][0];
    m[4] = v[0][1];
    m[7] = v[0][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

/* SF3 unit: ruarm_matrix_transform_before_set | RUARM_MATRIX_TRANSFORM_BEFORE_SET */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/bones_matrix_transforms.c, SF2 retail 0x800C0414); names from the SF2 SYPHON.MAP. */

void RUARM_MATRIX_TRANSFORM_BEFORE_SET(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[1][0];
    m[3] = v[1][1];
    m[6] = v[1][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[0][0];
    m[5] = v[0][1];
    m[8] = v[0][2];
}

/* SF3 unit: luarm_matrix_transform_after_get | LUARM_MATRIX_TRANSFORM_AFTER_GET */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/bones_matrix_transforms.c, SF2 retail 0x800C050C); names from the SF2 SYPHON.MAP. */

void LUARM_MATRIX_TRANSFORM_AFTER_GET(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[2][0];
    m[3] = v[2][1];
    m[6] = v[2][2];
    m[1] = v[0][0];
    m[4] = v[0][1];
    m[7] = v[0][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

/* SF3 unit: luarm_matrix_transform_before_set | LUARM_MATRIX_TRANSFORM_BEFORE_SET */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/bones_matrix_transforms.c, SF2 retail 0x800C0604); names from the SF2 SYPHON.MAP. */

void LUARM_MATRIX_TRANSFORM_BEFORE_SET(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[1][0];
    m[3] = v[1][1];
    m[6] = v[1][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[0][0];
    m[5] = v[0][1];
    m[8] = v[0][2];
}

/* SF3 unit: bones_state | iBonesModGetSkeletonState */
#include "sf3/recovered.h"

uint32_t iBonesModGetSkeletonState(uint8_t a0, uint8_t a1, uint8_t a2,
                                   uint8_t a3, uint8_t a4, uint8_t a5)
{
    uint32_t state = a0 != 0;
    if (a1) state = 2;
    if (a2) state = 3;
    if (a3) state = 4;
    if (a4) state = 5;
    if (a5) state = 6;
    return state;
}

/* SF3 unit: bones_mod_rotate_leg | iBonesModRotateLeg */
/* Adapted from the MIT SF2 team source src/recovered/sf2_bones_mod_rotate_leg.c.
 * FORCED: register bindings, empty compiler constraints, scratch layout,
 * indexed pointer arithmetic and volatile mirrored component accesses. */
#include "sf3/recovered.h"

void iBonesModRotateLeg(uint8_t *input_skeleton, int32_t side, const int32_t *axis, int32_t tilt_amount,
                        int32_t bend_amount, int32_t alternate_tilt, int32_t alternate_bend,
                        const uint8_t *input_flags)
{
    typedef struct LegMatrix {
        uint16_t rotation[9];
        uint16_t pad;
        int32_t position[3];
    } LegMatrix;
    typedef struct LegBone {
        LegMatrix matrix;
        uint8_t *frame;
    } LegBone;
    typedef union LegRotationScratch {
        LegMatrix matrix;
        struct {
            int32_t angle[4];
            uint32_t normal[4];
        } tilt;
    } LegRotationScratch;
    extern void EGSQuatFromAngleAxis(int32_t * angle_axis, int32_t * quat);
    extern void EGSQuatToMatrixRot(int32_t * quat, uint16_t * rotation);
    extern void MulMatrix0(const LegMatrix *left, const LegMatrix *right, LegMatrix *out);
    extern void CompMatrixLV(const LegMatrix *left, const LegMatrix *right, LegMatrix *out);
    struct {
        LegMatrix upper;
        LegMatrix lower;
        int32_t knee[4];
        int32_t hip[4];
        int32_t foot[4];
        LegMatrix combined;
        int32_t tilt_axis[4];
        int32_t shared_axis[4];
        LegRotationScratch rotation;
        int32_t final_origin[4];
        int32_t final_angle[4];
        uint32_t final_normal[4];
    } scratch;
    register uint8_t *skeleton __asm__("$8");
    const uint8_t *flags;
    register int32_t alt_tilt __asm__("$10");
    register int32_t alt_bend __asm__("$9");
    register uint8_t *bones __asm__("$5");
    register LegBone *upper_bone __asm__("$17");
    register LegBone *lower_bone __asm__("$18");
    register LegBone *foot_bone __asm__("$20");
    register const int32_t *bend_axis __asm__("$23");
    int32_t tilt_scale;
    int32_t bend_scale;
    int32_t sign;
    register uint8_t tilt;
    int32_t *normalized_axis;
    register int32_t upper_index __asm__("$2");
    register int32_t lower_index __asm__("$4");
    register int32_t foot_index __asm__("$3");
    int32_t magnitude;
    int32_t mirror_x;
    int32_t mirror_y;
    int32_t mirror_z;

#define COPY_MIRRORED_ROT(dst, src)                                                                          \
    do {                                                                                                     \
        (dst).rotation[0] = (src).rotation[0];                                                               \
        (dst).rotation[1] = -(src).rotation[1];                                                              \
        (dst).rotation[2] = (src).rotation[2];                                                               \
        (dst).rotation[3] = -(src).rotation[3];                                                              \
        (dst).rotation[4] = (src).rotation[4];                                                               \
        (dst).rotation[5] = -(src).rotation[5];                                                              \
        (dst).rotation[6] = (src).rotation[6];                                                               \
        (dst).rotation[7] = -(src).rotation[7];                                                              \
        (dst).rotation[8] = (src).rotation[8];                                                               \
    } while (0)
#define COPY_MIRRORED_POS(dst, src)                                                                          \
    do {                                                                                                     \
        register int32_t y __asm__("$2");                                                                    \
        register int32_t z __asm__("$3");                                                                    \
        y = (src)[0];                                                                                        \
        (dst)[0] = y;                                                                                        \
        y = (src)[1];                                                                                        \
        (dst)[1] = y;                                                                                        \
        z = (src)[2];                                                                                        \
        y = -y;                                                                                              \
        (dst)[1] = y;                                                                                        \
        (dst)[2] = z;                                                                                        \
    } while (0)
    tilt_scale = tilt_amount;
    flags = input_flags;
    __asm__("" : "=r"(flags) : "0"(flags));
    bend_scale = bend_amount;
    alt_tilt = alternate_tilt;
    __asm__("" : "=r"(bend_scale) : "0"(bend_scale));
    __asm__("" : "=r"(alt_tilt) : "0"(alt_tilt));
    skeleton = input_skeleton;
    __asm__("" : "=r"(skeleton) : "0"(skeleton));
    bend_axis = axis;
    __asm__("" : "=r"(bend_axis) : "0"(bend_axis));
    __asm__("" : : : "$30");
    __asm__("" : : : "memory");
    {
        unsigned bits;
        bits = flags[1];
        alt_bend = alternate_bend;
        tilt = 0;
        if (bits & 0x80) {
            bits = flags[0] & 4;
            bits = bits == 0;
            tilt = bits;
        }
    }
    if (side == 1) {
        upper_index = 12;
        lower_index = 10;
        foot_index = 7;
        sign = 1;
    } else {
        upper_index = 6;
        lower_index = 4;
        foot_index = 1;
        sign = -1;
    }
    upper_index <<= 2;
    lower_index <<= 2;
    bones = *(uint8_t **)(skeleton + 24);
    __asm__("" : "=r"(bones) : "0"(bones));
    foot_index <<= 2;
    upper_index += (uintptr_t)bones;
    lower_index += (uintptr_t)bones;
    foot_index += (uintptr_t)bones;
    upper_bone = *(LegBone **)(uintptr_t)upper_index;
    lower_bone = *(LegBone **)(uintptr_t)lower_index;
    foot_bone = *(LegBone **)(uintptr_t)foot_index;
    scratch.upper.rotation[0] = upper_bone->matrix.rotation[0];
    {
        int32_t half = upper_bone->matrix.rotation[1];
        mirror_x = -half;
    }
    scratch.upper.rotation[1] = mirror_x;
    scratch.upper.rotation[2] = upper_bone->matrix.rotation[2];
    scratch.upper.rotation[3] = -upper_bone->matrix.rotation[3];
    mirror_y = upper_bone->matrix.rotation[4];
    scratch.upper.rotation[4] = mirror_y;
    scratch.upper.rotation[5] = -upper_bone->matrix.rotation[5];
    scratch.upper.rotation[6] = upper_bone->matrix.rotation[6];
    {
        int32_t half = upper_bone->matrix.rotation[7];
        mirror_z = -half;
    }
    scratch.upper.rotation[7] = mirror_z;
    scratch.upper.rotation[8] = upper_bone->matrix.rotation[8];
    COPY_MIRRORED_ROT(scratch.lower, lower_bone->matrix);
    scratch.lower.position[0] = lower_bone->matrix.position[0];
    scratch.lower.position[1] = -lower_bone->matrix.position[1];
    scratch.lower.position[2] = lower_bone->matrix.position[2];
    COPY_MIRRORED_POS(scratch.knee, upper_bone->matrix.position);
    COPY_MIRRORED_POS(scratch.hip, lower_bone->matrix.position);
    COPY_MIRRORED_POS(scratch.foot, foot_bone->matrix.position);
    __asm__("" : : : "memory");
    if (flags[2] & 2) {
        int32_t x = (int16_t)mirror_x;
        int32_t y = (int16_t)mirror_y;
        int32_t z = (int16_t)mirror_z;
        scratch.tilt_axis[0] = x;
        x = -x;
        scratch.tilt_axis[1] = y;
        y = -y;
        scratch.tilt_axis[2] = z;
        z = -z;
        scratch.tilt_axis[0] = x;
        scratch.tilt_axis[1] = y;
        scratch.tilt_axis[2] = z;
        if (y > 0) {
            bend_scale = -alt_bend;
            tilt_scale = -alt_tilt;
        }
    }
    if (tilt) {
        register int32_t *angle_data __asm__("$16");
        register int32_t *quat_data __asm__("$19");
        /* Keep the multiply in the tilt branch's delay slot. */
        tilt_scale *= sign;
        __asm__("" : : "l"(tilt_scale));

        normalized_axis = scratch.tilt_axis;
        scratch.tilt_axis[0] = scratch.hip[0] - scratch.knee[0];
        scratch.tilt_axis[1] = scratch.hip[1] - scratch.knee[1];
        scratch.tilt_axis[2] = scratch.hip[2] - scratch.knee[2];
        GTEMath_VectorNormal((const uint32_t *)normalized_axis, (uint32_t *)normalized_axis);
        scratch.tilt_axis[0] = EGSMathFIXMul(scratch.tilt_axis[0], tilt_scale);
        scratch.tilt_axis[1] = EGSMathFIXMul(scratch.tilt_axis[1], tilt_scale);
        scratch.tilt_axis[2] = EGSMathFIXMul(scratch.tilt_axis[2], tilt_scale);
        magnitude = EGSMath_VectorGetModulusAndNormalize((const SfOffset4 *)normalized_axis,
                                                         scratch.rotation.tilt.normal);
        quat_data = scratch.shared_axis;
        __asm__("" : "=r"(quat_data) : "0"(quat_data));
        if (magnitude < 0)
            magnitude += 4095;
        angle_data = scratch.rotation.tilt.angle;
        __asm__("" : "=r"(angle_data) : "0"(angle_data));
        scratch.rotation.tilt.angle[0] = magnitude >> 12;
        scratch.rotation.tilt.angle[1] = scratch.rotation.tilt.normal[0];
        scratch.rotation.tilt.angle[2] = scratch.rotation.tilt.normal[1];
        scratch.rotation.tilt.angle[3] = scratch.rotation.tilt.normal[2];
        EGSQuatFromAngleAxis(angle_data, quat_data);
        EGSQuatToMatrixRot(quat_data, scratch.combined.rotation);
    }
    {
        int32_t negative_sign = -sign;
        bend_scale *= negative_sign;
    }
    scratch.shared_axis[0] = EGSMathFIXMul(bend_axis[0], bend_scale);
    {
        int32_t result = EGSMathFIXMul(bend_axis[1], bend_scale);
        scratch.shared_axis[1] = result;
    }
    {
        int32_t component;
        __asm__("" : : : "memory");
        component = bend_axis[2];
        scratch.shared_axis[2] = EGSMathFIXMul(component, bend_scale);
    }
    magnitude =
        EGSMath_VectorGetModulusAndNormalize((const SfOffset4 *)scratch.shared_axis, scratch.final_normal);
    {
        register int32_t *angle_data __asm__("$16");
        register int32_t *quat_data __asm__("$19") = scratch.final_origin;
        __asm__("" : "=r"(quat_data) : "0"(quat_data));
        if (magnitude < 0)
            magnitude += 4095;
        angle_data = scratch.final_angle;
        __asm__("" : "=r"(angle_data) : "0"(angle_data));
        scratch.final_angle[0] = magnitude >> 12;
        scratch.final_angle[1] = scratch.final_normal[0];
        scratch.final_angle[2] = scratch.final_normal[1];
        scratch.final_angle[3] = scratch.final_normal[2];
        EGSQuatFromAngleAxis(angle_data, quat_data);
        /* As in MovementGobjUpdatePosition, recompute the matrix address after conversion. */
        __asm__("" : : "i"(&&compose));
        EGSQuatToMatrixRot(quat_data, scratch.rotation.matrix.rotation);
    compose:;
    }

    {
        unsigned use_tilt = tilt;
        LegMatrix *rotation_src;
        /* The rotation scratch starts at sp+192 in the retail frame. */
        rotation_src = &scratch.rotation.matrix;
        if (use_tilt) {
            MulMatrix0(rotation_src, &scratch.combined, &scratch.combined);
        } else {
            scratch.combined = scratch.rotation.matrix;
        }
    }

    scratch.final_origin[0] = -scratch.knee[0];
    scratch.final_origin[1] = -scratch.knee[1];
    scratch.final_origin[2] = -scratch.knee[2];
    ApplyMatrixLV((const uint8_t *)&scratch.combined, (const uint32_t *)scratch.final_origin,
                  (uint32_t *)scratch.final_origin);
    {
        register int32_t x __asm__("$7");
        register int32_t z __asm__("$2");
        register int32_t y __asm__("$3");
        register int32_t delta_x __asm__("$2");
        register int32_t delta_y __asm__("$8");
        register int32_t delta_z __asm__("$9");
        LegMatrix *multiply_left = &scratch.combined;
        LegMatrix *multiply_right = &scratch.upper;
        LegMatrix *multiply_out;
        multiply_out = multiply_right;
        x = scratch.knee[0];
        delta_x = scratch.final_origin[0];
        y = scratch.knee[1];
        delta_y = scratch.final_origin[1];
        delta_z = scratch.final_origin[2];
        x += delta_x;
        __asm__("" : "=r"(x) : "0"(x));
        z = scratch.knee[2];
        y += delta_y;
        scratch.final_origin[0] = x;
        scratch.final_origin[1] = y;
        scratch.combined.position[0] = x;
        scratch.combined.position[1] = y;
        z += delta_z;
        scratch.final_origin[2] = z;
        scratch.combined.position[2] = z;
        MulMatrix0(multiply_left, multiply_right, multiply_out);
    }
    CompMatrixLV(&scratch.combined, &scratch.lower, &scratch.lower);
    ApplyMatrixLV((const uint8_t *)&scratch.combined, (const uint32_t *)scratch.foot,
                  (uint32_t *)scratch.foot);
    {
        register int32_t first __asm__("$3");
        register int32_t second __asm__("$2");
        register int32_t y __asm__("$5");
        register int32_t tx __asm__("$3");
        register int32_t ty __asm__("$4");
        register int32_t tz __asm__("$4");
#define READ_HALF(value, field) value = *(volatile uint16_t *)&field
        second = scratch.foot[0];
        tx = scratch.combined.position[0];
        y = scratch.foot[1];
        ty = scratch.combined.position[1];
        second += tx;
        y += ty;
        ((volatile int32_t *)scratch.foot)[0] = second;
        second = scratch.foot[2];
        tz = scratch.combined.position[2];
        READ_HALF(first, scratch.upper.rotation[1]);
        ((volatile int32_t *)scratch.foot)[1] = y;
        y = -y;
        ((volatile int32_t *)scratch.foot)[1] = y;
        ((volatile int32_t *)scratch.foot)[2] = second + tz;
        READ_HALF(second, scratch.upper.rotation[3]);
        first = -first;
        *(volatile uint16_t *)&scratch.upper.rotation[1] = first;
        READ_HALF(first, scratch.upper.rotation[5]);
        second = -second;
        *(volatile uint16_t *)&scratch.upper.rotation[3] = second;
        READ_HALF(second, scratch.upper.rotation[7]);
        first = -first;
        *(volatile uint16_t *)&scratch.upper.rotation[5] = first;
        READ_HALF(first, scratch.lower.rotation[1]);
        second = -second;
        *(volatile uint16_t *)&scratch.upper.rotation[7] = second;
        READ_HALF(second, scratch.lower.rotation[3]);
        first = -first;
        *(volatile uint16_t *)&scratch.lower.rotation[1] = first;
        READ_HALF(first, scratch.lower.rotation[5]);
        second = -second;
        *(volatile uint16_t *)&scratch.lower.rotation[3] = second;
        READ_HALF(second, scratch.lower.rotation[7]);
        first = -first;
        *(volatile uint16_t *)&scratch.lower.rotation[5] = first;
        first = scratch.lower.position[1];
        second = -second;
        *(volatile uint16_t *)&scratch.lower.rotation[7] = second;
        READ_HALF(second, scratch.upper.rotation[0]);
        scratch.lower.position[1] = -first;
        upper_bone->matrix.rotation[0] = second;
#undef READ_HALF
    }
    upper_bone->matrix.rotation[1] = scratch.upper.rotation[1];
    upper_bone->matrix.rotation[2] = scratch.upper.rotation[2];
    upper_bone->matrix.rotation[3] = scratch.upper.rotation[3];
    upper_bone->matrix.rotation[4] = scratch.upper.rotation[4];
    upper_bone->matrix.rotation[5] = scratch.upper.rotation[5];
    upper_bone->matrix.rotation[6] = scratch.upper.rotation[6];
    upper_bone->matrix.rotation[7] = scratch.upper.rotation[7];
    upper_bone->matrix.rotation[8] = scratch.upper.rotation[8];
    lower_bone->matrix = scratch.lower;
    foot_bone->matrix.position[0] = scratch.foot[0];
    foot_bone->matrix.position[1] = scratch.foot[1];
    foot_bone->matrix.position[2] = scratch.foot[2];
    upper_bone->frame[44] = 1;
    lower_bone->frame[44] = 1;
    foot_bone->frame[44] = 1;
#undef COPY_MIRRORED_POS
#undef COPY_MIRRORED_ROT
}

/* SF3 unit: bones_mod_rotate_arm | iBonesModRotateArm */
/* Adapted from the MIT SF2 team source src/recovered/sf2_bones_mod_rotate_arm.c.
 * FORCED: register bindings, empty compiler constraints, scratch layout,
 * indexed pointer arithmetic and volatile mirrored component accesses. */
#include "sf3/recovered.h"

void iBonesModRotateArm(uint8_t *input_skeleton, int32_t side, const int32_t *axis, int32_t amplitude,
                        int32_t input_alternate, const uint8_t *input_flags)
{
    typedef struct ArmMatrix {
        uint16_t rotation[9];
        uint16_t pad;
        int32_t position[3];
    } ArmMatrix;
    typedef struct ArmBone {
        ArmMatrix matrix;
        uint8_t *frame;
    } ArmBone;
    extern void EGSQuatFromAngleAxis(int32_t * angle_axis, int32_t * quat);
    extern void EGSQuatToMatrixRot(int32_t * quat, uint16_t * rotation);
    extern void MulMatrix0(const ArmMatrix *left, const ArmMatrix *right, ArmMatrix *out);
    extern void CompMatrixLV(const ArmMatrix *left, const ArmMatrix *right, ArmMatrix *out);
    ArmMatrix upper;
    ArmMatrix lower;
    int32_t shoulder[4];
    int32_t wrist[4];
    volatile int32_t bend[4];
    ArmMatrix rotate;
    int32_t scaled[4];
    int32_t origin[4];
    int32_t angle_axis[4];
    int32_t unit[4];
    register uint8_t *skeleton __asm__("$8");
    register int32_t alternate __asm__("$9");
    register const uint8_t *flags __asm__("$10");
    register uint8_t *bones __asm__("$5");
    register ArmBone *upper_bone __asm__("$17");
    register ArmBone *lower_bone __asm__("$19");
    register ArmBone *wrist_bone __asm__("$20");
    register int32_t blend __asm__("$16");
    register const int32_t *axis_data __asm__("$18");
    register int32_t sign __asm__("$7");
    register ArmMatrix *upper_result __asm__("$21");
    int32_t magnitude;
    register int32_t wrist_index __asm__("$3");
    register int32_t lower_index __asm__("$4");
    register int32_t upper_index __asm__("$2");
    register int32_t mirrored_x __asm__("$5");
    register int32_t mirrored_y __asm__("$6");
    register int32_t mirrored_z __asm__("$4");

#define KEEP_INT(value) __asm__("" : "=r"(value) : "0"(value))
#define COPY_MIRRORED_ROT(dst, src)                                                                          \
    do {                                                                                                     \
        (dst).rotation[0] = (src).rotation[0];                                                               \
        (dst).rotation[1] = -(src).rotation[1];                                                              \
        (dst).rotation[2] = (src).rotation[2];                                                               \
        (dst).rotation[3] = -(src).rotation[3];                                                              \
        (dst).rotation[4] = (src).rotation[4];                                                               \
        (dst).rotation[5] = -(src).rotation[5];                                                              \
        (dst).rotation[6] = (src).rotation[6];                                                               \
        (dst).rotation[7] = -(src).rotation[7];                                                              \
        (dst).rotation[8] = (src).rotation[8];                                                               \
    } while (0)
    alternate = input_alternate;
    flags = input_flags;
    __asm__("" : "=r"(alternate), "=r"(flags) : "0"(alternate), "1"(flags));
    skeleton = input_skeleton;
    KEEP_INT(skeleton);
    axis_data = axis;
    KEEP_INT(axis_data);
    blend = amplitude;
    KEEP_INT(blend);
    if (!alternate)
        return;
    if (side == 1) {
        upper_index = 11;
        lower_index = 9;
        wrist_index = 8;
        sign = 1;
    } else {
        upper_index = 5;
        lower_index = 3;
        wrist_index = 2;
        sign = -1;
    }
    upper_index <<= 2;
    lower_index <<= 2;
    __asm__(""
            : "=r"(lower_index), "=r"(upper_index), "=r"(sign)
            : "0"(lower_index), "1"(upper_index), "2"(sign));
    bones = *(uint8_t **)(skeleton + 24);
    __asm__("" : "=r"(bones) : "0"(bones));
    wrist_index <<= 2;
    upper_index += (uintptr_t)bones;
    lower_index += (uintptr_t)bones;
    wrist_index += (uintptr_t)bones;
    upper_bone = *(ArmBone **)(uintptr_t)upper_index;
    lower_bone = *(ArmBone **)(uintptr_t)lower_index;
    wrist_bone = *(ArmBone **)(uintptr_t)wrist_index;
    __asm__(""
            : "=r"(upper_bone), "=r"(lower_bone), "=r"(wrist_bone), "=r"(blend)
            : "0"(upper_bone), "1"(lower_bone), "2"(wrist_bone), "3"(blend));
    upper.rotation[0] = upper_bone->matrix.rotation[0];
    mirrored_x = -(int32_t)upper_bone->matrix.rotation[1];
    upper.rotation[1] = mirrored_x;
    upper.rotation[2] = upper_bone->matrix.rotation[2];
    upper.rotation[3] = -upper_bone->matrix.rotation[3];
    mirrored_y = upper_bone->matrix.rotation[4];
    upper.rotation[4] = mirrored_y;
    upper.rotation[5] = -upper_bone->matrix.rotation[5];
    upper.rotation[6] = upper_bone->matrix.rotation[6];
    mirrored_z = -(int32_t)upper_bone->matrix.rotation[7];
    upper.rotation[7] = mirrored_z;
    upper.rotation[8] = upper_bone->matrix.rotation[8];
    COPY_MIRRORED_ROT(lower, lower_bone->matrix);
    lower.position[0] = lower_bone->matrix.position[0];
    upper_result = &upper;
    __asm__("" : "=r"(upper_result) : "0"(upper_result));
    {
        register int32_t tmp __asm__("$2");
        register int32_t last __asm__("$3");
        /* The shifts fill the translation loads' delay slots on the retail compiler. */
#define LOAD_SHIFT(value, field, half, shift)                                                                \
    value = *(volatile int32_t *)&field;                                                                     \
    __asm__("" : "=r"(half) : "0"(half), "r"(value));                                                        \
    half = shift(half);                                                                                      \
    KEEP_INT(half)
#define sll(n) ((uint32_t)(n) << 16)
#define sra(n) ((int32_t)(n) >> 16)
        LOAD_SHIFT(tmp, lower_bone->matrix.position[1], mirrored_x, sll);
        lower.position[1] = -tmp;
        LOAD_SHIFT(tmp, lower_bone->matrix.position[2], mirrored_x, sra);
        lower.position[2] = tmp;

        LOAD_SHIFT(tmp, upper_bone->matrix.position[0], mirrored_y, sll);
        shoulder[0] = tmp;
        LOAD_SHIFT(tmp, upper_bone->matrix.position[1], mirrored_y, sra);
        ((volatile int32_t *)shoulder)[1] = tmp;
        last = upper_bone->matrix.position[2];
        KEEP_INT(last);
        shoulder[1] = -tmp;
        shoulder[2] = last;

        LOAD_SHIFT(tmp, wrist_bone->matrix.position[0], mirrored_z, sll);
        wrist[0] = tmp;
        LOAD_SHIFT(tmp, wrist_bone->matrix.position[1], mirrored_z, sra);
#undef LOAD_SHIFT
#undef sll
#undef sra
        ((volatile int32_t *)wrist)[1] = tmp;
        last = wrist_bone->matrix.position[2];
        KEEP_INT(last);
        tmp = -tmp;
        KEEP_INT(tmp);
        bend[0] = mirrored_x;
        bend[1] = mirrored_y;
        bend[2] = mirrored_z;
        mirrored_x = -mirrored_x;
        mirrored_y = -mirrored_y;
        mirrored_z = -mirrored_z;
        wrist[1] = tmp;
        bend[0] = mirrored_x;
        bend[1] = mirrored_y;
        bend[2] = mirrored_z;
        wrist[2] = last;
        if (mirrored_y > 0)
            blend = -alternate;
        if (mirrored_y >= 0 && !(flags[2] & 1))
            return;
    }

    {
        register int32_t negative_sign __asm__("$2") = -sign;
        KEEP_INT(negative_sign);
        blend *= negative_sign;
    }
    scaled[0] = EGSMathFIXMul(axis_data[0], blend);
    {
        register int32_t y_scale __asm__("$2") = EGSMathFIXMul(axis_data[1], blend);
        scaled[1] = y_scale;
        __asm__("" : : : "memory");
    }
    {
        register int32_t component __asm__("$4") = axis_data[2];

        scaled[2] = EGSMathFIXMul(component, blend);
    }
    magnitude = EGSMath_VectorGetModulusAndNormalize((const SfOffset4 *)scaled, (uint32_t *)unit);
    {
        register int32_t *angle_data __asm__("$16");
        axis_data = origin;
        KEEP_INT(axis_data);
        if (magnitude < 0)
            magnitude += 4095;
        angle_data = angle_axis;
        KEEP_INT(angle_data);
        angle_axis[0] = magnitude >> 12;
        angle_axis[1] = unit[0];
        angle_axis[2] = unit[1];
        angle_axis[3] = unit[2];
        EGSQuatFromAngleAxis(angle_data, (int32_t *)axis_data);
        /* As in MovementGobjUpdatePosition, recompute the matrix address after conversion. */
        __asm__("" : : "i"(&&compose));
        EGSQuatToMatrixRot((int32_t *)axis_data, rotate.rotation);
    compose:;
    }
    {
        register ArmMatrix *rotate_matrix __asm__("$16");
        register int32_t x __asm__("$7");
        register int32_t y __asm__("$3");
        register int32_t z __asm__("$2");
        register int32_t x_offset __asm__("$2");
        register int32_t y_offset __asm__("$8");
        register int32_t z_offset __asm__("$9");
        register ArmMatrix *multiply_left __asm__("$4");
        register ArmMatrix *multiply_right __asm__("$5");
        register ArmMatrix *multiply_out __asm__("$6");
        rotate_matrix = &rotate;
        KEEP_INT(rotate_matrix);
        origin[0] = -shoulder[0];
        origin[1] = -shoulder[1];
        origin[2] = -shoulder[2];
        ApplyMatrixLV((const uint8_t *)rotate_matrix, (const uint32_t *)axis_data, (uint32_t *)axis_data);
        multiply_left = rotate_matrix;
        multiply_right = upper_result;
        KEEP_INT(multiply_right);
        multiply_out = multiply_right;
        __asm__(""
                : "=r"(multiply_left), "=r"(multiply_right), "=r"(multiply_out)
                : "0"(multiply_left), "1"(multiply_right), "2"(multiply_out));
        x = shoulder[0];
        x_offset = origin[0];
        y = shoulder[1];
        y_offset = origin[1];
        z_offset = origin[2];
        x += x_offset;
        z = shoulder[2];
        y += y_offset;
        z += z_offset;
        origin[0] = x;
        origin[1] = y;
        rotate.position[0] = x;
        rotate.position[1] = y;
        origin[2] = z;
        rotate.position[2] = z;
        MulMatrix0(multiply_left, multiply_right, multiply_out);
        CompMatrixLV(rotate_matrix, &lower, &lower);
        {
            register const uint8_t *matrix_arg __asm__("$4") = (const uint8_t *)rotate_matrix;
            register uint32_t *wrist_arg __asm__("$5");
            wrist_arg = (uint32_t *)wrist;
            KEEP_INT(wrist_arg);
            ApplyMatrixLV(matrix_arg, wrist_arg, wrist_arg);
        }
    }
    {
        register int32_t first __asm__("$3");
        register int32_t second __asm__("$2");
        register int32_t y __asm__("$5");
        register int32_t tx __asm__("$3");
        register int32_t ty __asm__("$4");
        register int32_t tz __asm__("$4");
#define READ_HALF(value, field) value = *(volatile uint16_t *)&field
        second = wrist[0];
        tx = rotate.position[0];
        y = wrist[1];
        ty = rotate.position[1];
        second += tx;
        y += ty;
        KEEP_INT(y);
        ((volatile int32_t *)wrist)[0] = second;
        second = *(volatile int32_t *)&wrist[2];
        tz = *(volatile int32_t *)&rotate.position[2];
        READ_HALF(first, upper.rotation[1]);
        ((volatile int32_t *)wrist)[1] = y;
        y = -y;
        KEEP_INT(y);
        ((volatile int32_t *)wrist)[1] = y;
        __asm__ volatile("" : "=m"(wrist[1]) : "m"(wrist[1]), "r"(second), "r"(tz));
        ((volatile int32_t *)wrist)[2] = second + tz;
        READ_HALF(second, upper.rotation[3]);
        first = -first;
        *(volatile uint16_t *)&upper.rotation[1] = first;
        READ_HALF(first, upper.rotation[5]);
        second = -second;
        *(volatile uint16_t *)&upper.rotation[3] = second;
        READ_HALF(second, upper.rotation[7]);
        first = -first;
        *(volatile uint16_t *)&upper.rotation[5] = first;
        READ_HALF(first, lower.rotation[1]);
        second = -second;
        *(volatile uint16_t *)&upper.rotation[7] = second;
        READ_HALF(second, lower.rotation[3]);
        first = -first;
        *(volatile uint16_t *)&lower.rotation[1] = first;
        READ_HALF(first, lower.rotation[5]);
        second = -second;
        *(volatile uint16_t *)&lower.rotation[3] = second;
        READ_HALF(second, lower.rotation[7]);
        first = -first;
        *(volatile uint16_t *)&lower.rotation[5] = first;
        first = lower.position[1];
        KEEP_INT(first);
        second = -second;
        *(volatile uint16_t *)&lower.rotation[7] = second;
        READ_HALF(second, upper.rotation[0]);
        lower.position[1] = -first;
        upper_bone->matrix.rotation[0] = second;
#undef READ_HALF
    }
    upper_bone->matrix.rotation[1] = upper.rotation[1];
    upper_bone->matrix.rotation[2] = upper.rotation[2];
    upper_bone->matrix.rotation[3] = upper.rotation[3];
    upper_bone->matrix.rotation[4] = upper.rotation[4];
    upper_bone->matrix.rotation[5] = upper.rotation[5];
    upper_bone->matrix.rotation[6] = upper.rotation[6];
    upper_bone->matrix.rotation[7] = upper.rotation[7];
    upper_bone->matrix.rotation[8] = upper.rotation[8];
    lower_bone->matrix = lower;
    wrist_bone->matrix.position[0] = wrist[0];
    wrist_bone->matrix.position[1] = wrist[1];
    wrist_bone->matrix.position[2] = wrist[2];
    upper_bone->frame[44] = 1;
    lower_bone->frame[44] = 1;
    wrist_bone->frame[44] = 1;
#undef COPY_MIRRORED_ROT
#undef KEEP_INT
}

/* SF3 unit: bones_mod_rotate_limbs | iBonesModRotateLegsAndArms */
/* Adapted from the MIT SF2 team source src/recovered/sf2_bones_mod_rotate_limbs.c.
 * FORCED: register bindings, empty constraints, local aliases, volatile
 * accesses, indexed pointer arithmetic and split signed products. */
#include "sf3/recovered.h"

void iBonesModRotateLegsAndArms(uint8_t *input_actor)
{
    typedef struct SkeletonFlags {
        unsigned char rotate_arms : 1;
        unsigned char type_five : 1;
        unsigned char type_two : 1;
        unsigned char type_one : 1;
        unsigned char type_three : 1;
        unsigned char type_zero : 1;
        unsigned char type_four : 1;
        unsigned char movement_one : 1;
        unsigned char moving_left : 1;
        unsigned char moving_right : 1;
        unsigned char moving_forward : 1;
        unsigned char no_legs : 1;
        unsigned char no_arms : 1;
        unsigned char left_override : 1;
        unsigned char right_override : 1;
        unsigned char forward_override : 1;
        unsigned char arms_max : 1;
        unsigned char limbs_override : 1;
        unsigned char limbs_forward : 1;
        unsigned char special_arms : 1;
        unsigned char arms_direction : 1;
        unsigned char movement_two : 1;
        unsigned char movement_side : 1;
    } SkeletonFlags;
    extern int32_t iBonesModGetSkeletonType(uint8_t *);
    extern void iBonesModRotateLeg(uint8_t *, int32_t, const int32_t *, int32_t, int32_t, int32_t, int32_t,
                                   const uint8_t *);
    extern void iBonesModRotateArm(uint8_t *, int32_t, const int32_t *, int32_t, int32_t, const uint8_t *);
    extern int32_t mBonesModLegRotateAmount[6][7];
    extern int32_t mBonesModLegTwistAmount[6];
    extern int16_t mBonesModArmRotateAmount[6];
    /* Local views of the two player records, object info and equipment table. */
    extern SfAddress gPlayerInfoFar[];
    extern SfAddress gPlayer2InfoFar[];
    extern uint8_t *gameObjectsInfoAbs[];
    extern uint32_t bonesWeaponTable[][9];
    register uint8_t *actor __asm__("$20") = input_actor;
    register uint8_t *skeleton __asm__("$23");
    register int32_t type __asm__("$21");
    register int32_t *axis_arg __asm__("$22");
    register int32_t left __asm__("$19");
    register int32_t right __asm__("$17");
    register int32_t tilt __asm__("$18");
    register SkeletonFlags *flags_arg __asm__("$16");
    register uint32_t bit_one __asm__("$7");
    uint8_t first_flags;
    register uint8_t second_flags __asm__("$6");
    register unsigned initial_left __asm__("$6");
    register unsigned previous_byte __asm__("$2");
    int32_t axis[4];
    SkeletonFlags flags;
    int16_t *basis;
    unsigned state, index;

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define MOVEMENT (*(uint8_t *volatile *)(actor + 16))
#define BIT_SET(p, n, one, base_reg, bit_reg, mask_reg, word_reg, first)                                     \
    __extension__({                                                                                          \
        register uintptr_t base __asm__(base_reg) = (uintptr_t)(p);                                          \
        register int32_t bit __asm__(bit_reg);                                                               \
        register int32_t quotient __asm__("$2");                                                             \
        register unsigned misalignment __asm__("$2");                                                        \
        register uint32_t mask __asm__(mask_reg);                                                            \
        register uint32_t word __asm__(word_reg);                                                            \
        KEEP(base);                                                                                          \
        misalignment = base & 3;                                                                             \
        KEEP(misalignment);                                                                                  \
        bit = (n);                                                                                           \
        if (misalignment) {                                                                                  \
            register unsigned offset __asm__("$2") = misalignment << 3;                                      \
            KEEP(offset);                                                                                    \
            bit = offset + (n);                                                                              \
            base &= ~(uintptr_t)3;                                                                           \
        }                                                                                                    \
        if ((n) == 19)                                                                                       \
            initial_left = 0;                                                                                \
        quotient = bit >> 5;                                                                                 \
        if (__builtin_constant_p(one)) {                                                                     \
            bit &= 31;                                                                                       \
            mask = 1;                                                                                        \
            KEEP(mask);                                                                                      \
        } else                                                                                               \
            bit &= 31;                                                                                       \
        __asm__("" : "=r"(quotient), "=r"(bit) : "0"(quotient), "1"(bit));                                   \
        quotient <<= 2;                                                                                      \
        quotient += base;                                                                                    \
        KEEP(quotient);                                                                                      \
        if (first) {                                                                                         \
            mask = (__builtin_constant_p(one) ? mask : (one)) << bit;                                        \
            KEEP(mask);                                                                                      \
            word = *(const uint32_t *)(uintptr_t)quotient;                                                   \
            previous_byte = ((volatile uint8_t *)&flags)[1];                                                 \
        } else {                                                                                             \
            word = *(const uint32_t *)(uintptr_t)quotient;                                                   \
            KEEP(word);                                                                                      \
            mask = (__builtin_constant_p(one) ? mask : (one)) << bit;                                        \
        }                                                                                                    \
        if (first) {                                                                                         \
            word &= mask;                                                                                    \
            KEEP(word);                                                                                      \
            mask = -1;                                                                                       \
        }                                                                                                    \
        (word & mask) != 0;                                                                                  \
    })
    KEEP(actor);
    {
        register uint8_t *type_arg __asm__("$4") = input_actor;
        KEEP(type_arg);
        skeleton = *(uint8_t **)(actor + 8);
        KEEP(skeleton);
        type = iBonesModGetSkeletonType(type_arg);
    }
    KEEP(type);
    flags.rotate_arms = type != 4;
    flags.type_five = type == 5;
    flags.type_two = type == 2;
    flags.type_one = type == 1;
    flags.type_three = type == 3;
    flags.type_zero = type == 0;
    flags.type_four = type == 4;
    {
        register unsigned mode __asm__("$3");
        register uint8_t previous __asm__("$2") = ((uint8_t *)&flags)[0];
        register uint8_t *mv __asm__("$3");
        __asm__("" : : : "$7");
        mv = MOVEMENT;
        bit_one = 1;
        mode = mv[12];
        previous &= 127;
        mode ^= 1;
        KEEP(mode);
        mode = mode == 0;
        KEEP(mode);
        mode <<= 7;
        __asm__("" : "=r"(mode), "=r"(previous) : "0"(mode), "1"(previous));
        first_flags = previous | mode;
        KEEP(first_flags);
        ((uint8_t *)&flags)[0] = first_flags;
        __asm__("" : : : "$4", "memory");
    }
    {
        register unsigned first_enabled __asm__("$3");
        register uint8_t old __asm__("$5");
        register unsigned filtered __asm__("$3");
        register unsigned combined __asm__("$3");
        register unsigned enabled __asm__("$2");
        register uint8_t *current __asm__("$2");
        first_enabled = BIT_SET(MOVEMENT, 1, bit_one, "$3", "$4", "$4", "$3", 1);
        KEEP(first_enabled);
        previous_byte &= 254;
        old = previous_byte | first_enabled;
        ((uint8_t *)&flags)[1] = old;
        enabled = BIT_SET(MOVEMENT, 2, bit_one, "$4", "$3", "$3", "$2", 0);
        KEEP(enabled);
        enabled <<= 1;
        filtered = old & 253;
        old = filtered | enabled;
        ((uint8_t *)&flags)[1] = old;
        enabled = BIT_SET(MOVEMENT, 3, bit_one, "$4", "$3", "$3", "$2", 0);
        KEEP(enabled);
        enabled <<= 2;
        combined = (old & 251) | enabled;
        ((uint8_t *)&flags)[1] = combined;
        current = MOVEMENT;
        __asm__("" : "=r"(current) : "0"(current), "m"(((uint8_t *)&flags)[1]));
        enabled = current[12];
        combined &= 247;
        enabled = enabled == 6;
        KEEP(enabled);
        old = combined | (enabled << 3);
        KEEP(old);
        ((uint8_t *)&flags)[1] = old;
    }
    {
        register uint8_t old __asm__("$5") = ((uint8_t *)&flags)[1];
        register unsigned filtered __asm__("$3");
        register unsigned updated __asm__("$2");
        register unsigned lean __asm__("$5");
        updated = BIT_SET(MOVEMENT, 19, bit_one, "$4", "$3", "$3", "$2", 0);
        KEEP(updated);
        updated <<= 4;
        filtered = old & 239;
        updated = filtered | updated;
        lean = first_flags & 128;
        ((uint8_t *)&flags)[1] = updated;
        if (lean)
            initial_left = updated & 1;
        {
            register unsigned shifted __asm__("$3") = initial_left << 5;
            register unsigned byte __asm__("$4");
            register unsigned test __asm__("$2");
            register unsigned result __asm__("$3");
            updated &= 223;
            byte = updated | shifted;
            ((uint8_t *)&flags)[1] = byte;
            test = 0;
            if (lean) {
                test = byte & 2;
                KEEP(test);
                test = test != 0;
                KEEP(test);
            }
            result = test << 6;
            KEEP(result);
            test = byte & 191;
            KEEP(test);
            result = test | result;
            KEEP(result);
            ((uint8_t *)&flags)[1] = result;
        }
        flags.forward_override = lean && flags.moving_forward;
    }
    {
        register uint8_t *current __asm__("$3") = MOVEMENT;
        register unsigned action __asm__("$2");
        KEEP(current);
        action = current[12];
        KEEP(action);
        flags.arms_max =
            (unsigned)(action - 7) < 2 || BIT_SET(current, 13, bit_one, "$4", "$3", "$3", "$2", 0);
    }
    {
        register uint8_t *current __asm__("$4") = MOVEMENT;
        register unsigned action __asm__("$3");
        register unsigned override __asm__("$6");
        register unsigned prior __asm__("$2");
        register unsigned bits __asm__("$3");
        register unsigned byte __asm__("$4");
        register unsigned forward __asm__("$5");
        register unsigned trigger __asm__("$2");
        KEEP(current);
        action = current[12];
        KEEP(action);
        if (action == 9)
            goto enable_limbs;
        override = 0;
        KEEP(override);
        {
            register uint8_t *aligned __asm__("$5");
            unsigned enabled;
            aligned = current;
            KEEP(aligned);
            enabled = BIT_SET(aligned, 10, 1, "$5", "$4", "$3", "$2", 0);
            forward = 0;
            if (enabled) {
            enable_limbs:
                override = 1;
                KEEP(override);
                forward = 0;
                KEEP(forward);
            }
        }
        prior = ((uint8_t *)&flags)[2];
        bits = override << 1;
        byte = (prior & 253) | bits;
        trigger = byte & 2;
        ((uint8_t *)&flags)[2] = byte;
        if (trigger) {
            register unsigned mask __asm__("$2") = ((uint8_t *)&flags)[1] & 4;
            KEEP(mask);
            forward = mask != 0;
        }
        bits = forward << 2;
        prior = (byte & 251) | bits;
        ((uint8_t *)&flags)[2] = prior;
    }
    {
        register uint8_t *current __asm__("$4") = MOVEMENT;
        register unsigned action __asm__("$3");
        KEEP(current);
        action = current[12];
        KEEP(action);
        flags.special_arms = action == 4 || BIT_SET(current, 12, 1, "$5", "$4", "$3", "$2", 0);
    }
    flags.arms_direction = flags.special_arms && BIT_SET(MOVEMENT, 32, 1, "$5", "$4", "$3", "$2", 0);
    flags.movement_two = MOVEMENT[12] == 2;
    flags.movement_side = flags.movement_two && (flags.moving_right || flags.moving_forward);
    if (!flags.rotate_arms && !(flags.type_four && flags.forward_override))
        return;

    {
        register int32_t y __asm__("$2");
        register int32_t z __asm__("$3");
        basis = *(int16_t **)(skeleton + 12);
        KEEP(basis);
        second_flags = ((uint8_t *)&flags)[1];
        KEEP(second_flags);
        axis[0] = basis[2];
        y = basis[5];
        __asm__("" : : "r"(y), "m"(axis[0]) : "$22");
        axis_arg = axis;
        __asm__("" : "=r"(axis_arg) : "0"(axis_arg), "r"(y));
        *(volatile int32_t *)&axis[1] = y;
        __asm__("" : "=r"(basis) : "0"(basis), "m"(axis[1]));
        z = basis[8];
        KEEP(z);
        KEEP(axis_arg);
        *(volatile int32_t *)&axis[1] = -y;
        axis[2] = z;
    }
    if (!(second_flags & 8)) {
        state = iBonesModGetSkeletonState((second_flags >> 5) & 1, (second_flags >> 6) & 1, second_flags >> 7,
                                          flags.limbs_forward, flags.movement_two, flags.arms_max);
        {
            /* As in iDrawSniperCursor, the empty HI constraint selects the
             * upper word of each signed C product. The reciprocal, shift
             * and sign correction implement division by 360. */
            long long product, twist_product;
            int32_t upper, twist_upper;
            register int32_t high __asm__("$8");
            register int32_t twist_high __asm__("$5");
            register int32_t reciprocal __asm__("$5") = (int32_t)0xb60b0000u;
            register int32_t(*amounts)[7] __asm__("$4");
            register int32_t scaled __asm__("$3");
            register int32_t twist __asm__("$4");
            register uint32_t offset __asm__("$2");
            register int32_t *row __asm__("$3");
            register int32_t q __asm__("$2");
            register int32_t moving __asm__("$2");
            register int32_t tq __asm__("$3");
            KEEP(reciprocal);
            amounts = mBonesModLegRotateAmount;
            KEEP(amounts);
            {
                register uint32_t row_bytes __asm__("$3") = type * sizeof(*amounts);
                KEEP(row_bytes);
                row = (int32_t *)(row_bytes + (uintptr_t)amounts);
                KEEP(row);
            }
            offset = state * 4;
            KEEP(offset);
            offset += (uintptr_t)row;
            KEEP(offset);
            scaled = *(int32_t *)(uintptr_t)offset;
            reciprocal |= 0x60b7;
            scaled = (uint32_t)scaled << 12;
            product = (long long)scaled * reciprocal;
            offset = type << 2;
            KEEP(offset);
            twist = *(int32_t *)((uint8_t *)mBonesModLegTwistAmount + offset);
            __asm__("" : "=h"(upper) : "x"(product), "r"(twist));
            high = upper;
            KEEP(high);
            twist = (uint32_t)twist << 12;
            twist_product = (long long)twist * reciprocal;
            q = (high + scaled) >> 8;
            KEEP(q);
            right = q - (scaled >> 31);
            KEEP(right);
            moving = ((uint8_t *)&flags)[2];
            left = right;
            moving &= 32;
            KEEP(moving);
            __asm__("" : "=h"(twist_upper) : "x"(twist_product), "r"(moving));
            twist_high = twist_upper;
            KEEP(twist_high);
            tq = (twist_high + twist) >> 8;
            KEEP(tq);
            tilt = tq - (twist >> 31);
            if (!moving) {
                right += 11650;
                left -= 23300;
            }
        }
        {
            register uint8_t *arg0 __asm__("$4") = skeleton;
            register int32_t arg1 __asm__("$5") = 1;
            register int32_t *arg2 __asm__("$6") = axis_arg;
            register int32_t arg3 __asm__("$7") = tilt;
            __asm__(""
                    : "=r"(arg0), "=r"(arg1), "=r"(arg2), "=r"(arg3)
                    : "0"(arg0), "1"(arg1), "2"(arg2), "3"(arg3));
            flags_arg = &flags;
            __asm__("" : "=r"(flags_arg) : "0"(flags_arg), "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3));
            iBonesModRotateLeg(arg0, arg1, arg2, arg3, left, tilt, right, (const uint8_t *)flags_arg);
        }
        iBonesModRotateLeg(skeleton, 0, axis_arg, tilt, left, tilt, right, (const uint8_t *)flags_arg);
    }
    if (!flags.rotate_arms || flags.no_arms)
        return;
    if ((SfAddress)actor == gPlayerInfoFar[0] || (SfAddress)actor == gPlayer2InfoFar[0])
        index = *(uint32_t *)(*(uint8_t **)(actor + 32) + 0xE4);
    else
        index = *(uint16_t *)(gameObjectsInfoAbs[0] + *(int16_t *)(actor + 2) * 76 + 36) & 63;
    if (((bonesWeaponTable[index][0] >> 27) & 7) == 2)
        return;
    if (!flags.left_override && !flags.right_override && !flags.forward_override)
        return;
    if (flags.forward_override)
        goto forward_arm;
    if (flags.arms_max) {
        right = 0x88888;
        goto rotate_arms;
    }
    if (flags.left_override) {
        long long product;
        int32_t upper;
        register int32_t high __asm__("$9");
        register int32_t reciprocal __asm__("$3") = (int32_t)0xb60b0000u;
        register uint32_t off __asm__("$2");
        register int32_t swing __asm__("$2");
        register int32_t q __asm__("$3");
        KEEP(reciprocal);
        off = type * 2;
        KEEP(off);
        swing = *(int16_t *)((uint8_t *)mBonesModArmRotateAmount + off);
        reciprocal |= 0x60b7;
        swing = (uint32_t)swing << 12;
        product = (long long)swing * reciprocal;
        __asm__("" : "=h"(upper) : "x"(product));
        high = upper;
        KEEP(high);
        q = (high + swing) >> 8;
        KEEP(q);
        right = q - (swing >> 31);
        goto rotate_arms;
    }
    right = 0x44444;
    goto rotate_arms;
forward_arm:
    right = 0x88888;
rotate_arms: {
    register uint8_t *arg0 __asm__("$4") = skeleton;
    register int32_t arg1 __asm__("$5") = 1;
    register int32_t *arg2 __asm__("$6") = axis;
    register int32_t arg3 __asm__("$7") = right;
    __asm__("" : "=r"(arg0), "=r"(arg1), "=r"(arg2), "=r"(arg3) : "0"(arg0), "1"(arg1), "2"(arg2), "3"(arg3));
    flags_arg = &flags;
    __asm__("" : "=r"(flags_arg) : "0"(flags_arg), "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3));
    iBonesModRotateArm(arg0, arg1, arg2, arg3, right, (const uint8_t *)flags_arg);
}
    iBonesModRotateArm(skeleton, 0, axis, right, right, (const uint8_t *)flags_arg);
#undef BIT_SET
#undef MOVEMENT
#undef KEEP
}

