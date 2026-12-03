#include "sf3/recovered.h"

/* GameSysEOL: SF2 prototype SYPHON.MAP name; SF2 source (data agent) adapted to SF3: levels below
 * 18 advance, and on the last levels a CD build in single player first steps a 5-byte per-level
 * record (mission stage) before halting. Names of the SF3-only globals are guesses. */
typedef struct { uint8_t flag; uint8_t stages[4]; } LevelStageRecord; /* guessed layout, 5 bytes per level */
extern LevelStageRecord gLevelStageTable[]; /* guess: 0x8012D6DC */
extern int16_t gLevelStageIndex;       /* guess */
extern int16_t gLevelStage;            /* guess */
extern int16_t gLevelStageRestart;     /* guess */
extern uint8_t gEOLMultiPlayerDone;    /* guess */

void GameSysEOL(void)
{
    extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
    extern short gSysInfo[];
    extern int gPlayerHitpoints;
    extern int gPlayerArmor;
    extern int gCheatInfo;
    extern void SaveEOL(void);
    extern void GameSysLevelStop(void);
    short *info;
    EGSDeviceControllerVibrate(2, 0, 0, 0);
    EGSDeviceControllerVibrate(2, 4, 0, 0);
    TextInitialize(0);
    info = gSysInfo;
    if (info[0] < 18) {
        if (*(short *)(*(uint8_t **)(gPlayerInfo[0].gobj + 24) + 8) <= 0) {
            *(short *)(*(uint8_t **)(gPlayerInfo[0].gobj + 24) + 8) = gPlayerHitpoints;
            *(short *)(*(uint8_t **)(gPlayerInfo[0].gobj + 24) + 6) = gPlayerArmor;
        }
        SaveEOL();
        GameSysLevelStop();
        info[0]++;
        SysSaveScreen(1);
    } else {
        if (sf3_hog_store_cd_footer && !gMultiPlayerFlag) {
            uint8_t *base = gLevelStageTable[info[0]].stages;
            uint8_t *rec;
            int stage;
            rec = base + gLevelStageIndex;
            stage = gLevelStage;
            if (stage == *rec && stage < 5) {
                *rec = stage + 1;
                gLevelStage = stage + 1;
                gLevelStageRestart = 1;
            }
            GameSysLevelStop();
            SysHalt(5);
            return;
        }
        SaveEOL();
        GameSysLevelStop();
        SysHalt(5);
        if (!gMultiPlayerFlag)
            gCheatInfo |= 2;
        else
            gEOLMultiPlayerDone = 1;
    }
}
