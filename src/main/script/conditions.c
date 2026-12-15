/* SF3 unit: ss_dist_gobj_to_gobj | ssDistGobjToGobj */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_gobj_commands.c, SF2 retail 0x800AF9F0); names from the SF2 SYPHON.MAP. */

int32_t ssDistGobjToGobj(int16_t first, int16_t second)
{
    extern void ObjectIDGetPosition(int32_t id, int32_t *position);
    int32_t a[4];
    int32_t b[4];
    int32_t distance;
    ObjectIDGetPosition(first, a);
    ObjectIDGetPosition(second, b);
    EGSGeometry_GetFuzzyDistancePoint2Point(a, b, &distance);
    return distance;
}

/* SF3 unit: ss_npc_track_elevator | ssNpcTrackElevator */
#include "sf3/recovered.h"

/* ssNpcTrackElevator: SYPHON.MAP name by position (SF2 order: after ssDistGobjToGobj, before ssVarSetInfo; references
 * gGobjArray). Sets the height of both corners of an NPC's movement box (+0x158 block, two vectors at +0x44) to the
 * elevator object's root height (Y negated), and sets flag 0x40 / clears flag 0x80 of the box flags (+0x40). Field
 * names are authored. */
typedef struct SfTrackVec { int32_t x, y, z, pad; } SfTrackVec;
typedef struct SfTrackBox { SfTrackVec low, high; } SfTrackBox;


void ssNpcTrackElevator(int32_t npc, int32_t elevator)
{
    uint8_t *data = *(uint8_t **)(gGobjArray[(int16_t)npc] + 12);
    uint8_t *frame = *(uint8_t **)(*(uint8_t **)(gGobjArray[(int16_t)elevator] + 8) + 12);
    SfTrackBox box;
    SfTrackVec position;
    uint8_t *target;

    position.x = *(int32_t *)(frame + 20);
    position.y = *(int32_t *)(frame + 24);
    position.z = *(int32_t *)(frame + 28);
    position.y = -position.y;
    box = *(SfTrackBox *)(*(uint8_t **)(data + 344) + 68);
    box.low.y = position.y;
    box.high.y = position.y;
    target = *(uint8_t **)(data + 344);
    *(uint32_t *)(target + 64) = (*(uint32_t *)(target + 64) | 0x40) & ~0x80;
    *(SfTrackBox *)(target + 68) = box;
}
/* SF3 unit: ss_var_set_info | ssVarSetInfo */
#include "sf3/script.h"

extern uint8_t *gLevelSerial;
extern int32_t gPlayerInfoE4;
extern uint16_t ssNearestChainDistance;
extern uint16_t gInterfaceHighlightSlot;
extern uint16_t gLevelStageIndex;
extern uint16_t gLevelStage;

/* Keep the next selector constant out of each position-case branch delay slot. */
static inline int32_t ssVarInfoKind(int32_t kind)
{
#ifdef SF_PS1_MATCHING
    __asm__ volatile("" : : : "$2");
#endif
    return kind;
}

static inline void iSsVarSetInfo(uint16_t var, int32_t kind)
{
    uint8_t *data = *(uint8_t **)(gLevelSerial + 12);
    SfScriptView *script;
    uint16_t *slot;
    int32_t v;

    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    slot = (uint16_t *)((uint8_t)var * 2 + (uint32_t)script->vars_0c);
    if (kind == 0) {
        *slot = gPlayerInfoE4;
    } else if (kind == 1) {
        v = *(int32_t *)(data + 28);
        if (v < 0) {
            v = -v;
        }
        *slot = v >> 5;
    } else if (ssVarInfoKind(kind) == 2) {
        v = *(int32_t *)(data + 20);
        if (v < 0) {
            v = -v;
        }
        *slot = v >> 5;
    } else if (ssVarInfoKind(kind) == 3) {
        goto kind3;
    } else if (kind == 4) {
        goto kind4;
    } else if (kind == 5) {
        goto kind5;
    } else if (kind == 6) {
        *slot = gLevelStage;
    } else {
        *slot = 0;
    }
    return;
kind5:
    *slot = gLevelStageIndex;
    return;
kind4:
    *slot = gInterfaceHighlightSlot;
    return;
kind3:
    *slot = ssNearestChainDistance;
}

