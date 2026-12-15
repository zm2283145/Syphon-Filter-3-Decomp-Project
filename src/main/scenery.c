/* SF3 unit: reloc_obj_scen | RELOC_OBJ_SCEN */
#include "sf3/recovered.h"

/* RELOC_OBJ_SCEN: SYPHON.MAP name by position (SF2 0x800BCD04, same size and references: gGobjArray, gTrainSpeed,
 * gTunnelMode, gTunnelCount, UpdateScenery, DamageGOBJDestroy, LevelCreateGOBJ, PathSetupEX, RegisterScenery,
 * memset, dummyMoveInfo). Message handler of scenery objects: 15 sets the train speed or the tunnel mode/count,
 * 9 updates the scenery, 24 destroys the given object, 2 creates the scenery object, registers it and gives it the
 * static move info with the train speed as its velocity. mSceneryZeroVector (0x8010E37C) is a guessed name. */
typedef struct SfSceneryVec { int32_t x, y, z, pad; } SfSceneryVec;
typedef struct SfSceneryMsg {
    uint16_t type;
    uint16_t pad_02;
    uint32_t data;
    int32_t gobj;
} SfSceneryMsg;
typedef struct SfSceneryMoveInfo {
    uint8_t pad_00[16];
    SfSceneryVec speed_10;
} SfSceneryMoveInfo;

extern int32_t gTrainSpeed;
extern int16_t gTunnelMode;
extern int16_t gTunnelCount;
extern SfSceneryMoveInfo dummyMoveInfo;
extern const SfSceneryVec mSceneryZeroVector;
extern void UpdateScenery(void);
extern void DamageGOBJDestroy(SfAddress gobj, SfAddress source, int32_t damage);
extern void LevelCreateGOBJ(int32_t id, int32_t flags);
extern void PathSetupEX(uint8_t *gobj, int32_t mode);
extern void RegisterScenery(uint8_t *gobj);
extern void *memset(void *dst, int32_t value, uint32_t size);

void RELOC_OBJ_SCEN(SfSceneryMsg *msg)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[msg->gobj];
    uint32_t type = msg->type;
    SfSceneryVec speed;
    SfSceneryVec v;

    if (type == 15) {
        int32_t kind = (msg->data >> 12) & 0xFF;
        int32_t value = msg->data & 0x3FF;
        if (kind == 1) {
            gTrainSpeed = value;
        } else if (kind == 2) {
            gTunnelMode = 1;
            if (value != 666) {
                gTunnelCount = value;
            } else {
                gTunnelCount = 32000;
            }
        }
    }
    if (type == 9) {
        UpdateScenery();
    } else if (type == 24) {
        DamageGOBJDestroy(gGobjArray[msg->data], (SfAddress)gobj, 96);
    } else if (type == 2) {
        gobj[38] = 0;
        LevelCreateGOBJ(*(int16_t *)(gobj + 2), 0);
        *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) = 32767;
        PathSetupEX(gobj, 1);
        RegisterScenery(gobj);
        memset(&v, 0, 16);
        v.x = gTrainSpeed << 12;
        v.y = 0;
        v.z = 0;
        speed = v;
        v = mSceneryZeroVector;
        *(uint8_t *)(*(uint8_t **)(gobj + 8) + 11) |= 0x40;
        *(uint8_t *)(*(uint8_t **)(gobj + 8) + 11) |= 0x04;
        *(SfSceneryMoveInfo **)(gobj + 12) = &dummyMoveInfo;
        dummyMoveInfo.speed_10 = speed;
        *(SfSceneryVec *)(*(uint8_t **)(gobj + 12) + 80) = speed;
        *(SfSceneryVec *)(*(uint8_t **)(gobj + 12) + 32) = speed;
        *(SfSceneryVec *)(*(uint8_t **)(gobj + 12) + 96) = speed;
        *(SfSceneryVec *)(*(uint8_t **)(gobj + 12) + 48) = v;
        *(SfSceneryVec *)(*(uint8_t **)(gobj + 12) + 112) = v;
    }
}
/* SF3 unit: register_scenery | RegisterScenery */
#include "sf3/recovered.h"

/* RegisterScenery: SYPHON.MAP name by position (between RELOC_OBJ_SCEN and InitScenery). Compiler gcc-2.7.2-psx. */

/* RegisterScenery: SYPHON.MAP name by position (between RELOC_OBJ_SCEN and InitScenery) with the same SF2 references
 * (gameObjectsInfo, gRestartFlag, gSceneryCount, gActiveSceneryCount, gTunnelMode, gSceneryMasterAnimCount,
 * gTrackOffset, gSceneryMasterAnims). mLastSceneryId (the SF2 MAP's gTrainVisibility+4 slot), mSceneryResetByte,
 * mSceneryKindModels and gSceneryAnims are authored names; ssSceneryId and SysSceneryUpdate are existing SF3 names. */
