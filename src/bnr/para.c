/* SF3 unit: obj_para_dispatch | SF3ObjParaDispatch */
/* Adapted from the MIT SF2 OBJ_PARA_0000 in bnr_obj_para.c.
 * This routine dispatches parachute messages and forwards the actor-specific kind to its own handler. */
#include "sf3/recovered.h"
#include "sf3/scratchpad.h"

void SF3ObjParaDispatch(uint8_t *msg)
{
    extern uint8_t gCameraArray[];
    extern void EGSDisplayAddAnim(uint8_t *list, int32_t id);
    extern void EGSDisplayDeleteAnim(uint8_t *list, int32_t id);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void LevelCreateGOBJ(int32_t id, int32_t value);
    extern void SF3ObjParaResetMotion(uint8_t *gobj);
    extern void SF3ObjParaResetDetail(uint8_t *gobj);
    extern void SF3ObjParaAdvanceOpening(uint8_t *gobj);
    extern void SF3ObjParaUpdate(uint8_t *gobj);
    extern void SF3ObjParaHandleActorMessage(uint8_t *msg);
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[value];
    int32_t type;
    uint8_t *q;

    if (gameObjectsInfo[value * 76 + 0x2A] != 0x6C) {
        type = *(uint16_t *)msg;
        if (type == 9) {
            SF_SCRATCHPAD_CALL1(SF3ObjParaUpdate, gobj);
            SysPostMessage(9, 4, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), 0, 0, 0, 0);
        } else if (type == 0xF) {
            SF3ObjParaAdvanceOpening(gobj);
        } else if (type == 5) {
            gobj[0x27] = (gobj[0x27] | 1) & ~2;
            EGSDisplayAddAnim(gCameraArray, *(int32_t *)(gobj + 8));
            SF3ObjParaResetDetail(gobj);
        } else if (type == 4) {
            gobj[0x27] = (gobj[0x27] | 2) & ~1;
            EGSDisplayDeleteAnim(gCameraArray, *(int32_t *)(gobj + 8));
        } else if (type == 0x10) {
            q = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x188);
            if (q)
                CASRequestAction(*(int16_t *)(q + 2), 0x73);
        } else if (type == 2) {
            gobj[0x26] = 0;
            LevelCreateGOBJ(*(int16_t *)(gobj + 2), 0);
            gobj[0x25] = 0xFF;
            gobj[0x27] |= 2;
            SF3ObjParaResetMotion(gobj);
        }
    } else {
        SF3ObjParaHandleActorMessage(msg);
    }
}

/* SF3 unit: obj_para_clear | SF3ObjParaClearMainWords */
#include <stdint.h>

extern uint32_t sf3ObjParaMainWord801223CC;
extern uint32_t sf3ObjParaMainWord80122394;

void SF3ObjParaClearMainWords(void)
{
    sf3ObjParaMainWord801223CC = 0;
    sf3ObjParaMainWord80122394 = 0;
}

/* SF3 unit: obj_para_reset_motion | SF3ObjParaResetMotion */
#include <stdint.h>

typedef struct {
    uint8_t reserved[16];
    uint32_t flags;
} ParaModel;

typedef struct {
    uint8_t reserved;
    uint8_t controls;
    int16_t id;
    uint32_t flags;
    ParaModel *model;
    uint8_t *motion;
} ParaObject;

extern void SF3ObjParaUpdateMode(uint8_t *, uint32_t);
extern int MovementGobjInit(uint8_t *, void *, void *, void *, uint8_t);
extern int32_t PhysicsGobjBasicInit(ParaObject *, uint32_t, uint32_t);
extern uint32_t EGSListAdd(uint32_t *, uint32_t);
extern uint32_t gCounterCallbackList;

void SF3ObjParaResetMotion(ParaObject *object)
{
    ParaObject *para = object;
    uint32_t flags;

    para->controls &= 0x7F;
    SF3ObjParaUpdateMode((uint8_t *)object, 0);
    flags = para->model->flags;
    para->motion = 0;
    para->flags = flags;
    MovementGobjInit((uint8_t *)para, 0, 0, 0, 0);
    PhysicsGobjBasicInit(para, 4096, 1);
    para->motion[0x102] = 0;
    EGSListAdd(&gCounterCallbackList, (uint32_t)(uintptr_t)para);
}

/* SF3 unit: obj_para_reset_detail | SF3ObjParaResetDetail */
#include <stdint.h>

typedef struct {
    uint8_t reserved[16];
    uint32_t flags;
} ParaModel;

typedef struct {
    uint32_t reserved;
    uint32_t flags;
    ParaModel *model;
} ParaObject;

extern void EGSAnimHideDetailDef(char *);
extern void SF3ObjParaUpdateMode(uint8_t *, uint32_t);

void SF3ObjParaResetDetail(ParaObject *object)
{
    ParaObject *para = object;
    ParaModel *model;
    uint32_t flags;

    model = para->model;
    flags = para->flags;
    model->flags = flags;
    EGSAnimHideDetailDef((char *)((volatile ParaObject *)para)->model);
    SF3ObjParaUpdateMode((uint8_t *)para, 0);
}

/* SF3 unit: obj_para_update_mode | SF3ObjParaUpdateMode */
#include <stdint.h>

extern uint32_t sf3ObjParaModeTable[];

void SF3ObjParaUpdateMode(uint8_t *object, uint32_t mode)
{
    uint32_t bits = mode & 0x7f;
    uint32_t high = object[1] & 0x80;
    object[1] = high | bits;
    object[0] = sf3ObjParaModeTable[mode];
}

/* SF3 unit: obj_para_advance_opening | SF3ObjParaAdvanceOpening */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_para.c
 * (OBJ_PARA_02D4), blob 83c877847c7e8606a870a9e3abe33cc0234c1ddd.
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

void SF3ObjParaAdvanceOpening(uint8_t *chute)
{
    extern int32_t sf3ObjParaMainWord8012243C;
    extern uint8_t *gameObjectsModelInfo;
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    extern void SF3ObjParaUpdateMode(uint8_t *chute, int32_t state);
    extern void SF3ObjParaStop(uint8_t *chute);
    int32_t stage;
    uint8_t *plane;
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + sf3ObjParaMainWord8012243C * 76) * 20 + 4) != 0) {
        if (chute[0] == 0) {
            stage = (chute[1] & 0x7F) + 1;
            plane = (uint8_t *)(uintptr_t)gGobjArray[sf3ObjParaMainWord8012243C];
            SF3ObjParaUpdateMode(chute, stage);
            if (stage == 1) {
                *(int32_t *)(*(uint8_t **)(chute + 8) + 0x10) = *(int32_t *)(*(uint8_t **)(plane + 8) + 0x10);
            } else if (stage == 2) {
                *(int32_t *)(*(uint8_t **)(chute + 8) + 0x10) = *(int32_t *)(*(uint8_t **)(plane + 8) + 0x10);
                if ((*(uint8_t **)(chute + 8))[0xA] & 8)
                    EGSAnimShowDetailDef(*(uint8_t **)(chute + 8));
            }
            if (stage < 3)
                SysPostMessage(15, 4, *(int16_t *)(chute + 2), *(int16_t *)(chute + 2), 0, 0, 0, 0);
            else
                SF3ObjParaStop(chute);
        } else {
            chute[0]--;
            SysPostMessage(15, 4, *(int16_t *)(chute + 2), *(int16_t *)(chute + 2), 0, 0, 0, 0);
        }
    } else {
        SF3ObjParaStop(chute);
    }
}

