#include "sf3/recovered.h"

/* AnimateGobjElectrocute: SYPHON.MAP name by position (SF2 prototype 0x8009BE38, between iAnimateFrameRestoreLocalMatrix and iAnimateGobjSimple). For a human/NPC gobj whose animation flags request it: restores the local matrices of frames 14/6/12, updates the hierarchy, keeps Y-mirrored copies of frames 6 and 12, jitters every other frame rotation by a random -128..127 per axis (EGSFrameSetRotationParentYXZ), puts frames 6/12 back, updates the hierarchy again and saves the three local matrices. */

typedef struct SfLosMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfLosMatrix;
typedef struct SfAgeRot { int16_t x, y, z, pad; } SfAgeRot;
typedef struct SfAgeVec { int32_t x, y, z; } SfAgeVec;
typedef struct SfAgeAnim {
    uint8_t pad_00[8];
    uint8_t flags_08;
    uint8_t pad_09[3];
    void *hierarchy_0c;
    uint8_t **info_10;
    uint8_t pad_14[4];
    uint8_t **frames_18;
    uint8_t pad_1c[8];
    SfAgeRot *rot_24;
} SfAgeAnim;

/* mElectrocuteSavedNN / mElectrocuteCurrentNN: authored names (no SYPHON.MAP entry; file statics between inverseLosMatrix.309
 * and mAnimateAimListInfo) for the saved / current local matrices of frames 14, 6 and 12, used with
 * iAnimateFrameRestoreLocalMatrix / iAnimateFrameSaveOffLocalMatrix. */
extern SfLosMatrix mElectrocuteSaved14, mElectrocuteSaved6, mElectrocuteSaved12;
extern SfLosMatrix mElectrocuteCurrent14, mElectrocuteCurrent6, mElectrocuteCurrent12;
extern int32_t rand(void);
extern void EGSFrameUpdateHierarchy(void *hierarchy);
extern void EGSFrameSetMatrix(uint8_t *frame, int32_t mode, SfLosMatrix *matrix);
extern void EGSFrameSetRotationParentYXZ(uint8_t *frame, SfAgeVec *rot);
extern void iAnimateFrameRestoreLocalMatrix(uint8_t *frame, SfLosMatrix *saved, SfLosMatrix *current);

#define ANIM(g) (*(SfAgeAnim **)((g) + 8))

void AnimateGobjElectrocute(uint8_t *gobj)
{
    SfAgeVec v;
    int32_t r[3];
    SfLosMatrix m1;
    SfLosMatrix m2;
    int32_t i;

    if ((uint32_t)(gobj[38] - 1) >= 2)
        return;
    if (!(*(uint32_t *)(*(uint8_t **)((uint8_t *)ANIM(gobj) + 16) + 40) & 0x400000))
        return;
    if (*(int32_t *)(gobj + 12) == 0)
        return;
    if (ANIM(gobj)->flags_08 & 0x10)
        return;
    if (ANIM(gobj)->frames_18 == 0)
        return;
    i = 0;
    iAnimateFrameRestoreLocalMatrix(ANIM(gobj)->frames_18[14], &mElectrocuteSaved14, &mElectrocuteCurrent14);
    iAnimateFrameRestoreLocalMatrix(ANIM(gobj)->frames_18[6], &mElectrocuteSaved6, &mElectrocuteCurrent6);
    iAnimateFrameRestoreLocalMatrix(ANIM(gobj)->frames_18[12], &mElectrocuteSaved12, &mElectrocuteCurrent12);
    EGSFrameUpdateHierarchy(ANIM(gobj)->hierarchy_0c);
    {
        SfLosMatrix *s = (SfLosMatrix *)ANIM(gobj)->frames_18[6];
        m1.m[0][0] = s->m[0][0];
        m1.m[0][1] = -s->m[0][1];
        m1.m[0][2] = s->m[0][2];
        m1.m[1][0] = -s->m[1][0];
        m1.m[1][1] = s->m[1][1];
        m1.m[1][2] = -s->m[1][2];
        m1.m[2][0] = s->m[2][0];
        m1.m[2][1] = -s->m[2][1];
        m1.m[2][2] = s->m[2][2];
        m1.t[0] = s->t[0];
        m1.t[1] = -s->t[1];
        m1.t[2] = s->t[2];
    }
    {
        SfLosMatrix *s = (SfLosMatrix *)ANIM(gobj)->frames_18[12];
        m2.m[0][0] = s->m[0][0];
        m2.m[0][1] = -s->m[0][1];
        m2.m[0][2] = s->m[0][2];
        m2.m[1][0] = -s->m[1][0];
        m2.m[1][1] = s->m[1][1];
        m2.m[1][2] = -s->m[1][2];
        m2.m[2][0] = s->m[2][0];
        m2.m[2][1] = -s->m[2][1];
        m2.m[2][2] = s->m[2][2];
        m2.t[0] = s->t[0];
        m2.t[1] = -s->t[1];
        m2.t[2] = s->t[2];
    }
    for (; i < 15; i++) {
        uint8_t *frame = ANIM(gobj)->frames_18[i];

        r[0] = (rand() & 0xff) - 128;
        r[1] = (rand() & 0xff) - 128;
        r[2] = (rand() & 0xff) - 128;
        if (i == 1 || i == 7 || i == 4 || i == 10 || i == 6 || i == 12)
            continue;
        v.x = -ANIM(gobj)->rot_24[i].x;
        v.y = ANIM(gobj)->rot_24[i].y;
        v.z = -ANIM(gobj)->rot_24[i].z;
        v.x += r[0];
        v.y += r[1];
        v.z += r[2];
        EGSFrameSetRotationParentYXZ(frame, &v);
    }
    EGSFrameUpdateHierarchy(ANIM(gobj)->hierarchy_0c);
    EGSFrameSetMatrix(ANIM(gobj)->frames_18[6], 0, &m1);
    EGSFrameSetMatrix(ANIM(gobj)->frames_18[12], 0, &m2);
    EGSFrameUpdateHierarchy(ANIM(gobj)->hierarchy_0c);
    iAnimateFrameSaveOffLocalMatrix(ANIM(gobj)->frames_18[14], (uint8_t *)&mElectrocuteSaved14);
    iAnimateFrameSaveOffLocalMatrix(ANIM(gobj)->frames_18[6], (uint8_t *)&mElectrocuteSaved6);
    iAnimateFrameSaveOffLocalMatrix(ANIM(gobj)->frames_18[12], (uint8_t *)&mElectrocuteSaved12);
}