typedef struct SfSceneryObjectInfo {
    uint8_t pad_00[40];
    int16_t kind_28;
    uint8_t pad_2a[34];
} SfSceneryObjectInfo;

/* Struct view for the call argument: an in-struct load may be scheduled above the scalar ssSceneryId store (gcc 2.7.2
 * alias rule), so both id loads precede the store as in retail. */
typedef struct SfSceneryGobjId { int16_t pad_00; int16_t id_02; } SfSceneryGobjId;

extern SfSceneryObjectInfo *gameObjectsInfo_far;
extern int32_t mLastSceneryId;
extern uint8_t gRestartFlag;
extern int16_t gSceneryCount;
extern uint16_t gActiveSceneryCount;
extern int16_t gTunnelMode;
extern uint16_t gSceneryMasterAnimCount;
extern int32_t gTrackOffset;
extern uint8_t mSceneryResetByte;
extern uint8_t *gSceneryMasterAnims[];
extern SfAddress gSceneryAnims[];
extern uint8_t *mSceneryKindModels[];
extern uint16_t ssSceneryId;
extern void SysSceneryUpdate(void);

void RegisterScenery(uint8_t *gobj)
{
    int32_t id = *(int16_t *)(gobj + 2);
    uint8_t *model = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 16);
    int32_t kind = gameObjectsInfo_far[id].kind_28;
    int32_t i;

    if (id < mLastSceneryId) {
        gRestartFlag = 1;
    }
    mLastSceneryId = *(int16_t *)(gobj + 2);
    if (gRestartFlag) {
        gSceneryCount = 0;
        gActiveSceneryCount = 0;
        gTunnelMode = 0;
        gSceneryMasterAnimCount = 0;
        gTrackOffset = 0;
        gRestartFlag = 0;
        mSceneryResetByte = 0;
    }
    for (i = 0; i < gSceneryMasterAnimCount; i++) {
        if (gSceneryMasterAnims[i] == model) {
            return;
        }
    }
    if (i == 0) {
        ssSceneryId = *(uint16_t *)(gobj + 2);
        EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)SysSceneryUpdate, 4, ((SfSceneryGobjId *)gobj)->id_02);
    }
    if (kind != 0 && kind < 4) {
        mSceneryKindModels[kind] = model;
        *(uint32_t *)(model + 40) |= 0x80000;
    } else {
        gSceneryMasterAnims[gSceneryMasterAnimCount++] = model;
        gSceneryAnims[gActiveSceneryCount++] = *(SfAddress *)(gobj + 8);
    }
    gobj[39] |= 2;
    *(uint32_t *)(model + 40) |= 0x40000;
}

/* SF3 unit: scenery_init | InitScenery */
#include "sf3/recovered.h"

/* gRestartFlag and gTrackBase are SF2 prototype SYPHON.MAP counterpart names.
 * gPlayerInfoFar aliases gPlayerInfo (absolute addressing). */
extern uint8_t gRestartFlag;
extern int32_t gTrackBase;
extern SfAddress gPlayerInfoFar[];

void InitScenery(void)
{
    int32_t track = *(int32_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gPlayerInfoFar[0] + 8u) + 0xcu) + 0x14u);

    gRestartFlag = 1;
    gTrackBase = track + 1000;
}

/* SF3 unit: scenery_tunnel | TunnelScenery */
#include "sf3/recovered.h"

/* gTunnelMode and gTunnelCount are SF2 prototype SYPHON.MAP counterpart names
 * (16-bit cells). They are declared as byte objects so the matching linker
 * accepts their half-word (non-word) alignment; stores go through 16-bit views. */
extern uint8_t gTunnelMode;
extern uint8_t gTunnelCount;

void TunnelScenery(int32_t count)
{
    *(int16_t *)&gTunnelMode = 1;
    *(int16_t *)&gTunnelCount = count - 1;
}

/* SF3 unit: update_scenery | UpdateScenery */
#include <stdint.h>

/* SF3 MAIN 0x800C5CD4 (1172 bytes). UpdateScenery: SF2 prototype SYPHON.MAP name (SF2 0x800BD198).
 * Per-frame scenery update: animates the master scenery anims, then each scenery slot's model and anim,
 * with the tunnel/track offsets applied. Fresh C from the SF3 disassembly; no SF1/SF2 source exists.
 * Whole function rebuilds byte-exact against SF3 retail; copilot sweep round 16. */

typedef struct { int32_t x, y, z, w; } V4;