void ssVarSetInfo(uint32_t var, int32_t kind)
{
    iSsVarSetInfo(var, kind);
}

/* SF3 unit: script_level_disable_npcs | ssLevelDisableNPCs */
#include "sf3/script.h"

/* gLevelGameObjCount is the SF2 prototype SYPHON.MAP counterpart name. */
extern int32_t gLevelGameObjCount;

void ssLevelDisableNPCs(void)
{
    int32_t i;

    for (i = 0; i < gLevelGameObjCount; i++) {
        SfAddress gobj = gGobjArray[i];

        if (*(uint8_t *)(uintptr_t)(gobj + 0x26u) == 2) {
            *(uint8_t *)(uintptr_t)(gobj + 0x27u) |= 2;
        }
    }
}

/* SF3 unit: script_level_disable_generators | ssLevelDisableGenerators */
#include "sf3/script.h"

/* gNPCGeneratorCount is the SF2 prototype SYPHON.MAP counterpart name. */
extern int32_t gNPCGeneratorCount;

void ssLevelDisableGenerators(void)
{
    int32_t i;

    for (i = 0; i < gNPCGeneratorCount; i++) {
        NPCDisableGenerator(i);
    }
}

/* SF3 unit: ss_gobj_force_sorting | ssGobjForceSorting */
#include "sf3/recovered.h"

/* ssGobjForceSorting: SYPHON.MAP name (SF2 counterpart by position, size 180 and references gGobjArray). Sets/clears the forced-sorting flag (bit 24) of a gobj model and its 7-bit depth bias (bits 25-31). The goto layout reproduces retail's linear compare chain with the case bodies in reverse order. */

void ssGobjForceSorting(uint16_t index, int32_t mode)
{
    uint8_t *model;
    int32_t bias;

    model = *(uint8_t **)((uint8_t *)gGobjArray[index] + 8);
    if (mode == 0) {
        *(uint32_t *)(model + 0x14) &= ~0x01000000;
        return;
    }
    *(uint32_t *)(model + 0x14) |= 0x01000000;
    if (mode == 1) goto back2;
    if (mode == 2) goto back1;
    if (mode == 3) goto level;
    bias = 16;
    if (mode != 4) goto set;
    bias = 8;
    goto set;
level:
    bias = 0;
    goto set;
back1:
    bias = -8;
    goto set;
back2:
    bias = -16;
set:
    *(uint32_t *)(model + 0x14) = (*(uint32_t *)(model + 0x14) & 0x01FFFFFF) | (bias << 25);
}

/* SF3 unit: script_model_op_callback | ssModelOpCallback */
#include "sf3/recovered.h"

/* ssModelOpCallback: SYPHON.MAP name (SF2 counterpart between ssGobjForceSorting and ssGobjUseTerrainModel, same EGSHogGetBlock / EGSDisplayRegisterHMD / gModelHeaders / SysPostMessage sequence; SF3 adds the second HMD block when the streamed HOG has two blocks). Stream-complete callback for script model op 1/2: registers the streamed HMD on the waiting gobj's model record and posts message 1/2. */

typedef struct SfMocHeader {
    uint8_t pad_00[16];
    int32_t word_10;
    int32_t pad_14;
    int32_t word_18;
    uint8_t pad_1c[12];
} SfMocHeader;

typedef struct SfMocModel {
    uint8_t pad_00[32];
    uint8_t *hmd_20;
    uint8_t *hmd2_24;
    uint32_t flags_28;
} SfMocModel;

extern int16_t gStreamingModelGobjID;
extern int16_t gStreamingModelSlot;
extern SfHog gStreamingHog;
extern uint8_t *gStreamingModel;
extern SfMocHeader gModelHeaders[];
extern void EGSDisplayRegisterHMD(uint8_t *hmd);

