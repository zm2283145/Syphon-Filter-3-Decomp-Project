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