/* SF3 unit: obj_para_update | SF3ObjParaUpdate */
/* Adapted from the MIT SF2 OBJ_PARA_0450 in bnr_obj_para.c.
 * This routine advances the chute, applies drift when empty and activates physics for a player rider. */
#include "sf3/recovered.h"

void SF3ObjParaUpdate(uint8_t *chute)
{
    extern const SfOffset4 paraDrift;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void MovementAddGobj(uint8_t *gobj);
    extern uint8_t SF3ObjParaCheckVisibility(uint8_t *rider);
    extern void SF3ObjParaUpdatePhysics(uint8_t *chute, uint8_t *rider);
    int32_t flags;
    uint8_t *rider;
    SfOffset4 drift;
    flags = chute[1];
    rider = *(uint8_t **)(*(uint8_t **)(chute + 0xC) + 0x188);
    if (flags & 0x80) {
        if (SF3ObjParaCheckVisibility(rider))
            CASRequestAction(*(int16_t *)(rider + 2), 0x73);
        if (rider == 0) {
            drift = paraDrift;
            *(int32_t *)(*(uint8_t **)(chute + 0xC) + 0x70) += drift.word[0];
            *(int32_t *)(*(uint8_t **)(chute + 0xC) + 0x74) += drift.word[1];
            *(int32_t *)(*(uint8_t **)(chute + 0xC) + 0x78) += drift.word[2];
        }
        SF3ObjParaUpdatePhysics(chute, rider);
    } else if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(chute + 2) * 76 + 0x4A) == 0
               && rider != 0 && (rider == gPlayerInfo || rider == sf_gPlayer2Info)) {
        chute[1] = flags | 0x80;
        MovementAddGobj(chute);
    }
}

/* SF3 unit: obj_para_check_visibility | SF3ObjParaCheckVisibility */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_para_visibility.c
 * (OBJ_PARA_05B8), blob 9e68e04d8fc9f99abc6af9c9e646ab557ffdf349.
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

int32_t SF3ObjParaCheckVisibility(uint8_t *actor)
{
    struct Scratch {
        SfMatrixView32 inverse;
        volatile int32_t facing[3];
        uint32_t unused3c;
        volatile int32_t rotated[3];
        uint32_t unused4c;
        volatile int32_t distance;
        uint32_t unused54;
        uint16_t vertex[4];
        uint32_t gteScratch[4];
    } scratch;
    extern uint8_t *ParaPrimaryActor;
    extern uint8_t *ParaSecondActor;
    extern void SetRotMatrix(SfMatrixView32 *);
    extern void SetTransMatrix(SfMatrixView32 *);
    extern void RotTrans(uint16_t *, volatile int32_t *, uint32_t *);
    extern void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8_t);
    extern void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);
    register uint8_t *subject __asm__("$17") = actor;
    register int32_t result __asm__("$22") = 0;
    uint8_t *animation;
    uint8_t *physics;
    register uint8_t *face __asm__("$18");
    register const volatile SfMatrixView32 *transform __asm__("$3");
    register SfMatrixView32 *copy __asm__("$16");

    __asm__ ("" : "=r"(subject), "=r"(result) : "0"(subject), "1"(result));
    if (subject == 0)
        return result;
    if (subject != ParaPrimaryActor && subject != ParaSecondActor)
        return result;
    physics = *(uint8_t **)(subject + 0xc);
    if (*(int16_t *)(physics + 0x106) >= *(int16_t *)(physics + 0x10a) - 0xc0)
        goto visible;
    if ((*(uint32_t *)(physics + 0x154) & 0x00100000) == 0)
        goto inspect;
visible:
    result = 1;
    goto done;
inspect:
    copy = &scratch.inverse;
    __asm__ ("" : "=r"(copy) : "0"(copy));
    animation = *(uint8_t **)(subject + 8);
    transform = *(SfMatrixView32 **)(animation + 0xc);
    __asm__ ("" : "=r"(transform) : "0"(transform));
#define COPY_TRANSFORM(type, index, sign) do { \
    register type value __asm__("$2") = ((const volatile type *)transform)[index]; \
    __asm__ ("" : "=r"(value) : "0"(value)); \
    ((volatile type *)&scratch.inverse)[index] = sign value; \
    __asm__ ("" ::: "memory"); \
} while (0)
    COPY_TRANSFORM(uint16_t, 0, +);
    COPY_TRANSFORM(uint16_t, 1, -);
    COPY_TRANSFORM(uint16_t, 2, +);
    COPY_TRANSFORM(uint16_t, 3, -);
    COPY_TRANSFORM(uint16_t, 4, +);
    COPY_TRANSFORM(uint16_t, 5, -);
    COPY_TRANSFORM(uint16_t, 6, +);
    COPY_TRANSFORM(uint16_t, 7, -);
    COPY_TRANSFORM(uint16_t, 8, +);
    COPY_TRANSFORM(uint32_t, 5, +);
    {
        register uint32_t value __asm__("$2") = ((const volatile uint32_t *)transform)[6];
        register SfMatrixView32 *input __asm__("$4") = copy;
        __asm__ ("" : "=r"(value), "=r"(input) : "0"(value), "1"(input));
        value = -value;
        __asm__ ("" : "=r"(value) : "0"(value));
        ((volatile uint32_t *)&scratch.inverse)[6] = value;
        value = ((const volatile uint32_t *)transform)[7];
        ((uint32_t *)&scratch.inverse)[7] = value;
        EGSMath_MatrixInvert(input, copy);
    }