void ssModelOpCallback(void)
{
    SfMocModel *model = *(SfMocModel **)(*(uint8_t **)((uint8_t *)gGobjArray[gStreamingModelGobjID] + 8) + 16);
    uint8_t *hmd;

    EGSHogGetBlock(&gStreamingHog, 0, (SfAddress *)&gStreamingModel);
    hmd = gStreamingModel;
    EGSDisplayRegisterHMD(hmd);
    model->hmd_20 = gStreamingModel;
    model->flags_28 &= ~0x800000;
    *(int32_t *)(hmd + 16) = gModelHeaders[gStreamingModelSlot].word_10;
    *(int32_t *)(hmd + 24) = gModelHeaders[gStreamingModelSlot].word_18;
    if (EGSHogGetBlockCount(&gStreamingHog) == 2) {
        EGSHogGetBlock(&gStreamingHog, 1, (SfAddress *)&gStreamingModel);
        model->hmd2_24 = gStreamingModel;
    }
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gStreamingModelGobjID | 0x200000, 0, 0, 0);
}
/* SF3 unit: script_gobj_use_terrain_model | ssGobjUseTerrainModel */
#include "sf3/recovered.h"

/* ssGobjUseTerrainModel: SYPHON.MAP name by position (follows ssModelOpCallback, precedes ssSectorOp as in SF2; SF3 body is 188 B, SF2's 276 B has an extra EGSDebugAssert path). Points a gobj's model record at a terrain sector model: copies the 32-byte header, stores the kseg0 HMD pointer (id -1 at +2) and sets model flags 0x09000000 / clears 0x04000000. Index-first address keeps retail's addu order. */

typedef struct SfTmModel32 {
    int32_t word[8];
} SfTmModel32;

typedef struct SfTmModel {
    SfTmModel32 head_00;
    uint8_t *hmd_20;
    uint8_t *hmd2_24;
    uint32_t flags_28;
} SfTmModel;

extern uint8_t *gTerrSector;

void ssGobjUseTerrainModel(uint16_t id, int32_t index)
{
    uint8_t **entry = (uint8_t **)((uint32_t)(index << 6) + (uint32_t)gTerrSector);
    SfTmModel *src = *(SfTmModel **)(*entry + 16);
    uint8_t *hmd = (uint8_t *)((uint32_t)src->hmd_20 | 0x80000000);
    SfTmModel *model = *(SfTmModel **)(*(uint8_t **)((uint8_t *)gGobjArray[id] + 8) + 16);

    *(int16_t *)(hmd + 2) = -1;
    model->hmd_20 = hmd;
    model->head_00 = (*(SfTmModel **)(*entry + 16))->head_00;
    model->flags_28 = (model->flags_28 & ~0x04000000) | 0x09000000;
}
/* SF3 unit: script_sector_op | ssSectorOp */
#include "sf3/script.h"

/* gTerrSector is the SF2 prototype SYPHON.MAP counterpart name. */
extern uint8_t *gTerrSector;

void ssSectorOp(uint16_t operation, uint32_t sector)
{
    uint8_t *record = *(uint8_t **)(gTerrSector + sector * 64);

    if (operation == 0) {
        record[8] |= 8;
    } else {
        record[8] &= ~8;
    }
}

/* SF3 unit: script_model_op | ssModelOp */
#include "sf3/recovered.h"

/* ssModelOp: name from the SF2 prototype SYPHON.MAP (SF2 0x800AAC5C, 940 bytes, follows ssSectorOp in both games); op switch uses the 7-entry jump table at 0x8010E180 (rdata starts with the NPC.HOG path format at 0x8010E170). Guessed names: ssModelOpOverlayInit (overlay routine 0x8016D1D0), gModelLoadedGobj, gModelHogExt. */

