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