#undef COPY_TRANSFORM
    SetRotMatrix(copy);
    SetTransMatrix(copy);

    scratch.facing[0] = (int16_t)scratch.inverse.rotation[2];
    scratch.facing[1] = (int16_t)scratch.inverse.rotation[5];
    ((int32_t *)scratch.facing)[2] = (int16_t)scratch.inverse.rotation[8];
    FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
    animation = *(uint8_t **)(subject + 8);
    face = *(uint8_t **)(animation + 0x28);
    if (face == 0)
        goto revert;
    do {
        register int32_t front __asm__("$5");
        register int32_t up __asm__("$4");
        register int32_t normal __asm__("$3");
        register int32_t facing __asm__("$2");
        register int32_t depth __asm__("$3");
        register int32_t dot __asm__("$2");
        register int32_t left __asm__("$20") = 0;
        register int32_t right __asm__("$19") = 0;
        register int32_t count __asm__("$21");
        register const uint16_t **vertices __asm__("$16");
        register const uint16_t **first __asm__("$3");
        register int32_t i __asm__("$17");
        normal = *(int16_t *)(face + 0x14);
        facing = scratch.facing[0];
        __asm__ ("" : "=r"(normal), "=r"(facing) : "0"(normal), "1"(facing));
        front = normal * facing;
        normal = *(int16_t *)(face + 0x16);
        __asm__ ("" : "=r"(normal), "=r"(front) : "0"(normal), "1"(front) : "memory");
        facing = scratch.facing[1];
        __asm__ ("" : "=r"(facing) : "0"(facing));
        up = normal * facing;
        normal = *(int16_t *)(face + 0x18);
        __asm__ ("" : "=r"(normal), "=r"(up) : "0"(normal), "1"(up) : "memory");
        facing = scratch.facing[2];
        __asm__ ("" : "=r"(facing) : "0"(facing));
        depth = normal * facing;
        __asm__ ("" : "=r"(left), "=r"(right), "=r"(depth)
                    : "0"(left), "1"(right), "2"(depth));
        dot = front + up + depth;
        scratch.distance = dot;
        count = *(int32_t *)(face + 0x1c);
        __asm__ ("" : "=r"(count) : "0"(count));
        first = (const uint16_t **)(face + 0x20);
        if (dot < 0) {
            dot += 0xfff;
            __asm__ ("" : "=r"(dot) : "0"(dot));
        }
        dot >>= 12;
        *(int32_t *)&scratch.distance = dot;
        if (dot < 0) {
            i = 0;
            if (count <= 0)
                goto next_face;
            __asm__ ("" : "=r"(first) : "0"(first));
            vertices = first;
            do {
                int32_t x;
                scratch.vertex[0] = (*vertices)[0];
                scratch.vertex[1] = (*vertices)[1];
                scratch.vertex[2] = (*vertices)[2];
                RotTrans(scratch.vertex, scratch.rotated, scratch.gteScratch);
                if (scratch.rotated[1] > 0 && scratch.rotated[2] > 0) {
                    x = scratch.rotated[0];
                    if (x <= 64)
                        left = 1;
                    if (x >= -64)
                        right = 1;
                    if ((uint8_t)left != 0 && (uint8_t)right != 0) {
                        result = 1;
                        break;
                    }
                }
                ++vertices;
            } while (++i < count);
        }
next_face:
        __asm__ ("" : : "m"(*(int32_t *)&scratch.distance));
        face = *(uint8_t **)(face + 4);
    } while (face != 0 && (uint8_t)result == 0);
revert:
    FriendlyRevertPlayerAndCameraFaceListsAfterUse();
done:
    return result;
}

/* SF3 unit: obj_para_update_physics | SF3ObjParaUpdatePhysics */
#include "sf3/recovered.h"
extern int32_t ratan2(int32_t, int32_t);
extern int32_t SquareRoot12(int32_t);
extern void *memset(void *, int32_t, uint32_t);
extern int32_t abs(int32_t);

#ifdef SF_PS1_MATCHING
#define PARA_REGISTER(name) __asm__(name)
#define KEEP_PARA_VALUE(value) __asm__("" : "=r"(value) : "0"(value))
#else
#define PARA_REGISTER(name)
#define KEEP_PARA_VALUE(value) ((void)(value))
#endif