/* ssModelOp: name from the SF2 prototype SYPHON.MAP (SF2 0x800AAC5C, follows ssSectorOp there as
   here; SF3 is 952 bytes vs 940). Script model operation: op 1/2 stream an NPC model HOG into a
   free model slot (op 1 waits for the stream), op 3 unloads one and deactivates the game objects
   using it, op 4/6 copy a model pointer between the player and a game object, op 5 restores the
   player model, op 0 calls an overlay routine (guessed name ssModelOpOverlayInit).
   Global names from the SF2 MAP (gModelLoaded, gStreamingModelGobjID, gStreamingModelName,
   gStreamingModelSlot, gStreamingHog, gModelHogs, gModelStreamHeader, gLevelNames);
   gModelLoadedGobj and gModelHogExt are GUESSES for the SF2 gModelLoaded+4/+8 slots. */

typedef struct SfMoModel {
    uint8_t pad_00[40];
    uint32_t flags_28;
} SfMoModel;

typedef struct SfMoInfo {
    int32_t active_00;
    int32_t pad_04;
    uint8_t flags_08;
    uint8_t pad_09[7];
    SfMoModel *model_10;
} SfMoInfo;

typedef struct SfMoGobj {
    int16_t pad_00;
    int16_t id_02;
    int32_t pad_04;
    SfMoInfo *info_08;
    uint8_t pad_0c[27];
    uint8_t flags_27;
} SfMoGobj;

typedef struct SfMoObjInfo {
    int32_t model_00;
    uint8_t pad_04[72];
} SfMoObjInfo;

typedef struct SfMoModelInfo {
    int32_t pad_00;
    char *name_04;
    uint8_t pad_08[12];
} SfMoModelInfo;

extern SfMoGobj *gPlayerInfo;
extern SfMoObjInfo *gameObjectsInfo_far;
extern SfMoModelInfo *gameObjectsModelInfo_far;
extern int16_t gSysInfo[];
extern char *gLevelNames[];
extern uint8_t *gModelHogs[];
extern int16_t gModelLoaded[2];
extern SfMoGobj *gModelLoadedGobj;
extern char gModelHogExt[8];
extern SfHogSectorHeaderView *gModelStreamHeader;
extern int16_t gStreamingModelGobjID;
extern char *gStreamingModelName;
extern int16_t gStreamingModelSlot;
extern uint8_t *gStreamingHog;

extern SfMoGobj *WeaponGetAnim(SfMoGobj *gobj);
extern void ssModelOpOverlayInit(uint16_t id);
extern void NPCDeactivateImmediate(int32_t id);
extern int sprintf(char *out, const char *fmt, ...);
extern int strlen(const char *s);
extern char *strcat(char *dst, const char *src);
extern void StreamSynchronous(void);
extern void ssModelOpCallback();

