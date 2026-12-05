/* LevelMissionFailed: ported from SF2 src/recovered/sf2_sweep_round6.c (sf_func_8002DA38, SF2 0x8002DA38, 668 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin; SF3 moves the objective message tables from words 0x26/0x38 to 0x29/0x3C. Name from SF2 SYPHON.MAP order (after iLevelMissionFailedFade, before LevelTimerSetParameterAndDeath) and the existing SF3 linker label. */
#include "sf2/recovered.h"

void LevelMissionFailed(int16_t obj, int32_t xa, uint8_t secondary) {
    extern int32_t *gObjectives;
    extern uint8_t mMissionFailedMsgFlag;
    extern uint32_t D_8011F580;
    extern uint8_t *players[] __asm__("gPlayerInfo");
    extern uint8_t failed[] __asm__("gMissionFailed");
    extern uint8_t failedW[] __asm__("gMissionFailed");
    extern uint32_t tick[] __asm__("gExeTick");
    extern void iLevelMissionFailedFade(void);
    extern void SysStopXA(void);
    extern void PlayerFailMission(void);
    extern void SysPlayXA(int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void StringObjectiveMsg(int32_t *, int32_t, int32_t, int32_t);
    extern int32_t LevelMissionCenterMsg(int32_t, int32_t, int32_t);
    extern void SysExeTickQueueTimer(void (*)(void), int32_t, int32_t);
    int32_t msg;
    int32_t i;
    int32_t mask;

    msg = 0;
    if (*(int16_t *)(*(uint8_t **)(players[0] + 0x18) + 8) <= 0) {
        return;
    }
    if (secondary == 0) {
        if (gObjectives != 0) {
            {
                int32_t b = gObjectives[7];
                int32_t m = 1 << obj;
                if (b & m) {
                    return;
                }
                gObjectives[7] = b | m;
            }
        }
        for (i = 0; i < gObjectives[0]; i++) {
            if (gObjectives[10 + i] == obj) {
                if (gObjectives != 0 && (mask = 1 << i, 1) && (gObjectives[3] & mask) && !(gObjectives[1] & mask)) {
                    gObjectives[2] |= mask;
                }
            }
        }
    } else if (gObjectives != 0) {
        {
            int32_t b = gObjectives[2];
            int32_t m = 1 << obj;
            if (b & m) {
                return;
            }
            gObjectives[2] = b | m;
        }
    }
    if (failed[0] == 0) {
        failedW[0] = 1;
    }
    if (mMissionFailedMsgFlag == 0) {
        mMissionFailedMsgFlag = 1;
    }
    if (xa != -1) {
        if (SysSoundIsXAPlaying() & 0xFF) {
            SysStopXA();
        }
        if (xa == -2) {
            PlayerFailMission();
        } else {
            SysPlayXA(xa, 0, 1, 0, 0x50);
        }
    }
    StringObjectiveMsg(&msg, obj, secondary, 0);
    if (tick[0] > D_8011F580) {
        LevelMissionCenterMsg(msg, 0x3C, 0);
        D_8011F580 = tick[0] + LevelMissionCenterMsg(secondary ? gObjectives[0x29 + obj] : gObjectives[0x3C + obj], 0x3C, 0) + 0x10;
        SetNextTickAllowMsgLongText(D_8011F580);
    }
    SysExeTickQueueTimer(iLevelMissionFailedFade, 0x3C, 0);
}