static inline void iCollisionSwap(void *first, void *second, uint32_t size)
{
    uint8_t *a = first;
    uint8_t *b = second;
    uint32_t align = (uintptr_t)a | (uintptr_t)b | size;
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

/* OBJ_PARA +0x08C0. Adapted from the MIT SF2 parachute physics at 513b3d42.
 * The update at +0x0450 calls this routine to accumulate the linear and
 * angular motion of the chute. The module retains the last steering input
 * so crossing from one hard turn to the other resets the rider action. */
void SF3ObjParaUpdatePhysics(uint8_t *chute, uint8_t *rider)
{
    typedef struct { int32_t x, y, z, pad; } V;
    typedef struct { int16_t m[9], pad; int32_t t[3]; } M;
    typedef struct { int16_t x, y, z, pad; } S;
    typedef struct { int32_t a, x, y, z; } Q;
    struct {
        V input, right, up, forward, velocity, force, angle, spin, correction;
        union { M basis; struct { V scaled, desired; } vectors; } motion;
        int32_t speed, factor, lengths[3], pad;
        V actualUp, targetUp, axis;
        M orientation;
        V rotation, yaw, turn, flat;
        int32_t requested, current;
        union { M matrix; struct { Q rotation, axis; } pair; V torque; int32_t cosine; } u;
        union { V normal; struct { S angle, temp; } angles; } v;
        int32_t dot;
    } w;
    extern const V paraZero, paraUp;
    extern int32_t previousSteering;
    extern void SF3ObjParaCheckAnchorProximity(uint8_t *, uint8_t *, int32_t *);
    extern void EGSMathFIX_VectorScaleToLength(V *, int32_t, V *);
    extern void EGSMathFIX_VectorClipToLength(V *, int32_t, V *);
    extern void CASRequestAction(int32_t, int32_t);
    extern void EGSQuatFromAngleAxis(Q *, Q *);
    extern void EGSQuatToMatrixRot(Q *, M *);
    extern void EGSGeometry_VectorRotateYXZ(V *, V *, V *);
    extern void OuterProduct12(V *, V *, V *);
    extern void RotMatrixYXZ(S *, M *);
    uint8_t guided = 0;
    M *frame;

#define DESIRED w.motion.vectors.desired
#define SCALED w.motion.vectors.scaled
#define PHYS (*(uint8_t **)(chute + 12))
#define VEC(offset) (*(V *)(PHYS + (offset)))
#define FRAME (*(M **)(*(uint8_t **)(chute + 8) + 12))
#define CONTROL (*(uint8_t **)(*(uint8_t **)(rider + 32) + 244))
#define READ_MATRIX(dst, src) { \
    (dst).m[0] = (src)->m[0]; (dst).m[1] = -(src)->m[1]; (dst).m[2] = (src)->m[2]; \
    (dst).m[3] = -(src)->m[3]; (dst).m[4] = (src)->m[4]; (dst).m[5] = -(src)->m[5]; \
    (dst).m[6] = (src)->m[6]; (dst).m[7] = -(src)->m[7]; (dst).m[8] = (src)->m[8]; \
}
#define COLUMN(dst, src, n) { \
    (dst).x = (src).m[n]; (dst).y = (src).m[(n) + 3]; (dst).z = (src).m[(n) + 6]; \
}
#define DOT(a, b) (EGSMathFIXMul((a).x, (b).x) + EGSMathFIXMul((a).y, (b).y) + EGSMathFIXMul((a).z, (b).z))
#define SUM(d, a, b) { (d).x = (a).x + (b).x; (d).y = (a).y + (b).y; (d).z = (a).z + (b).z; }
#define SCALE(d, a, f) { \
    (d).x = EGSMathFIXMul((a).x, (f)); \
    (d).y = EGSMathFIXMul((a).y, (f)); \
    (d).z = EGSMathFIXMul((a).z, (f)); \
}
#define ACCEL(a) { SCALE(SCALED, a, w.factor); SUM(w.force, w.force, SCALED); }
#define NORMALIZE(a) GTEMath_VectorNormal((uint32_t *)&(a), (uint32_t *)&(a))
#define WRAP(n) { w.angle.n = (VEC(192).n + SCALED.n) & 4095; if (w.angle.n > 2048) w.angle.n -= 4096; }
/* The retail clamp writes back even for in-range values. */
#define CLAMP(a, b, r) { \
    register int high PARA_REGISTER(r) = (b); \
    if ((a) > high) (a) = high; \
    else if ((a) < -(b)) (a) = -(b); \
    else (a) = (a); \
}

    if (rider) guided = rider[38] == 2;
    w.input = paraZero;
    w.force = paraZero;
    if (guided) SF3ObjParaCheckAnchorProximity(rider, chute, &w.input.x);

    /* Extract the three axes before reusing the matrix space for vectors. */
    {
        M *first = FRAME;
        READ_MATRIX(w.motion.basis, first);
        COLUMN(w.right, w.motion.basis, 0);
        COLUMN(w.up, w.motion.basis, 1);
        COLUMN(w.forward, w.motion.basis, 2);
    }
    SUM(w.velocity, VEC(96), VEC(112));
    {
        int speed = DOT(w.velocity, w.forward);
        int temp = VEC(208).x;
        w.speed = speed;
        SCALED.x = temp / 4096;
    }
    SCALED.y = VEC(208).y / 4096;
    SCALED.z = VEC(208).z / 4096;
    WRAP(x);
    WRAP(y);
    WRAP(z);
    SUM(w.spin, VEC(224), VEC(240));

    if (rider) {
        /* Resolve drag along each axis and lift along the local up vector. */
        w.factor = DOT(w.velocity, w.right);
        w.factor = -w.factor/16;
        ACCEL(w.right);
        w.factor = DOT(w.velocity, w.up);
        w.factor = -w.factor * 3 / 16;
        ACCEL(w.up);
        w.factor = -w.speed/512;
        ACCEL(w.forward);
        w.factor = abs(w.speed)/32;
        ACCEL(w.up);
        if (guided) {
            DESIRED.x = w.input.x * 131;
            DESIRED.y = w.input.y * 131;
            DESIRED.z = w.input.z * 131;
            w.lengths[0] = abs(DESIRED.x);
            w.lengths[1] = abs(DESIRED.y);
            w.lengths[2] = abs(DESIRED.z);
            if (w.lengths[0] < w.lengths[1]) iCollisionSwap(&w.lengths[0], &w.lengths[1], 4);
            if (w.lengths[0] < w.lengths[2]) iCollisionSwap(&w.lengths[0], &w.lengths[2], 4);
            if (w.lengths[0] + ((w.lengths[1] + w.lengths[2]) >> 2) < 131072)
                EGSMathFIX_VectorScaleToLength(&w.input, 131072, &DESIRED);
            w.correction.x = DESIRED.x - w.velocity.x;
            w.correction.y = DESIRED.y - w.velocity.y;
            w.correction.z = DESIRED.z - w.velocity.z;
            EGSMathFIX_VectorClipToLength(&w.correction, 0x4cc0, &w.correction);
            SUM(w.force, w.force, w.correction);
        }
    } else {
        SCALE(w.force, w.velocity, -512);
    }
    SUM(VEC(112), VEC(112), w.force);

    /* Turn the chute toward the rider input or the guidance vector. */
    if (rider) {
        frame = FRAME;
        w.targetUp = paraUp;
        w.yaw = paraZero;
        if (guided) {
            w.turn = paraZero;
            w.flat = w.forward;
            if (w.flat.y) {
                w.flat.y = 0;
                NORMALIZE(w.flat);
            }
            w.requested = DOT(w.input, w.flat);
            w.current = DOT(w.velocity, w.flat);
            EGSFrameTransformVector((uint32_t *)&w.input, 0, (SfFrame *)frame, (uint32_t *)&DESIRED);
            {
                int r = ratan2(DESIRED.x, DESIRED.z);
                KEEP_PARA_VALUE(r);
                w.turn.y = r;
            }
            CLAMP(w.turn.y, 1024, "$4");
            memset(&w.v.angles.temp, 0, 8);
            w.v.angles.temp.x = w.turn.x;
            w.v.angles.temp.y = w.turn.y;
            w.v.angles.temp.z = w.turn.z;
            w.v.angles.angle = w.v.angles.temp;
            RotMatrixYXZ(&w.v.angles.angle, &w.u.matrix);
            COLUMN(DESIRED, w.u.matrix, 2);
            if (w.current * 10 > w.requested * 4096 || w.input.y > -704) {
                DESIRED.z = -4096;
                NORMALIZE(DESIRED);
            }
        } else DESIRED = **(V **)(CONTROL + 592);
        READ_MATRIX(w.u.matrix, frame);
        COLUMN(w.actualUp, w.u.matrix, 1);
        if (!guided) {
            if (w.speed < 0) DESIRED.z = 4096;
            else if (w.speed < 65536) {
                register int z PARA_REGISTER("$3") = DESIRED.z;
                int mask = z > guided;
                KEEP_PARA_VALUE(mask);
                DESIRED.z = z & -mask;
            }
        }
        if ((DESIRED.x > 1060 && previousSteering < -1060) || (DESIRED.x < -1060 && previousSteering > 1060))
            CASRequestAction(*(int16_t *)(rider + 2), 134);
        if (DESIRED.x > 1060) CASRequestAction(*(int16_t *)(rider + 2), 10);
        else if (DESIRED.x < -1060) CASRequestAction(*(int16_t *)(rider + 2), 9);
        else {
            CASRequestAction(*(int16_t *)(rider + 2), 134);
            CASRequestAction(*(int16_t *)(rider + 2), 6);
        }
        previousSteering = DESIRED.x;
        w.axis.x = DESIRED.z * 284;
        w.axis.y = 0;
        w.axis.z = -DESIRED.x * (DESIRED.x >= 0 ? 398 : 284);
        {
            register Q *rotation PARA_REGISTER("$17") = &w.u.pair.rotation;
            register Q *axis PARA_REGISTER("$16") = &w.u.pair.axis;
            axis->a = (int32_t)EGSMath_VectorGetModulusAndNormalize((SfOffset4 *)&w.axis, (uint32_t *)&w.v.normal) / 4096;
            axis->x = w.v.normal.x;
            axis->y = w.v.normal.y;
            axis->z = w.v.normal.z;
            EGSQuatFromAngleAxis(axis, rotation);
            EGSQuatToMatrixRot(rotation, &w.orientation);
            /* GCC 2.7 must recompute the stack address at the next call. */
#ifdef SF_PS1_MATCHING
            __asm__ volatile ("" : : : "$fp");
#endif
        }
        ApplyMatrixLV((uint8_t *)&w.orientation, (uint32_t *)&w.targetUp, (uint32_t *)&w.targetUp);
        w.rotation = VEC(128);
        w.yaw.y = w.rotation.y;
        EGSGeometry_VectorRotateYXZ(&w.targetUp, &w.yaw, &w.targetUp);
        {
            int d = DOT(w.actualUp, w.targetUp);
            KEEP_PARA_VALUE(d);
            w.dot = d;
        }
        w.u.cosine = w.dot;
        CLAMP(w.u.cosine, 4096, "$3");
        {
            int square = w.u.cosine * w.u.cosine / 4096;
            int clipped = 4096;
            int magnitude;
            if (square < 4096) clipped = square;
            magnitude = ratan2(SquareRoot12(4096 - clipped), w.u.cosine);
            OuterProduct12(&w.actualUp, &w.targetUp, &w.axis);
            NORMALIZE(w.axis);
            magnitude *= 102;
            SCALE(w.axis, w.axis, magnitude);
        }
        SUM(VEC(240), VEC(240), w.axis);
        w.u.torque = paraZero;
        w.u.torque.y = -w.rotation.z * 409;
        SUM(VEC(240), VEC(240), w.u.torque);
    }

    /* Apply angular damping even when the chute is empty. */
    w.rotation = VEC(160);
    SCALE(w.u.torque, w.rotation, -2048);
    SUM(VEC(240), VEC(240), w.u.torque);
    PHYS[257] = 7;

