/* LevelCheckObjectives: ported from SF2 src/recovered/sf2_sweep_round10.c (SF2 0x8002E0D4, 912 bytes; SF2 main 666d24b)
 * onto its normalized-shape SF3 0x8002EBC4 twin; SF3 grows the per-objective type,
 * game-object-type and destroyed arrays to 11 entries (type 0x54, gobjType 0x6A, destroyed 0x80), moves the
 * interact/total/count/checkpoint/no-fail/message slots to 0x108/0x110/0x118/0x14C/0x14E/0x150, and moves the
 * gObjectives count and string-argument words (+0x10 for 0x100/0x108, +0x2C for 0x124..0x14C). */
#include "sf2/recovered.h"

/* LevelCheckObjectives: Evaluates the level objectives each frame: destroyed and interacted object counts, completion messages, checkpoints and failure. */
void LevelCheckObjectives(uint8_t *gobj, int32_t kind, int32_t destroyed) {
    typedef struct {
        int32_t numObjectives;
        uint8_t pad04[0x20];
        int32_t numInteract;
        uint8_t pad28[0x2C];
        int16_t type[11];
        int16_t gobjType[11];
        uint8_t destroyed[11];
        uint8_t pad8B[0x7D];
        int32_t interactObj[2];
        int32_t total[2];
        int32_t count[2];
        uint8_t pad120[0x2C];
        uint8_t checkpoint[2];
        uint8_t noFail[2];
        char *msg[2];
    } SfLvl;
    typedef struct {
        uint8_t pad00[0x14];
        uint32_t active;
        uint8_t pad18[0xF8];
        int32_t a110[2];
        int32_t a118[2];
        uint8_t pad120[0x30];
        int32_t a150[2];
        int32_t a158[2];
        int32_t a160[2];
        int32_t a168[2];
        int32_t a170[2];
        char buf[2][256];
    } SfObj;
    typedef struct { uint8_t pad[0x4A]; int16_t type; } SfGoi;
    typedef struct { uint8_t pad[12]; uint8_t state; } SfPs;
    typedef struct { uint8_t pad[16]; SfPs *state; uint8_t pad2[4]; uint8_t *health; } SfPg;
    extern SfLvl mLevelObjectives;
    extern SfObj *gObjectives;
    extern char D_80127BA0[];
    extern uint8_t gMissionFailed[];
    extern SfPg *gPlayerInfo[];
    extern void StringObjectiveObjectsRemaining();
    extern void StringInteractObjectsRemaining();
    extern void LevelCheckpointMsg();
    extern void SaveCreateContinue();
    extern void LevelObjectiveFail();
#define L mLevelObjectives
    int32_t i;
    int32_t obj;
    int32_t gtype;
    int32_t n;

    gtype = ((SfGoi *)gameObjectsInfo)[*(int16_t *)(gobj + 2)].type;
    n = L.numInteract;
    for (i = 0; i < n; i++) {
        obj = L.interactObj[i];
        if (L.type[obj] == kind && (L.gobjType[obj] == gtype || L.gobjType[obj] == -1)
            && L.destroyed[obj] == (uint8_t)destroyed) {
            L.count[i]++;
            if (L.msg[i][0] != '.' || L.msg[i][1] != 0) {
                StringObjectiveObjectsRemaining(gObjectives->buf[i], gObjectives->a150[i], gObjectives->a158[i],
                    gObjectives->a160[i], gObjectives->a118[i], gObjectives->a110[i]);
            }
            if (L.count[i] < L.total[i]) {
                if (L.msg[i][0] != '.' || L.msg[i][1] != 0) {
                    StringInteractObjectsRemaining(D_80127BA0, gObjectives->a168[i], gObjectives->a170[i],
                        gObjectives->a110[i] - gObjectives->a118[i]);
                }
                if (L.checkpoint[i] && !L.noFail[i] && gObjectives && (gObjectives->active & (1 << obj))
                    && !gMissionFailed[0] && *(int16_t *)(gPlayerInfo[0]->health + 8) > 0
                    && gPlayerInfo[0]->state->state != 6) {
                    LevelCheckpointMsg();
                    SaveCreateContinue();
                }
            } else if (!L.noFail[i] && gObjectives && (gObjectives->active & (1 << obj))) {
                LevelObjectiveFail((int16_t)obj);
            }
            return;
        }
    }
    n = L.numObjectives;
    for (obj = 0; obj < n; obj++) {
        if (L.type[obj] == kind && (L.gobjType[obj] == gtype || L.gobjType[obj] == -1)
            && L.destroyed[obj] == (uint8_t)destroyed && gObjectives && (gObjectives->active & (1 << obj))) {
            LevelObjectiveFail((int16_t)obj);
            return;
        }
    }
#undef L
}
