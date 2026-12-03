#include "sf3/recovered.h"

/* LevelDoEOL: SF2 prototype SYPHON.MAP name (SF3 0x8002E24C follows LevelMissionCenterMsg where SF2 has
 * LevelDoEOL). Ends the level when the objectives are complete (or when forced) and no end message is
 * already up: latches both message flags, resets the interface, saves the player's hit points and armour,
 * rumbles the pad, then either restarts (player dead: interface mode 12, LevelDoRestart as done callback)
 * or stops the music and pushes system state 11. Otherwise reports the objectives as incomplete.
 * Ported from SF2 main-a (struct-field form of the health reads). */
int LevelDoEOL(uint8_t force)
{
    extern uint8_t gMissionFailed;
    extern uint8_t mGameOverMsgFlag;
    extern uint8_t mMissionFailedMsgFlag;
    extern uint8_t *gPlayerInfo_v[] __asm__("gPlayerInfo");
    extern int32_t gPlayerHitpoints;
    extern int32_t gPlayerArmor;
    extern uint8_t iLevelObjectivesAreComplete(void);
    extern void LevelObjectivesIncomplete(void);
    struct health { short pad[3]; short armor; short hp; };
    struct gobj { uint8_t pad[24]; struct health *health; };

    if (((!gMissionFailed && iLevelObjectivesAreComplete()) || force) && !mGameOverMsgFlag && !mMissionFailedMsgFlag) {
        mMissionFailedMsgFlag = 1;
        mGameOverMsgFlag = 1;
        InterfaceSetMode(0, 0);
        gPlayerHitpoints = ((struct gobj *)gPlayerInfo_v[0])->health->hp;
        gPlayerArmor = ((struct gobj *)gPlayerInfo_v[0])->health->armor;
        EGSDeviceControllerVibrate(2, 0, 0, 0);
        EGSDeviceControllerVibrate(2, 4, 0, 0);
        (*(uint8_t **)(*(uint8_t **)(gPlayerInfo_v[0] + 32) + 244))[21] = 1;
        if (*(short *)(*(uint8_t **)(gPlayerInfo_v[0] + 24) + 8) <= 0) {
            InterfaceSetMode(0, 12);
            InterfaceSetDoneCallback(0, (SfAddress)LevelDoRestart);
        } else {
            SysStopAllSongs();
            SysStatePush(11);
        }
        return 1;
    }
    LevelObjectivesIncomplete();
    return 0;
}