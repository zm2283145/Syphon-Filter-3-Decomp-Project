#include <stdint.h>
#include <stddef.h>

/* LevelObjectiveFail: name as already used by the script objective operation (SF2 prototype
 * SYPHON.MAP). Marks an objective as failed while the player is alive and the mission is still
 * running: shows the objective message, sets the objective's failed bits (adding it to the enabled
 * sets first when needed), clears the linked parameter bit, centres the message for a time that
 * grows with its length and, unless the mission is over or the player is dying/in state 6, shows
 * the checkpoint message and creates a continue. Field names are guesses. */
typedef struct {
    uint32_t word_00;
    uint32_t failed_04;
    uint32_t word_08;
    uint32_t enabled_0c;
    uint32_t word_10;
    uint32_t word_14;
    uint32_t word_18;
    uint32_t word_1c;
    uint32_t parameters_20;
} SfObjectiveWords;

typedef struct {
    uint8_t pad0[40];
    int32_t parameter[24];
    uint8_t pad136[3];
    uint8_t parameterOn[24];
} SfLevelObjectivesA;

typedef struct {
    uint8_t pad0[12];
    uint8_t state;
} SfPlayerState;

typedef struct {
    uint8_t pad0[16];
    SfPlayerState *state;
    uint8_t pad20[4];
    uint8_t *health;
} SfPlayerGobj;

extern SfObjectiveWords *gObjectives;
extern void StringObjectiveMsg(char **msg, int objective, int a, int b);
extern int strlen(const char *s);
extern void SetNextTickAllowMsgLongText(int tick);
extern void LevelMissionCenterMsg(char *msg, int time, int flag);
extern void LevelCheckpointMsg(void);
extern void SaveCreateContinue(void);

void LevelObjectiveFail(int16_t objective)
{
    extern SfPlayerGobj *gPlayerGobj[] __asm__("gPlayerInfo");
    extern uint8_t gMissionFailedFar[] __asm__("gMissionFailed");
    extern int32_t gExeTickFar[] __asm__("gExeTick");
    extern SfLevelObjectivesA mLevelObjectives;
    char *msg;
    uint32_t bit;
    int time;
    int hp = *(int16_t *)(gPlayerGobj[0]->health + 8);

    msg = NULL;
    if (hp <= 0 || gMissionFailedFar[0])
        return;
    StringObjectiveMsg(&msg, objective, 1, 1);
    if (gObjectives == NULL)
        return;
    bit = 1 << objective;
    if ((gObjectives->failed_04 & bit) || !(gObjectives->word_14 & bit))
        return;
    if (!(gObjectives->enabled_0c & bit)) {
        gObjectives->enabled_0c |= bit;
        gObjectives->word_10 |= bit;
        gObjectives->word_14 |= bit;
    }
    gObjectives->failed_04 |= bit;
    if (mLevelObjectives.parameter[objective] != -1 && mLevelObjectives.parameterOn[objective] && gObjectives != NULL)
        gObjectives->parameters_20 &= ~(1 << mLevelObjectives.parameter[objective]);
    time = strlen(msg) * 2 + 24;
    SetNextTickAllowMsgLongText(gExeTickFar[0] + time + 16);
    LevelMissionCenterMsg(msg, time, 1);
    if (gMissionFailedFar[0])
        return;
    if (*(int16_t *)(gPlayerGobj[0]->health + 8) <= 0 || gPlayerGobj[0]->state->state == 6)
        return;
    LevelCheckpointMsg();
    SaveCreateContinue();
}

