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