void ssModelOp(uint16_t op, int32_t id)
{
    SfMoGobj *player = gPlayerInfo;
    SfMoGobj *anim = WeaponGetAnim(player);
    SfMoGobj *gobj;
    SfMoInfo *info;
    uint8_t *hog;
    char *name;
    char path[56];
    int32_t i;
    int32_t slot;
    uint8_t found;

    switch (op) {
    case 0:
        ssModelOpOverlayInit(id);
        break;
    case 6:
        gModelLoadedGobj = ((SfMoGobj **)gGobjArray)[id];
        player->info_08->model_10 = gModelLoadedGobj->info_08->model_10;
        break;
    case 4:
        gobj = ((SfMoGobj **)gGobjArray)[id];
        gobj->info_08->model_10 = player->info_08->model_10;
        gModelLoadedGobj = gobj;
        player->info_08->flags_08 |= 8;
        if (anim) {
            ((uint8_t *)anim)[8] |= 8;
        }
        break;
    case 5:
        if (gModelLoadedGobj) {
            gModelLoadedGobj->flags_27 |= 2;
            NPCDeactivateImmediate(gModelLoadedGobj->id_02);
            gModelLoadedGobj = 0;
            player->info_08->flags_08 &= ~8;
            if (anim) {
                ((uint8_t *)anim)[8] &= ~8;
            }
        }
        break;
    case 3:
        found = 0;
        info = ((SfMoGobj **)gGobjArray)[id]->info_08;
        for (i = 0; i < 2; i++) {
            if (gModelLoaded[i] == id) {
                gModelLoaded[i] = -1;
                found = 1;
            }
        }
        if (found) {
            info->model_10->flags_28 |= 0x800000;
            for (i = 0; i < gLevelGameObjCount; i++) {
                gobj = ((SfMoGobj **)gGobjArray)[i];
                if (gobj && gobj->info_08 && gobj->info_08->model_10
                    && (gobj->info_08->model_10->flags_28 & 0x800000) && gobj->info_08->active_00) {
                    NPCDeactivateImmediate(gobj->id_02);
                }
            }
        }
        break;
    case 1:
    case 2:
        hog = 0;
        {
            int32_t model = gameObjectsInfo_far[id].model_00;

            name = gameObjectsModelInfo_far[model].name_04;
            sprintf(path, "\\%s\\NPC.HOG;1", gLevelNames[gSysInfo[0]], model);
        }
        OpenHogForStreaming(path, gModelStreamHeader);
        gStreamingModelGobjID = id;
        gStreamingModelName = name;
        name[strlen(name) - 4] = 0;
        strcat(name, gModelHogExt);
        for (slot = 0; slot < 2; slot++) {
            if (gModelLoaded[slot] == -1) {
                hog = gModelHogs[slot];
                gModelLoaded[slot] = id;
                gStreamingModelSlot = slot;
                break;
            }
            if (gModelLoaded[slot] == id) {
                return;
            }
        }
        if (hog) {
            gStreamingHog = hog;
            StreamHogBlock(name, (SfAddress)hog, 0x4000, 0xCD00CD00, (SfAddress)ssModelOpCallback);
            if (op == 1) {
                StreamSynchronous();
            }
        }
        break;
    }
}
/* SF3 unit: ss_cheat_enable | ssCheatEnable */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_misc_commands.c, SF2 retail 0x800B02F8); names from the SF2 SYPHON.MAP. */

void ssCheatEnable(uint32_t cheat)
{
    extern uint32_t gCheatInfo;
    gCheatInfo |= 1 << cheat;
}

/* SF3 unit: script_xa_is_done | ssXAIsDone */
#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP ssXAIsDone (8 bytes, same position before ssXAIsPlaying). */
uint32_t ssXAIsDone(void)
{
    return 0;
}
/* SF3 unit: script_xa_is_playing | ssXAIsPlaying */
#include "sf3/recovered.h"

int32_t SysXAGetQuipID(void);

uint32_t ssXAIsPlaying(uint16_t id)
{
    return SysXAGetQuipID() == id;
}

/* SF3 unit: script_npc_is_enabled | ssNpcIsEnabled */
#include "sf3/script.h"

uint32_t ssNpcIsEnabled(int16_t index)
{
    return ((*(uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u) >> 1) ^ 1) & 1;
}

/* SF3 unit: script_npc_is_alive | ssNpcIsAlive */
#include "sf3/script.h"

uint32_t ssNpcIsAlive(int16_t index)
{
    return SS_GOBJ_HITPOINTS(index) > 0;
}

/* SF3 unit: script_var_is_equal | ssVarIsEqual */
#include "sf3/script.h"

uint32_t ssVarIsEqual(uint32_t var, uint32_t value)
{
    return ssVarGet(var) == value;
}

/* SF3 unit: script_timer_is_equal | ssTimerIsEqual */
#include "sf3/script.h"

uint32_t ssTimerIsEqual(uint16_t timer, int32_t value)
{
    return ssCurrentScript->timers_10[timer] == value;
}

/* SF3 unit: script_objective_is_completed | ssObjectiveIsCompleted */
#include "sf3/script.h"

/* gObjectives is the SF2 prototype SYPHON.MAP counterpart name; the word
 * names are authored guesses. */
