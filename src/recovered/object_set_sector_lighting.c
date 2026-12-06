#include "sf3/recovered.h"

/* SF3 MAIN 0x800489D8 (428 bytes). ObjectSetSectorLighting: SF2 prototype SYPHON.MAP name (opcode-shape 1.000, 428 B);
 * SF1 retail counterpart 0x8002BDC0 (436 B, shape 0.778). Own SF3 reconstruction in the SF1 Claude match-main round-4
 * form (SF1 src/recovered/claude_main_r4.c, 2026-12-06): for the light sector of a terrain sector with a light array,
 * re-applies the light of every object of state 4 through gGobjArray: objects with flag bits 0x12 set are skipped
 * unless +0x27 bit 1 is set, plain bit-1 objects get bit 1 cleared, and each object's light reference (gameObjectsInfo
 * +0x30, skipped when -1) is re-lit with EGSDisplaySectorLight or, for animated light types 52..54 (gameObjectsInfo
 * +0x2A of the loop index), killed with EGSDisplayKillAnimatedLight. Returns 9. Field names are guesses. Whole
 * function rebuilds byte-exact. */

int32_t ObjectSetSectorLighting(int32_t sector)
{
    typedef struct SfSlDisplay {
        uint8_t pad00[32];
        int32_t lightSector;
    } SfSlDisplay;
    typedef struct SfSlModel {
        uint8_t pad00[16];
        SfSlDisplay *display;
    } SfSlModel;
    typedef struct SfSlSector {
        SfSlModel *model;
        uint8_t pad04[60];
    } SfSlSector;
    typedef struct SfSlObj {
        union {
            uint32_t word;
            struct {
                uint8_t flags0;
                uint8_t pad01;
                int16_t id;
            } s;
        } h;
        uint8_t pad04[34];
        uint8_t state;
        uint8_t flags27;
    } SfSlObj;
    typedef struct SfSlInfo {
        uint8_t pad00[42];
        uint8_t type;
        uint8_t pad2B[5];
        int32_t refId;
        uint8_t pad34[24];
    } SfSlInfo;
    extern int32_t gTerrSectorCount;
    extern uint8_t *gTerrSector;
    extern int32_t EGSDisplayGetSectorLightArray(int32_t sector);
    extern void EGSDisplaySectorLight(int32_t sector, int32_t light, int32_t on);
    extern void EGSDisplayKillAnimatedLight(int32_t sector, int32_t light);
    extern SfSlInfo *sfSlInfos __asm__("gameObjectsInfo");
    extern SfSlObj **sfSlGobjs __asm__("gGobjArray");
    SfSlSector *ts;
    int32_t lightSector;
    int32_t i;
    SfSlObj *gobj;
    uint32_t flags;
    int32_t type;
    int16_t ref;

    if (sector < gTerrSectorCount && sector >= 0) {
        ts = &((SfSlSector *)gTerrSector)[sector];
    } else {
        ts = 0;
    }
    lightSector = ts->model->display->lightSector;
    if (EGSDisplayGetSectorLightArray(lightSector)) {
        for (i = 0; i < gLevelGameObjCount; i++) {
            gobj = sfSlGobjs[i];
            if (gobj != 0 && gobj->state == 4) {
                flags = gobj->h.word & 0x12;
                if (flags == 0x12 && !(gobj->flags27 & 2)) {
                    continue;
                }
                if (flags == 2) {
                    gobj->h.s.flags0 &= ~2;
                }
                ref = sfSlInfos[gobj->h.s.id].refId;
                if (ref != -1) {
                    type = sfSlInfos[i].type;
                    if (type != 52 && type != 54 && type != 53) {
                        EGSDisplaySectorLight(lightSector, ref, 0);
                    } else {
                        EGSDisplayKillAnimatedLight(lightSector, ref);
                    }
                }
            }
        }
    }
    return 9;
}