extern uint8_t *gPlayerInfo;
extern uint8_t *gCameraArray[];
extern uint8_t **gGobjArray;
extern int32_t gTrackOffset;
extern int32_t gTrackBase;
extern int32_t mPersistentText;
extern uint16_t gSceneryCount;
extern uint16_t gSceneryMasterAnimCount;
extern uint16_t gTunnelMode;
extern uint16_t gTunnelCount;
extern uint8_t mSceneryResetByte;
extern int32_t mSceneryLastActive;
extern uint8_t mSceneryNeedsInit;
extern int32_t gTrainSpeed;
extern uint8_t *mSceneryKindModels[];
extern uint8_t *gSceneryMasterAnims[];
extern uint8_t *mScenerySlotModels[];
extern uint8_t *gSceneryAnims[];
extern uint8_t *D_80119D58;
extern char D_8010E38C[];
extern char D_8010E398[];

extern void InitScenery(void);
extern int rand(void);
extern void EGSDisplayAddAnim(void *cam, uint8_t *anim);
extern void EGSDisplayDeleteAnim(void *cam, uint8_t *anim);
extern void CobjAddBulletCollisionBoxGobj(uint8_t *gobj, int a, int b, int c);
extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *gobj);
extern void SysPostMessage(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);
extern void InterfaceMessage(int a, char *msg, int b);

void UpdateScenery(void)
{
    uint8_t *player = gPlayerInfo;
    uint8_t warnB = 0;
    uint8_t warnA = 0;
    V4 cpos;
    V4 pos;
    uint8_t *cam;
    uint8_t *anim;
    uint8_t *model;
    uint8_t *gobj;
    int32_t dist;
    int32_t first, last, i, n, z, px;
    int32_t offset, base;
    uint16_t mode;

    if (player == 0)
        return;
    pos = **(V4 **)(player + 0xC);
    px = pos.x;
    if (mSceneryNeedsInit) {
        mSceneryNeedsInit = 0;
        InitScenery();
    }
    cam = gCameraArray[0];
    offset = gTrackOffset;
    base = gTrackBase;
    dist = base - (*(int32_t *)(cam + 0x14) - offset);
    first = (dist - mPersistentText - 2500) / 5120;
    last = (dist + mPersistentText + 2500) / 5120;
    cpos.x = *(int32_t *)(cam + 0x14);
    cpos.y = *(int32_t *)(cam + 0x18);
    cpos.z = *(int32_t *)(cam + 0x1C);
    cpos.y = -cpos.y;
    if (gSceneryCount <= last) for (i = gSceneryCount; i <= last; i++) {
        model = gSceneryMasterAnims[rand() % gSceneryMasterAnimCount];
        mode = gTunnelMode;
        if (mode != 0) {
            model = mSceneryKindModels[mode];
            if (mode == 2) {
                if (gTunnelCount-- == 0)
                    gTunnelMode++;
            } else {
                gTunnelMode = (mode + 1) % 4;
            }
        }
        mScenerySlotModels[gSceneryCount++ & 3] = model;
    }
    i = first;
    z = base + offset - i * 5120;
    for (n = 0; i <= last; i++, n++, z -= 5088) {
        anim = gSceneryAnims[n];
        *(uint8_t **)(anim + 0x10) = mScenerySlotModels[i % 4];
        *(int32_t *)(*(uint8_t **)(anim + 0xC) + 0x14) = z;
        if ((*(uint32_t *)(*(uint8_t **)(anim + 0x10) + 0x28) & 0x80000) && z >= px && z - 0x1400 <= px) {
            if (*(uint8_t **)(anim + 0x10) == D_80119D58)
                warnA = 1;
            else
                warnB = 1;
        }
        if (*(int32_t *)anim == 0) {
            gobj = gGobjArray[*(uint16_t *)(anim + 0x14) & 0x3FF];
            EGSDisplayAddAnim(gCameraArray, anim);
            CobjAddBulletCollisionBoxGobj(gobj, 1, 0, 0);
        }
    }
    if (warnA) {
        if (mSceneryResetByte) {
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x270000, 0, 0, 0);
            InterfaceMessage(0, D_8010E38C, 0);
            mSceneryResetByte = 0;
        }
    } else if (warnB) {
        if (!mSceneryResetByte) {
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x230000, 0, 0, 0);
            InterfaceMessage(0, D_8010E398, 0);
            mSceneryResetByte = 1;
        }
    }
    if (n < mSceneryLastActive) for (i = n; i < mSceneryLastActive; i++) {
        EGSDisplayDeleteAnim(gCameraArray, gSceneryAnims[i]);
        CobjRemoveBulletCollisionBoxGobj(gGobjArray[*(uint16_t *)(gSceneryAnims[i] + 0x14) & 0x3FF]);
    }
    mSceneryLastActive = n - 1;
    gTrackOffset += gTrainSpeed;
}