typedef struct SfObjectiveWords {
    uint32_t word_00;
    uint32_t completed_04;
    uint32_t failed_08;
    uint32_t enabled_0c;
    uint32_t word_10[3];
    uint32_t parameter_failed_1c;
} SfObjectiveWords;

extern SfObjectiveWords *gObjectives;
uint8_t ssObjectiveIsCompleted(uint32_t objective)
{
    return gObjectives != NULL ? gObjectives->completed_04 & (1 << objective) : 0;
}

/* SF3 unit: script_objective_is_enabled | ssObjectiveIsEnabled */
#include "sf3/recovered.h"

/* gObjectives is the SF2 prototype SYPHON.MAP name of the counterpart global.
 * Field names are authored guesses. */
typedef struct SfObjectiveState {
    uint32_t word_00;
    uint32_t complete_04;
    uint32_t word_08;
    uint32_t enabled_0c;
} SfObjectiveState;

extern SfObjectiveState *gObjectives;

/* Helper name is a guess; the retail code is consistent with an inline. */
static inline uint32_t iObjectiveIsIncomplete(SfObjectiveState *state, uint32_t mask)
{
    return (state->complete_04 & mask) == 0;
}

uint32_t ssObjectiveIsEnabled(uint32_t objective)
{
    SfObjectiveState *state = gObjectives;
    uint32_t result = 0;
    uint32_t mask;

    if (state != NULL && (state->enabled_0c & (mask = 1u << objective))) {
        result = iObjectiveIsIncomplete(state, mask);
    }
    return result;
}

/* SF3 unit: script_var_is_zero | ssVarIsZero */
#include "sf3/script.h"

uint32_t ssVarIsZero(uint32_t var)
{
    return ssVarGet(var) == 0;
}

/* SF3 unit: script_generator_is_empty | ssGeneratorIsEmpty */
#include "sf3/script.h"

uint32_t NPCGetGeneratorNumRemaining(uint32_t index);

uint32_t ssGeneratorIsEmpty(uint16_t generator)
{
    return NPCGetGeneratorNumRemaining(generator) == 0;
}

/* SF3 unit: script_generator_is_inactive | ssGeneratorIsInactive */
#include "sf3/script.h"

uint32_t NPCGetGeneratorNumAlive(uint32_t index);

uint32_t ssGeneratorIsInactive(uint16_t generator)
{
    return NPCGetGeneratorNumAlive(generator) == 0;
}

/* SF3 unit: script_generator_is_dead | ssGeneratorIsDead */
#include "sf3/script.h"

uint32_t NPCGetGeneratorNumRemaining(uint32_t index);
uint32_t NPCGetGeneratorNumAlive(uint32_t index);

uint32_t ssGeneratorIsDead(uint16_t generator)
{
    uint32_t dead = 0;

    if (NPCGetGeneratorNumRemaining(generator) == 0) {
        dead = NPCGetGeneratorNumAlive(generator) == 0;
    }
    return dead;
}

/* SF3 unit: script_var_is_greater | ssVarIsGreaterThan */
#include "sf3/script.h"

uint32_t ssVarIsGreaterThan(uint32_t var, uint32_t value)
{
    return ssVarGet(var) > value;
}

/* SF3 unit: script_var_is_less | ssVarIsLessThan */
#include "sf3/script.h"

uint32_t ssVarIsLessThan(uint32_t var, uint32_t value)
{
    return ssVarGet(var) < value;
}

/* SF3 unit: script_gabe_is_near | ssGabeIsNear */
#include "sf3/script.h"

uint32_t ssDistGobjToGobj(int16_t first, int16_t second);

uint32_t ssGabeIsNear(int16_t gobj, uint32_t distance)
{
    return ssDistGobjToGobj(*(int16_t *)(uintptr_t)(gPlayerInfo + 2u), gobj) <= distance << 5;
}

/* SF3 unit: script_objective_is_failed | ssObjectiveIsFailed */
#include "sf3/script.h"

