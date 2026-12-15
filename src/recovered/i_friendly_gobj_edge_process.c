#include "sf3/recovered.h"

/* iFriendlyGobjEdgeProcess: name from the SF2 prototype SYPHON.MAP (SF2 0x800B7E08, 912 bytes, same callees: FriendlyGobjGetReferenceY, iFriendlyLinkUpEdges, iFriendlyGobjClassifyEdge, iFriendlyGobjHandleEdges*); mode switch uses the jump table at 0x8010E22C (first 80 bytes). JoystickGobjGetIntendedClimbDir (0x80051F50) is a guessed name. */

/* iFriendlyGobjEdgeProcess: name from the SF2 prototype SYPHON.MAP (SF2 0x800B7E08, 912 bytes, followed
   by FriendlyGobjEdgeProcess in both games). Once per frame it snapshots the game object's position,
   two bone vectors and its velocity into the friendly-edge work area, links up and classifies the
   collected edges, then runs the edge handler selected by the mode (switch, jump table 0x8010E22C).
   Callee names from the same MAP; the call at 0x800C08C8 prepares the same direction vector as EdgeGobjUpdateBeforeCollision.
   The work-area layout is partial (offsets as in retail). */

typedef struct SfFeVec {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t w;
} SfFeVec;

typedef struct SfFeBone {
    uint8_t pad_00[20];
    int32_t x;
    int32_t y;
    int32_t z;
} SfFeBone;

typedef struct SfFeHandler {
    uint8_t done;
    uint8_t pad_01[3];
    int32_t count;
    uint8_t pad_08[288];
} SfFeHandler;

typedef struct SfFeWork {
    uint8_t pad_0000[68];
    SfFeHandler handler[5];
    uint8_t last_done;
    uint8_t pad_060d[3];
    int32_t last_count;
    uint8_t pad_0614[220];
    uint8_t processed;
    uint8_t pad_06f1[3];
    SfFeVec pos;
    uint8_t pad_0704[16];
    int32_t vel[3];
    uint8_t pad_0720[4];
    SfFeVec ref;
    int32_t bone0[3];
    int32_t pad_0740;
    int32_t bone1[3];
    int32_t pad_0750;
    uint8_t *ptr_0754;
    uint8_t edges[3480];
    int32_t edge_count;
} SfFeWork;

typedef struct SfFeMotion {
    uint8_t pad_00[96];
    int32_t a[3];
    int32_t pad_6c;
    int32_t b[3];
} SfFeMotion;

typedef struct SfFeSkeleton {
    uint8_t pad_00[8];
    SfFeBone *bone8;
    uint8_t pad_0c[20];
    SfFeBone *bone32;
} SfFeSkeleton;

typedef struct SfFeInfo {
    uint8_t pad_00[24];
    SfFeSkeleton *skeleton;
} SfFeInfo;

typedef struct SfFeGobj {
    uint8_t pad_00[8];
    SfFeInfo *info;
    SfFeVec *pos;
    uint8_t pad_10[16];
    uint8_t *player;
} SfFeGobj;

extern void JoystickGobjGetIntendedClimbDir(uint8_t *gobj, int32_t *area, uint8_t jump);
extern int32_t FriendlyGobjGetReferenceY(SfFeGobj *gobj, int32_t mode);
extern void iFriendlyLinkUpEdges(SfFeWork *work);
extern void iFriendlyGobjClassifyEdge(SfFeGobj *gobj, SfFeWork *work, uint8_t *edge);
extern void iFriendlyGobjHandleEdges0(SfFeGobj *gobj, SfFeWork *work);
extern void iFriendlyGobjHandleEdges0Jump(SfFeGobj *gobj, SfFeWork *work);
extern void iFriendlyGobjHandleEdges4(SfFeGobj *gobj, SfFeWork *work);
extern void iFriendlyGobjHandleEdges8(SfFeGobj *gobj, SfFeWork *work);
extern void iFriendlyGobjHandleEdges8Up(SfFeGobj *gobj, SfFeWork *work);
extern void iFriendlyGobjHandleEdges12(SfFeGobj *gobj, SfFeWork *work);

void iFriendlyGobjEdgeProcess(SfFeGobj *gobj, int32_t mode)
{
    uint8_t *base = *(uint8_t **)(gobj->player + 288);
    SfFeWork *work = (SfFeWork *)(base + 12532);
    SfFeBone *bone;
    SfFeMotion *motion;
    int32_t i;

    JoystickGobjGetIntendedClimbDir((uint8_t *)gobj, (int32_t *)(base + 14328), mode == 3 || mode == 5);
    if (!work->processed) {
        work->processed = 1;
        work->pos = *gobj->pos;
        bone = gobj->info->skeleton->bone32;
        work->bone0[0] = bone->x;
        work->bone0[1] = bone->y;
        work->bone0[2] = bone->z;
        work->bone0[1] = -work->bone0[1];
        bone = gobj->info->skeleton->bone8;
        work->bone1[0] = bone->x;
        work->bone1[1] = bone->y;
        work->bone1[2] = bone->z;
        work->bone1[1] = -work->bone1[1];
        work->ref = work->pos;
        work->ref.y = FriendlyGobjGetReferenceY(gobj, 0);
        work->vel[0] = ((SfFeMotion *)gobj->pos)->a[0] + ((SfFeMotion *)gobj->pos)->b[0];
        work->vel[1] = ((SfFeMotion *)gobj->pos)->a[1] + ((SfFeMotion *)gobj->pos)->b[1];
        work->vel[2] = ((SfFeMotion *)gobj->pos)->a[2] + ((SfFeMotion *)gobj->pos)->b[2];
        work->vel[0] /= 4096;
        work->vel[1] /= 4096;
        work->vel[2] /= 4096;
        work->ptr_0754 = (uint8_t *)gobj->info + 40;
        iFriendlyLinkUpEdges(work);
        work->handler[0].done = 0;
        work->handler[1].done = 0;
        work->handler[2].done = 0;
        work->handler[3].done = 0;
        work->handler[4].done = 0;
        work->last_done = 0;
        work->handler[0].count = 0;
        work->handler[1].count = 0;
        work->handler[2].count = 0;
        work->handler[3].count = 0;
        work->handler[4].count = 0;
        work->last_count = 0;
        for (i = 0; i < work->edge_count; i++) {
            iFriendlyGobjClassifyEdge(gobj, work, (uint8_t *)work + 1880 + i * 116);
        }
    }
    switch (mode) {
    case 2:
        if (!work->handler[0].done) {
            work->handler[0].done = 1;
            iFriendlyGobjHandleEdges0(gobj, work);
        }
        break;
    case 3:
        if (!work->handler[1].done) {
            work->handler[1].done = 1;
            iFriendlyGobjHandleEdges0Jump(gobj, work);
        }
        break;
    case 4:
        if (!work->handler[2].done) {
            work->handler[2].done = 1;
            iFriendlyGobjHandleEdges4(gobj, work);
        }
        break;
    case 5:
        if (!work->handler[3].done) {
            work->handler[3].done = 1;
            iFriendlyGobjHandleEdges8(gobj, work);
        }
        break;
    case 21:
        if (!work->handler[4].done) {
            work->handler[4].done = 1;
            iFriendlyGobjHandleEdges8Up(gobj, work);
        }
        break;
    case 6:
        if (!work->last_done) {
            work->last_done = 1;
            iFriendlyGobjHandleEdges12(gobj, work);
        }
        break;
    }
}