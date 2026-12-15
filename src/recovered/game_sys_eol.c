#include "sf3/recovered.h"

#include "sf3/mp_game_info.h"

/* GameSysEOL, SF2 prototype SYPHON.MAP. TITLE2 +0x5CC4 selects level
 * 19 + arena and stores the model in gLevelStageIndex. MAIN forms its
 * byte address as 0x31 + level * 5 + model from the full record base.
 * For arenas 0..9 and models 0..4 this covers choices at +0x90..+0xC1.
 * Keep the earlier level 18 path in the enclosing record as well. */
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
            uint8_t *base = (uint8_t *)&gMpGameInfo + 0x31 + info[0] * 5;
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