/* gObjectives is the SF2 prototype SYPHON.MAP counterpart name; the word
 * names are authored guesses. */
typedef struct SfObjectiveWords {
    uint32_t word_00;
    uint32_t completed_04;
    uint32_t failed_08;
    uint32_t enabled_0c;
    uint32_t word_10[3];
    uint32_t parameter_failed_1c;
} SfObjectiveWords;

extern SfObjectiveWords *gObjectives;
uint8_t ssObjectiveIsFailed(uint32_t objective)
{
    return gObjectives != NULL ? gObjectives->failed_08 & (1 << objective) : 0;
}

/* SF3 unit: script_parameter_is_failed | ssParameterIsFailed */
#include "sf3/script.h"

/* gObjectives is the SF2 prototype SYPHON.MAP counterpart name; the word
 * names are authored guesses. */
typedef struct SfObjectiveWords {
    uint32_t word_00;
    uint32_t completed_04;
    uint32_t failed_08;
    uint32_t enabled_0c;
    uint32_t word_10[3];
    uint32_t parameter_failed_1c;
} SfObjectiveWords;

extern SfObjectiveWords *gObjectives;
uint8_t ssParameterIsFailed(uint32_t parameter)
{
    return gObjectives != NULL ? gObjectives->parameter_failed_1c & (1 << parameter) : 0;
}

/* SF3 unit: script_npc_is_incapacitated | ssNpcIsIncapacitated */
#include "sf3/script.h"

uint32_t ssNpcIsIncapacitated(int16_t index)
{
    return SS_GOBJ_HITPOINTS(index) == -2;
}

/* SF3 unit: script_var_is_nonzero | ssVarIsNonZero */
#include "sf3/script.h"

uint32_t ssVarIsNonZero(uint32_t var)
{
    return ssVarGet(var) != 0;
}

/* SF3 unit: script_box_is_in_use | ssBoxIsInUse */
#include "sf3/script.h"

uint32_t ssBoxIsInUse(uint16_t box)
{
    return iBitArrayTest(box, *(uint32_t **)(uintptr_t)(*(SfAddress *)(uintptr_t)(gPlayerInfo + 0x20u) + 0x578u));
}

/* SF3 unit: script_npc_is_dead | ssNpcIsDead */
#include "sf3/script.h"

uint32_t ssNpcIsDead(int16_t index)
{
    return SS_GOBJ_HITPOINTS(index) < 1;
}

/* SF3 unit: script_npc_target_is_los | ssNpcTargetIsLOS */
#include "sf3/script.h"

uint32_t ssNpcTargetIsLOS(int16_t index)
{
    return (*(uint32_t *)(uintptr_t)SS_GOBJ_FIELD(index, 0x14u) >> 17) & 1;
}

/* SF3 unit: script_prob_is_pct | ssProbIsPct */
#include "sf3/script.h"

int32_t rand(void);

uint32_t ssProbIsPct(uint16_t percent)
{
    return rand() % 100 <= percent;
}

/* SF3 unit: script_npc_is_active | ssNpcIsActive */
#include "sf3/script.h"

uint32_t ssNpcIsActive(int16_t index)
{
    return *(uint32_t *)(uintptr_t)SS_GOBJ_FIELD(index, 8u) != 0;
}

/* SF3 unit: script_gabe_is_running | ssGabeIsRunning */
#include "sf3/script.h"

uint32_t ssGabeIsRunning(uint32_t first, uint32_t second)
{
    return iBitArrayTest(3, *(uint32_t **)(uintptr_t)(gPlayerInfo + 0x10u));
}

/* SF3 unit: script_gabe_is_crouching | ssGabeIsCrouching */
#include "sf3/script.h"

uint32_t ssGabeIsCrouching(uint32_t first, uint32_t second)
{
    return iBitArrayTest(20, *(uint32_t **)(uintptr_t)(gPlayerInfo + 0x10u));
}

/* SF3 unit: script_gabe_is_walking | ssGabeIsWalking */
#include "sf3/script.h"