#undef DESIRED
#undef SCALED
#undef PHYS
#undef VEC
#undef FRAME
#undef CONTROL
#undef READ_MATRIX
#undef COLUMN
#undef DOT
#undef SUM
#undef SCALE
#undef ACCEL
#undef NORMALIZE
#undef WRAP
#undef CLAMP
}

/* SF3 unit: obj_para_check_anchor_proximity | SF3ObjParaCheckAnchorProximity */
#include "sf3/recovered.h"

void SF3ObjParaCheckAnchorProximity(uint8_t *gobj, uint8_t *o, int32_t *out)
{
    typedef struct { int32_t x, y, z, pad; } ParaVec;
    extern uint8_t SF3ObjParaCheckRouteCondition(uint8_t *o, int32_t a, int32_t b);
    extern uint8_t SF3ObjParaAdvanceRoute(uint8_t *o, int32_t a, int32_t b);
    extern void SF3ObjParaCopyLinkVector(uint8_t *o, ParaVec *v);
    extern int32_t SF3ObjParaGetLinkField124(uint8_t *o);
    extern uint8_t SF3ObjParaMeetsLinkThreshold(uint8_t *o);
    ParaVec c;
    ParaVec s;
    ParaVec e;
    uint8_t *q;

    s = **(ParaVec **)(o + 0xC);
    SF3ObjParaAdvanceRoute(o, 2, 5);
    SF3ObjParaCopyLinkVector(o, &c);
    c.y += 0x180;
    if (SF3ObjParaCheckRouteCondition(o, 2, 5) && SF3ObjParaMeetsLinkThreshold(o)
        && (uint32_t)(s.x - c.x + 0x70) < 0xE1
        && (uint32_t)(s.y - c.y + 0x70) < 0xE1
        && (uint32_t)(s.z - c.z + 0x70) < 0xE1) {
        SysPostMessage(0x18, 4, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), SF3ObjParaGetLinkField124(o), 0, 0, 0);
        SF3ObjParaCopyLinkVector(o, &e);
        q = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158);
        *(int32_t *)(q + 0x40) = (*(int32_t *)(q + 0x40) | 0x40) & ~0x80;
        *(ParaVec *)(q + 0x44) = e;
        *(ParaVec *)(q + 0x54) = e;
    }
    out[0] = c.x - s.x;
    out[1] = c.y - s.y;
    out[2] = c.z - s.z;
}

/* SF3 unit: obj_para_attach_actor | SF3ObjParaAttachActor */
#include "sf3/recovered.h"

void SF3ObjParaAttachActor(uint8_t *object, int32_t activate)
{
#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
#define OBJECT_RECORD(id) (gameObjectsInfo + (id) * 76)
#define MOVE(obj) (*(uint8_t **)((obj) + 12))
#define FRAME(obj) (*(SfFrame **)(*(uint8_t **)((obj) + 8) + 12))
    typedef struct ParaListNode {
        uint8_t *object;
        uint32_t previous;
        struct ParaListNode *next;
    } ParaListNode;
    typedef struct {
        int32_t x, y, z, pad;
    } ParaTransform;
    extern SfAddress D_8011F644, D_8011F67C;
    extern uint8_t *gPlayerInfo, *sf_gPlayer2Info;
    extern void MovementGobjTeleport(uint8_t *, int *);
    extern void movementExecuteResetFunction_ByRotation(void (*)(char *, void *), char *, int *, int *);
    extern void MovementGobjAttachToParent(uint8_t *, uint8_t *);
    extern void MovementAddGobj(uint8_t *);
    extern void EGSFrameUpdateHierarchy(SfFrame *);
    extern void JoystickCameraRequestCutToBehind(char *);
    extern void SF3ObjParaSetRouteVelocity(uint8_t *, int32_t, uint8_t);
    register uint8_t *actor __asm__("$19") = object;
    register int32_t enable __asm__("$20");
    register uint8_t *chute __asm__("$18");
    ParaTransform position, rotation;
    register ParaListNode *chosen __asm__("$5");
    register uint8_t *owner __asm__("$2");
    register ParaListNode *node __asm__("$4");

    __asm__ ("" : "=r"(actor) : "0"(actor));
    if (!MOVE(actor))
        return;
    enable = activate;
    __asm__ ("" : "=r"(enable) : "0"(enable));
    owner = 0;
    __asm__ ("" : "=r"(owner) : "0"(owner) : "memory");
    node = (ParaListNode *)(uintptr_t)D_8011F644;
    __asm__ ("" : "=r"(node) : "0"(node));
    chosen = 0;
    for (; node; node = node->next) {
        int32_t link;
        if (owner == actor)
            break;
        link = *(int32_t *)(OBJECT_RECORD(OBJECT_ID(node->object)) + 48);
        owner = link == -1 ? 0 : (uint8_t *)(uintptr_t)gGobjArray[link];
        if (owner == actor || (!owner && !chosen))
            chosen = node;
    }
    if (!chosen)
        return;

    chute = chosen->object;
    EGSListRemove(&D_8011F644, (SfListNode *)chosen);
    EGSListAdd(&D_8011F67C, (SfAddress)(uintptr_t)chute);

    if (*(int32_t *)(OBJECT_RECORD(OBJECT_ID(chute)) + 48) == -1) {
        register void (*teleport)(char *, void *) __asm__("$16") =
            (void (*)(char *, void *))MovementGobjTeleport;
        __asm__ ("" : "=r"(teleport) : "0"(teleport));
        movementExecuteResetFunction_ByRotation(teleport, (char *)actor, 0, 0);
        position.x = 0;
        position.y = 288;
        position.z = 0;
        EGSFrameTransformPoint((uint32_t *)&position, FRAME(actor), 0, (uint32_t *)&position);
        rotation = *(const ParaTransform *)(MOVE(actor) + 128);
        movementExecuteResetFunction_ByRotation(teleport, (char *)chute, &position.x, &rotation.x);
    } else {
        register void (*teleport)(char *, void *) __asm__("$17");
        movementExecuteResetFunction_ByRotation((void (*)(char *, void *))MovementGobjTeleport,
                                               (char *)chute, 0, 0);
        rotation = *(const ParaTransform *)(MOVE(chute) + 128);
        if (actor == gPlayerInfo || actor == sf_gPlayer2Info)
            rotation.x = 0;
        teleport = (void (*)(char *, void *))MovementGobjTeleport;
        __asm__ ("" : "=r"(teleport) : "0"(teleport));
        movementExecuteResetFunction_ByRotation(teleport, (char *)chute, 0, &rotation.x);
        position.x = 0;
        position.y = -288;
        position.z = 0;
        EGSFrameTransformPoint((uint32_t *)&position, FRAME(chute), 0, (uint32_t *)&position);
        movementExecuteResetFunction_ByRotation(teleport, (char *)actor, &position.x, &rotation.x);
        if (actor == gPlayerInfo || actor == sf_gPlayer2Info)
            JoystickCameraRequestCutToBehind((char *)actor);
    }

    MovementGobjAttachToParent(actor, chute);
    EGSFrameUpdateHierarchy(FRAME(chute));
    {
        register uint32_t flags __asm__("$2");
        register uint32_t mask __asm__("$3");
        register uint8_t *movement __asm__("$4") = MOVE(actor);
        __asm__ volatile ("" : "=r"(movement) : "0"(movement) : "memory");
        flags = *(volatile uint32_t *)(movement + 260);
        __asm__ volatile ("" : "=r"(flags) : "0"(flags) : "memory");
        mask = ~0x200u;
        __asm__ ("" : "=r"(mask) : "0"(mask), "r"(flags));
        flags &= mask;
        __asm__ ("" : "=r"(flags) : "0"(flags));
        *(uint32_t *)(movement + 260) = flags;
        __asm__ ("" : : : "memory");
    }
    {
        register uint32_t shouldActivate __asm__("$2") = (uint8_t)enable;
        __asm__ ("" : "=r"(shouldActivate) : "0"(shouldActivate) : "memory");
        if (shouldActivate) {
            chute[1] |= 0x80;
            MovementAddGobj(chute);
        } else {
            chute[1] &= ~0x80;
        }
    }
    {
        int32_t id = OBJECT_ID(chute);
        SysPostMessage(5, 4, id, id, 0, 0, 0, 0);
        id = OBJECT_ID(chute);
        SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
    }
    if (actor[38] == 2) {
        uint8_t *records = gameObjectsInfo;
        *(int32_t *)(records + OBJECT_ID(chute) * 76 + 44) =
            *(int32_t *)(records + OBJECT_ID(actor) * 76 + 44);
        *(int16_t *)(records + OBJECT_ID(chute) * 76 + 40) = 64;
        SF3ObjParaSetRouteVelocity(chute, 2, 0);
    }
#undef FRAME
#undef MOVE
#undef OBJECT_RECORD
#undef OBJECT_ID
}

