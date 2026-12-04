#include "sf3/recovered.h"

/* EdgeGobjUpdateBeforeCollision: SYPHON.MAP name (SF2 counterpart, same callees FriendlyGobjGetReferenceY / JoystickGobjGetIntendedClimbDir / iEdgeGobjFindFloorEdgesAndPutUpFakePolys). Fills the edge work area (player record +12532): position, two hand bone positions (y negated), reference position with friendly reference height, intended climb direction, velocity / 4096, animation pointer; then finds floor edges. Work-area field names are authored. */

void EdgeGobjUpdateBeforeCollision(uint8_t *gobj)
{
    typedef struct SfEdgeVec { int32_t x, y, z, w; } SfEdgeVec;
    typedef struct SfEdgeWork {
        uint8_t pad_000[1780];
        SfEdgeVec pos_6f4;
        uint8_t dir_704[16];
        int32_t vel_714[4];
        SfEdgeVec ref_724;
        SfEdgeVec hand0_734;
        SfEdgeVec hand1_744;
        uint8_t *anim_754;
    } SfEdgeWork;
    extern int32_t FriendlyGobjGetReferenceY(uint8_t *gobj, int32_t mode);
    extern void JoystickGobjGetIntendedClimbDir(uint8_t *gobj, uint8_t *dir, int32_t mode);
    extern void iEdgeGobjFindFloorEdgesAndPutUpFakePolys(uint8_t *gobj, SfEdgeWork *work);
    uint8_t *base = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 288);
    SfEdgeWork *work = (SfEdgeWork *)(base + 12532);
    int32_t *p;

    work->pos_6f4 = **(SfEdgeVec **)(gobj + 12);
    p = *(int32_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 32);
    work->hand0_734.x = p[5];
    work->hand0_734.y = p[6];
    work->hand0_734.z = p[7];
    work->hand0_734.y = -work->hand0_734.y;
    p = *(int32_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 8);
    work->hand1_744.x = p[5];
    work->hand1_744.y = p[6];
    work->hand1_744.z = p[7];
    work->hand1_744.y = -work->hand1_744.y;
    work->ref_724 = work->pos_6f4;
    work->ref_724.y = FriendlyGobjGetReferenceY(gobj, 0);
    JoystickGobjGetIntendedClimbDir(gobj, work->dir_704, 0);
    work->vel_714[0] = *(int32_t *)(*(uint8_t **)(gobj + 12) + 96) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 112);
    work->vel_714[1] = *(int32_t *)(*(uint8_t **)(gobj + 12) + 100) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 116);
    work->vel_714[2] = *(int32_t *)(*(uint8_t **)(gobj + 12) + 104) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 120);
    work->vel_714[0] /= 4096;
    work->vel_714[1] /= 4096;
    work->vel_714[2] /= 4096;
    work->anim_754 = *(uint8_t **)(gobj + 8) + 40;
    iEdgeGobjFindFloorEdgesAndPutUpFakePolys(gobj, work);
}