uint8_t ssGabeIsRunning(uint32_t first, uint32_t second);
uint8_t ssGabeIsCrouching(uint32_t first, uint32_t second);

uint32_t ssGabeIsWalking(void)
{
    return ssGabeIsRunning(0, 0) && ssGabeIsCrouching(0, 0);
}

/* SF3 unit: script_gabe_is_climbing | ssGabeIsClimbing */
#include "sf3/script.h"

/* SF2 prototype SYPHON.MAP ssGabeIsClimbing (masked-relocation match). The tagged bit-array test is written as the
 * statement-expression macro (README technique 1) so the bits pointer is copied before the index is formed. */

uint32_t ssGabeIsClimbing(void)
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
    uint8_t *state = *(uint8_t **)(uintptr_t)(gPlayerInfo + 0x10u);

    return state[0xc] == 8 || BIT_ARRAY_TEST(state, 13);
}
/* SF3 unit: script_identity_equal | ssDATAIsEqual ssTHISIsEqual */
#include "sf3/recovered.h"

uint32_t ssDATAIsEqual(uint16_t value)
{
    return sf3_script_data_word == value;
}

uint32_t ssTHISIsEqual(uint16_t value)
{
    return sf3_script_this_word == value;
}

/* SF3 unit: script_hard | ssHARD */
#include "sf3/recovered.h"

/* gDifficultyHard is the SF2 prototype SYPHON.MAP counterpart name. */
extern uint8_t gDifficultyHard;

uint8_t ssHARD(void)
{
    return gDifficultyHard;
}

/* SF3 unit: script_npc_is_down | ssNpcIsDown */
#include "sf3/script.h"

uint32_t ssNpcIsDown(int16_t index)
{
    int16_t hitpoints = SS_GOBJ_HITPOINTS(index);

    return hitpoints <= 0 || hitpoints == -2;
}

/* SF3 unit: script_model_is_loaded | ssModelIsLoaded */
#include "sf3/script.h"

uint32_t ssModelIsLoaded(int16_t index)
{
    SfAddress model = *(SfAddress *)(uintptr_t)(SS_GOBJ_FIELD(index, 8u) + 0x10u);

    return ((*(uint32_t *)(uintptr_t)(model + 0x28u) >> 23) ^ 1) & 1;
}

/* SF3 unit: script_weapon_is_equal | ssWeaponIsEqual */
#include "sf3/script.h"

uint32_t ssWeaponIsEqual(uint32_t var, uint32_t value)
{
    return ssVarGet(var) == value;
}

/* SF3 unit: script_gabe_is_mode10 | ssGabeIsActionMode10 */
#include "sf3/main_names.h"
#include "sf3/script.h"

/* Player state 10 is the falling state tested by the script. */
uint32_t ssGabeIsFalling(void)
{
    return *(uint8_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gPlayerInfo + 0x10u) + 0xcu) == 10;
}

/* SF3 unit: script_gabe_add_ammo | ssGabeAddAmmo */
#include "sf3/script.h"

/* 36-byte weapon records; the SF2 prototype counterpart reads the same
 * per-pickup byte from gWeaponInfo. The table name here is a guess. */
typedef struct SfWeaponAmmoView36 {
    uint8_t pickup_ammo_00;
    uint8_t pickup_ammo_alt_01;
    uint8_t pad_02[34];
} SfWeaponAmmoView36;

extern SfWeaponAmmoView36 gWeaponPickupAmmo[];

void WeaponAdd();
void ssGabeAddAmmo(weapon, clips) uint16_t weapon; int32_t clips;
{
    int32_t rounds;
    if (gWeaponPickupAmmo[(uint16_t)weapon].pickup_ammo_00) {
        rounds = clips * gWeaponPickupAmmo[(uint16_t)weapon].pickup_ammo_00;
    } else {
        rounds = clips * gWeaponPickupAmmo[(uint16_t)weapon].pickup_ammo_alt_01;
    }
    WeaponAdd(gPlayerInfo, weapon, rounds);
}