/* SF3 unit: obj_para_stop | SF3ObjParaStop */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_para.c
 * (OBJ_PARA_1F8C), blob 83c877847c7e8606a870a9e3abe33cc0234c1ddd.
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

void SF3ObjParaStop(uint8_t *chute)
{
    extern SfAddress sf3ObjParaMainWord801223CC;
    extern void MovementRemoveGobj(uint8_t *gobj);
    SfAddress *list = &sf3ObjParaMainWord801223CC;
    SfListNode *node = (SfListNode *)(uintptr_t)EGSListFind(list, 0, (uint32_t)(uintptr_t)chute);
    if (node) {
        int32_t index;
        EGSListRemove(list, node);
        EGSListAdd(&gCounterCallbackList, (uint32_t)(uintptr_t)chute);
        MovementRemoveGobj(chute);
        chute[1] &= 0x7F;
        index = *(int16_t *)(chute + 2);
        SysPostMessage(4, 4, index, index, 0, 0, 0, 0);
    }
}

/* SF3 unit: obj_para_detach | SF3ObjParaDetach */
#include <stdint.h>

typedef struct ParaObject ParaObject;
typedef struct {
    uint8_t pad00[0x104];
    uint32_t flags;
    uint8_t pad108[0x7c];
    ParaObject *parent;
} ParaLink;

struct ParaObject {
    uint16_t flags;
    int16_t id;
    uint8_t pad04[8];
    ParaLink *link;
};

extern void SysPostMessage(uint32_t, uint32_t, uint32_t, uint32_t,
                           uint32_t, uint32_t, uint32_t, uint32_t);
extern void MovementGobjDetachFromParent(ParaObject *);
extern void CASRequestAction(int32_t, int32_t);
extern void SysPlaySong(int32_t, int32_t, ParaObject *, int32_t);

void SF3ObjParaDetach(ParaObject *object)
{
    ParaObject *parent;
#ifdef SF_PS1_MATCHING
    register int32_t stackAddress __asm__("$29");
    register ParaLink *link __asm__("$2") = object->link;
    __asm__("" : "=r"(link) : "0"(link));
#else
    ParaLink *link = object->link;
#endif
    parent = link->parent;
    if (parent) {
        int32_t id = parent->id;
        SysPostMessage(15, 4, id, id, 0, 0, 0, 0);
        MovementGobjDetachFromParent(object);
        object->link->flags |= 0x200;
        SysPostMessage(1, 2, 0xffff, 0xffff, 0x170000 | (uint16_t)object->id, 0, 0, 0);
        CASRequestAction(object->id, 134);
#ifdef SF_PS1_MATCHING
        /* The native sound call is skipped on the low-address scratch stack. */
        if (stackAddress < 0) {
            __asm__ volatile("" : : : "$4");
            SysPlaySong(0, 68, object, 0);
        }
#else
        SysPlaySong(0, 68, object, 0);
#endif
    }
}

/* SF3 unit: obj_para_transform | SF3ObjParaTransform */
#include <stdint.h>

/* The native BNR dispatcher supplies the module base in S7. */
register const uint8_t *module __asm__("$23");

#include "sf3/recovered.h"

typedef struct {
    uint32_t v[3];
} ParaVector3;

typedef struct {
    ParaVector3 xyz;
    uint32_t pad;
} ParaVector;

typedef struct {
    uint8_t pad00[12];
    SfFrame *frame;
} ParaModel;

typedef struct ParaLink ParaLink;
typedef struct {
    uint8_t pad00[8];
    ParaModel *model;
    ParaLink *link;
} ParaObject;

struct ParaLink {
    uint8_t pad00[0x60];
    ParaVector output;
    uint8_t pad70[0x114];
    ParaObject *attached;
};

void SF3ObjParaTransform(ParaObject *object)
{
    ParaObject *attached = object->link->attached;
    register const uint8_t *cursor __asm__("$5");
    ParaVector vector;
    __asm__ volatile("" : : "r"(attached) : "memory");
    cursor = module;
    __asm__("" : "=r"(cursor) : "0"(cursor));
    cursor += 0x2aa8;
    __asm__("" : "=r"(cursor) : "0"(cursor));
    vector.xyz.v[0] = ((const ParaVector *)cursor)->xyz.v[0];
    vector.xyz.v[1] = ((const ParaVector *)cursor)->xyz.v[1];
    vector.xyz.v[2] = ((const ParaVector *)cursor)->xyz.v[2];
    __asm__ volatile("" : : : "memory");
    vector.pad = ((const volatile ParaVector *)cursor)->pad;
    __asm__ volatile("" : : "m"(vector));
    if (attached) {
        register uint32_t *position __asm__("$4") = vector.xyz.v;
        __asm__("" : : "r"(position));
        vector.xyz.v[2] = 0x226c0;
        vector.xyz.v[1] = -4096;
        EGSFrameTransformVector(position, attached->model->frame, 0, position);
        attached->link->output = vector;
    }
}

/* SF3 unit: obj_para_handle_actor_message | SF3ObjParaHandleActorMessage */
/* Adapted from the MIT SF2 OBJ_PARA_21A0 in bnr_obj_para.c.
 * This routine handles parachute attachment, detachment and creation for object kind 108. */
#include "sf3/recovered.h"

void SF3ObjParaHandleActorMessage(uint8_t *msg)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t *gameObjectsModelInfo;
    extern int32_t sf3ObjParaMainWord8012243C;
    extern void SF3ObjParaClearMainWords(void);
    extern void SF3ObjParaAttachActor(uint8_t *g, int32_t f);
    extern void SF3ObjParaDetach(uint8_t *g);
    extern void SF3ObjParaTransform(uint8_t *g);
    extern void JoystickSetCamtrollerModeParachute(uint8_t *g, int32_t a, int32_t b);
    extern void iParachuteModifyPlayerCollisionRadius_Callback(uint8_t *actor);
    extern void LevelCreateGOBJ(int32_t id, int32_t a);
    int32_t type = *(uint16_t *)msg;
    uint8_t *g;
    if (type == 0x10) {
        g = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(msg + 4)];
        if (g == gPlayerInfo || g == sf_gPlayer2Info) {
            SF3ObjParaAttachActor(g, 0);
            JoystickSetCamtrollerModeParachute(g, 1, 0);
            EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)iParachuteModifyPlayerCollisionRadius_Callback, 1, (uint32_t)(uintptr_t)g);
        } else
            SF3ObjParaAttachActor(g, 1);
        SF3ObjParaTransform(g);
    } else if (type == 0x11) {
        g = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(msg + 4)];
        SF3ObjParaDetach(g);
        if (g == gPlayerInfo || g == sf_gPlayer2Info)
            JoystickSetCamtrollerModeParachute(g, 0, 0);
    } else if (type == 2) {
        int32_t id = *(int32_t *)(msg + 8);
        uint8_t *p = *(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + id * 76) * 20 + 4);
        sf3ObjParaMainWord8012243C = id;
        if (*p) {
            g = (uint8_t *)(uintptr_t)gGobjArray[id];
            g[0x26] = 0;
            LevelCreateGOBJ(*(int16_t *)(g + 2), 0);
            (*(uint8_t **)(g + 8))[8] |= 8;
            SF3ObjParaClearMainWords();
        }
    }
}

/* SF3 unit: obj_para_read_route | SF3ObjParaReadRoutePoint */
#include <stdint.h>

typedef struct {
    int16_t v[3];
    int16_t pad;
} ParaPoint8;

typedef struct {
    int16_t v[3];
    int16_t flags;
    int8_t next;
    uint8_t pad[3];
} ParaPoint12;

typedef struct {
    int32_t count;
    const ParaPoint8 *points;
} ParaPath8;

void SF3ObjParaReadRoutePoint(const void *path, int32_t mode, int32_t index, volatile int32_t *out)
{
    register const void *base __asm__("$4") = path;

    __asm__ ("" : "=r"(base) : "0"(base));
    switch (mode) {
    case 1: {
        const ParaPath8 *p = base;
        const ParaPoint8 * volatile const *points = &p->points;
        out[0] = (*points)[index].v[0];
        __asm__ volatile ("" : : : "memory");
        out[1] = (*points)[index].v[1];
        __asm__ volatile ("" : : : "memory");
        out[2] = (*points)[index].v[2];
        break;
    }
    case 2: {
        const ParaPoint12 *p = base;
        int32_t *output = (int32_t *)out;
        output[0] = p[index].v[0];
        __asm__ volatile ("" : : : "memory");
        output[1] = p[index].v[1];
        __asm__ volatile ("" : : : "memory");
        output[2] = p[index].v[2];
        break;
    }
    }
}

/* SF3 unit: obj_para_next_route | SF3ObjParaNextRoutePoint */
#include <stdint.h>

typedef struct {
    int32_t count;
} ParaPath8;

typedef struct {
    int16_t v[3];
    int16_t flags;
    int8_t next;
    uint8_t pad[3];
} ParaPoint12;

int32_t SF3ObjParaNextRoutePoint(const void *path, int32_t mode, int32_t index)
{
    switch (mode) {
    case 1:
        if (index != ((const ParaPath8 *)path)->count - 1)
            return index + 1;
        break;
    case 2:
        return ((const ParaPoint12 *)path)[index].next;
    }
    return -1;
}

/* SF3 unit: obj_para_route_condition | SF3ObjParaCheckRouteCondition */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_para.c
 * (OBJ_PARA_246C), blob 83c877847c7e8606a870a9e3abe33cc0234c1ddd.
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

uint8_t SF3ObjParaCheckRouteCondition(uint8_t *gobj, int32_t mode, int32_t value)
{
    extern void LevelGetPathInfo(int32_t id, int32_t *count, uint8_t **points);
    int32_t count;
    uint8_t *points;
    uint8_t *data;
    LevelGetPathInfo(*(int16_t *)(gobj + 2), &count, &points);
    data = *(uint8_t **)(gobj + 12);
    switch (mode) {
    case 1:
        return value == *(int32_t *)(data + 0x124);
    case 2:
        if (value == 0)
            return 0;
        return value == (*(uint16_t *)(points + *(int32_t *)(data + 0x124) * 12 + 6) & 0xF);
    }
    return 0;
}

/* SF3 unit: obj_para_set_route_velocity | SF3ObjParaSetRouteVelocity */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_para.c
 * (OBJ_PARA_2524), blob 83c877847c7e8606a870a9e3abe33cc0234c1ddd.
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

void SF3ObjParaSetRouteVelocity(uint8_t *gobj, int32_t mode, uint8_t updateVelocity)
{
    extern int32_t SF3ObjParaInitializeRoute(uint8_t *gobj, int32_t mode, uint8_t restart);
    extern uint8_t SF3ObjParaAdvanceRoute(uint8_t *gobj, int32_t mode, int32_t selector);
    extern void SF3ObjParaCopyLinkVector(uint8_t *gobj, SfOffset4 *out);
    SfOffset4 current, target, velocity;

    SF3ObjParaInitializeRoute(gobj, mode, 1);
    if (updateVelocity) {
        SF3ObjParaAdvanceRoute(gobj, mode, -(mode == 1));
        current = **(SfOffset4 **)(gobj + 12);
        SF3ObjParaCopyLinkVector(gobj, &target);
        velocity.word[0] = target.word[0] - current.word[0];
        velocity.word[1] = target.word[1] - current.word[1];
        velocity.word[2] = target.word[2] - current.word[2];
        GTEMath_VectorNormal(velocity.word, velocity.word);
        {
            int32_t x = EGSMathFIXMul(velocity.word[0],
                *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 40));
            register int32_t id __asm__("$5") = *(int16_t *)(gobj + 2);
            register int32_t y __asm__("$4") = velocity.word[1];
            int32_t factor;
            /* The retail schedule stores the scaled X in the second call's delay slot. */
            __asm__("" : "=r"(id), "=r"(y) : "0"(id), "1"(y));
            factor = *(int16_t *)(gameObjectsInfo + id * 76 + 40);
            velocity.word[0] = x;
            velocity.word[1] = EGSMathFIXMul(y, factor);
        }
        velocity.word[2] = EGSMathFIXMul(velocity.word[2],
            *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 40));
        *(SfOffset4 *)(*(uint8_t **)(gobj + 12) + 96) = velocity;
    }
}

/* SF3 unit: obj_para_initialize_route | SF3ObjParaInitializeRoute */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_para.c
 * (OBJ_PARA_26C0), blob 83c877847c7e8606a870a9e3abe33cc0234c1ddd.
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

int32_t SF3ObjParaInitializeRoute(uint8_t *gobj, int32_t mode, uint8_t restart)
{
    extern void LevelGetPathInfo(int32_t id, int32_t *count, uint8_t **points);
    extern int32_t EGSMath_VectorModulus(int32_t *vector, int32_t *length);
    extern int32_t SF3ObjParaNextRoutePoint(const void *path, int32_t mode, int32_t index);
    extern void SF3ObjParaReadRoutePoint(const void *path, int32_t mode, int32_t index, volatile int32_t *out);
    struct V4 { int32_t x, y, z, pad; };
    struct V4 from;
    struct V4 to;
    struct V4 delta;
    int32_t count;
    uint8_t *points;
    int32_t length;
    int32_t index;
    int32_t next;
    int32_t done;
    uint8_t *data;
    done = 0;
    LevelGetPathInfo(*(int16_t *)(gobj + 2), &count, &points);
    index = 0;
    data = *(uint8_t **)(gobj + 0xC);
    if (!restart)
        index = *(int32_t *)(data + 0x124);
    next = SF3ObjParaNextRoutePoint(points, mode, index);
    if (next < 0) {
        next = index;
        done = 1;
    }
    SF3ObjParaReadRoutePoint(points, mode, index, &from.x);
    SF3ObjParaReadRoutePoint(points, mode, next, &to.x);
    delta.x = to.x - from.x;
    delta.y = to.y - from.y;
    delta.z = to.z - from.z;
    EGSMath_VectorModulus(&delta.x, &length);
    *(int32_t *)(data + 0x124) = next;
    *(struct V4 *)(data + 0x130) = from;
    *(int32_t *)(data + 0x140) = length;
    *(struct V4 *)(data + 0x144) = delta;
    *(int32_t *)(data + 0x128) = 0;
    return done;
}

/* SF3 unit: obj_para_interpolate_route | SF3ObjParaInterpolateRoute */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_para.c
 * (OBJ_PARA_2810), blob 83c877847c7e8606a870a9e3abe33cc0234c1ddd.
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

void SF3ObjParaInterpolateRoute(uint8_t *gobj, int32_t arg)
{
    typedef struct { int32_t x, y, z, pad; } ParaVec;
    extern void LevelGetPathInfo(int16_t id, int32_t *first, int32_t *second);
    extern void SF3ObjParaReadRoutePoint(const void *path, int32_t mode, int32_t index, volatile int32_t *out);
    ParaVec d;
    ParaVec r;
    ParaVec v;
    ParaVec w;
    int32_t t[3];
    int32_t c;
    int32_t m;

    LevelGetPathInfo(*(int16_t *)(gobj + 2), &t[0], &t[1]);
    gobj = *(uint8_t **)(gobj + 0xC);
    c = *(int32_t *)(gobj + 0x124);
    m = *(int32_t *)(gobj + 0x140);
    v = *(ParaVec *)(gobj + 0x144);
    t[2] = EGSMathFIXDiv(m - *(int32_t *)(gobj + 0x128), m);
    w.x = EGSMathFIXMul(v.x, t[2]);
    w.y = EGSMathFIXMul(v.y, t[2]);
    w.z = EGSMathFIXMul(v.z, t[2]);
    SF3ObjParaReadRoutePoint((const void *)(uintptr_t)t[1], arg, c, &r.x);
    d.x = r.x - w.x;
    d.y = r.y - w.y;
    d.z = r.z - w.z;
    *(ParaVec *)(gobj + 0x130) = d;
}

/* SF3 unit: obj_para_advance_route | SF3ObjParaAdvanceRoute */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_para.c
 * (OBJ_PARA_292C), blob 83c877847c7e8606a870a9e3abe33cc0234c1ddd.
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

uint8_t SF3ObjParaAdvanceRoute(uint8_t *gobj, int32_t mode, int32_t selector)
{
    extern uint8_t SF3ObjParaCheckRouteCondition(uint8_t *gobj, int32_t mode, int32_t selector);
    extern int32_t SF3ObjParaInitializeRoute(uint8_t *gobj, int32_t mode, uint8_t restart);
    extern void SF3ObjParaInterpolateRoute(uint8_t *gobj, int32_t mode);
    uint8_t *data = *(uint8_t **)(gobj + 12);
    uint8_t result = 0;
    int32_t value;
    int32_t max;

    value = *(int32_t *)(data + 0x128);
    value += *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x28);
    max = *(int32_t *)(data + 0x140);
    if (value >= max)
        value = max;
    *(int32_t *)(data + 0x128) = value;
    if (value >= max && !SF3ObjParaCheckRouteCondition(gobj, mode, selector))
        result = SF3ObjParaInitializeRoute(gobj, mode, 0);
    else
        SF3ObjParaInterpolateRoute(gobj, mode);
    return result;
}

/* SF3 unit: obj_para_leaves | SF3ObjParaCopyLinkVector SF3ObjParaGetLinkField124 SF3ObjParaMeetsLinkThreshold */
#include <stdint.h>

typedef struct {
    uint32_t v[4];
} ParaVector;

typedef struct {
    uint8_t pad00[0x124];
    int32_t field124;
    int32_t current;
    uint8_t pad12c[4];
    ParaVector position;
    int32_t minimum;
} ParaLink;

typedef struct {
    uint8_t pad00[12];
    ParaLink *link;
} ParaObject;

void SF3ObjParaCopyLinkVector(ParaObject *object, ParaVector *out)
{
    *out = object->link->position;
}

int32_t SF3ObjParaGetLinkField124(ParaObject *object)
{
    return object->link->field124;
}

int32_t SF3ObjParaMeetsLinkThreshold(ParaObject *object)
{
    ParaLink *link = object->link;
    return link->current >= link->minimum;
}

