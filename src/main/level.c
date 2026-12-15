/* SF3 unit: level_object_matrix | LevelGetGameObjectMatrix */
#include "sf3/recovered.h"

typedef struct SfLevelMatrixRecord76 {
    uint32_t definition;
    SfMatrixView32 matrix;
    uint8_t rest[40];
} SfLevelMatrixRecord76;

int32_t LevelGetGameObjectMatrix(int32_t index, SfMatrixView32 *output)
{
    int32_t result;
    if (index >= gLevelGameObjCount || index < 0)
        return 0;
    else {
        result = 1;
        *output = ((const SfLevelMatrixRecord76 *)gameObjectsInfo)[index].matrix;
    }
    return result;
}

/* SF3 unit: level_get_game_object_start_position | LevelGetGameObjectStartPosition */
#include "sf3/recovered.h"

/* gLevelGameObjCount is the SF2 prototype SYPHON.MAP name; game object
 * records are 76 bytes with the start position words at +0x18 (authored).
 * Here both globals are GP-relative. */
extern int32_t gLevelGameObjCount;
extern uint8_t *gameObjectsInfoNear;

int32_t LevelGetGameObjectStartPosition(int32_t index, int32_t *position)
{
    int32_t *start;
    if (index >= gLevelGameObjCount || index < 0)
        return 0;
    start = (int32_t *)((uint32_t)(index * 76) + (uint32_t)gameObjectsInfoNear + 0x18);
    position[0] = start[0];
    position[1] = start[1];
    position[2] = start[2];
    return 1;
}
/* SF3 unit: level_get_path_info | LevelGetPathInfo */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_level_get_path_info.c; names from the SF2 SYPHON.MAP. */

int LevelGetPathInfo(int id, int *type, int *path)
{
    extern int gLevelGameObjCount;
    if (id >= gLevelGameObjCount || id < 0)
        return 0;
    *path = *(int *)(gameObjectsInfo + id * 76 + 0x2c);
    *type = *(short *)(gameObjectsInfo + id * 76 + 0x28);
    return 1;
}

/* SF3 unit: level_load_hmd | LevelLoadHMD */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_level_load_hmd.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void LevelLoadHMD(int *names, int *blocks, int level)
{
    extern int gHanHogFile;
    extern int gHanLvlHogFile;
    extern void EGSHogGetBlockByName(int, int, int *);
    int hog;
    int i;
    if (level == 0)
        hog = gHanHogFile;
    else
        hog = gHanLvlHogFile;
    for (i = 0; names[i]; i++)
        EGSHogGetBlockByName(hog, names[i], &blocks[level + i]);
}

/* SF3 unit: level_get_model | LevelGetModel */
#include "sf3/recovered.h"

extern SfAddress sf3_level_permanent_hog_word;
uint32_t sf3_level_model_lookup_call_view(SfAddress header, uint32_t value,
                                         uint32_t *output);

uint32_t LevelGetModel(uint32_t value, uint32_t *output)
{
    uint32_t result =
        sf3_level_model_lookup_call_view(sf3_level_permanent_hog_word, value,
                                        output);

    if (result)
        *output = 0;
    return result;
}

/* SF3 unit: level_game_object_is_invisible_class | LevelGameObjectIsInvisibleClass */
#include "sf3/recovered.h"

int LevelGameObjectIsInvisibleClass(int16_t id)
{
    extern uint8_t *gameObjectsInfo;

    switch (gameObjectsInfo[id * 76 + 42]) {
    case 6: case 7: case 23: case 30: case 34: case 61: case 68: case 69:
    case 74: case 75: case 80: case 81: case 91: case 127:
        return 1;
    default:
        return 0;
    }
}

/* SF3 unit: level_setup_lights | LevelSetupLights */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_level_setup_lights.c; names from the SF2 SYPHON.MAP. */

/* SF3 player records are 0x594 bytes with the display at +0xf8. */
void LevelSetupLights(void)
{
    extern struct { char pad[0xf8]; uint8_t **display; char pad2[0x498]; } gPlayerInfo[];
    extern uint8_t *gLevData;
    if (*gLevData) {
        EGSDisplayFogOn(*gPlayerInfo[0].display);
        if (gMultiPlayerFlag)
            EGSDisplayFogOn(*gPlayerInfo[1].display);
        EGSDisplaySetFogColor(*gPlayerInfo[0].display, gLevData + 4);
        if (gMultiPlayerFlag)
            EGSDisplaySetFogColor(*gPlayerInfo[1].display, gLevData + 4);
    }
}

/* SF3 unit: level_mission_center_msg | LevelMissionCenterMsg */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_level_mission_center_msg.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int LevelMissionCenterMsg(int text, int arg, unsigned char noshow)
{
    extern int TextAddString(int, int, int, int);
    extern void TextShowStringNow(int);
    extern void TextSetStringIntensity(int, int, int, int);
    extern void TextStringMakeNoise(int, int);
    int window;
    int string;
    window = TextAddWindow(-140, -6, 280, 25);
    TextSetWindowJustification(window, 0);
    string = TextAddString(window, text, arg, 0);
    if (!noshow)
        TextShowStringNow(string);
    TextSetStringIntensity(string, 255, 255, 255);
    TextStringMakeNoise(string, 1);
    return string;
}

/* SF3 unit: level_do_eol | LevelDoEOL */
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
/* SF3 unit: level_empty_stub | sf3_level_restart_fourth_call_view */
/* sf3_level_restart_fourth_call_view: name is a GUESS kept from the linker symbol other SF3 entries use
 * (empty routine with a 16-byte frame between LevelMissionCenterMsg and LevelDoRestart). */
void sf3_level_restart_fourth_call_view(void)
{
    int unused[4];
}


/* SF3 unit: level_restart | LevelDoRestart */
#include "sf3/recovered.h"

void sf3_level_restart_first_call_view(void);
void sf3_level_restart_second_call_view(void);
void sf3_level_restart_fourth_call_view(uint32_t value);

void LevelDoRestart(void)
{
    sf3_level_restart_first_call_view();
    sf3_level_restart_second_call_view();
    InterfaceForceOff(0, 0);
    sf3_level_restart_fourth_call_view(0);
    SysHalt(3);
}

/* SF3 unit: i_level_game_over_fade | iLevelGameOverFade */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_level_game_over_fade.c with SF3 field offsets/constants (11->12); names from the SF2 SYPHON.MAP. */

void iLevelGameOverFade(void)
{
    extern unsigned char mGameOverFadeFlag;
    if (!mGameOverFadeFlag) {
        mGameOverFadeFlag = 1;
        InterfaceSetMode(0, 0);
        InterfaceSetMode(0, 12);
        InterfaceSetDoneCallback(0, (SfAddress)LevelDoRestart);
    }
}

/* SF3 unit: level_game_over_msg | LevelGameOverMsg */
/* LevelGameOverMsg: name by position from the SF2 prototype SYPHON.MAP; mGameOverMsgFlag and gLevelGameOverText are GUESSED names. */
#include <stdint.h>
extern uint8_t gMultiPlayerFlag[];
extern uint8_t mGameOverMsgFlag;
extern uint8_t mMissionFailedMsgFlag;
extern uint8_t gMissionFailed[];
extern char *gLevelGameOverText[];
extern int strlen(const char *);
extern void LevelMissionCenterMsg(char *text, int width, int flag);

void LevelGameOverMsg(void)
{
    char **text;
    if (gMultiPlayerFlag[0]) return;
    if (mGameOverMsgFlag) return;
    gMissionFailed[0] = 1;
    mGameOverMsgFlag = 1;
    if (mMissionFailedMsgFlag) return;
    text = gLevelGameOverText;
    LevelMissionCenterMsg(*text, strlen(*text) * 2 + 84, 0);
}


/* SF3 unit: level_game_over | LevelGameOver */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_level_game_over.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void LevelGameOver(void)
{
    extern unsigned char mMissionFailedMsgFlag;
    extern void iLevelGameOverFade(int);
    if (!mMissionFailedMsgFlag)
        iLevelGameOverFade(0);
}

/* SF3 unit: i_level_mission_failed_fade | iLevelMissionFailedFade */
#include "sf3/recovered.h"
/* Adapted from SF2 src/recovered/sf2_i_level_mission_failed_fade.c (SF3 field offset 0xf4); names from the SF2 SYPHON.MAP. */

void iLevelMissionFailedFade(int arg)
{
    extern char *gPlayerInfo;
    extern void iLevelGameOverFade(int);
    *(*(char **)(*(char **)(gPlayerInfo + 0x20) + 0xf4) + 0x15) = 1;
    iLevelGameOverFade(arg);
}

/* SF3 unit: level_mission_failed | LevelMissionFailed */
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
/* SF3 unit: level_timer_parameter | LevelTimerSetParameterAndDeath */
#include "sf3/recovered.h"

extern SfAddress sf3_level_timer_target_word;

void LevelTimerSetParameterAndDeath(uint32_t parameter, uint32_t death)
{
    ((uint8_t *)(uintptr_t)sf3_level_timer_target_word)[45] = parameter;
    ((uint8_t *)(uintptr_t)sf3_level_timer_target_word)[18] = death;
}

/* SF3 unit: level_timer_end_callback | LevelTimerEndCallback */
#include <stdint.h>

extern uint8_t *gPlayerInfo[];
extern uint8_t *gLevData2;
extern void LevelMissionFailed(int16_t objective, int32_t a, uint8_t secondary);
extern void DamageGOBJDestroy(uint8_t *target, uint8_t *source, int16_t cause);

static inline void failTimedObjective(int16_t objective)
{
    if ((uint8_t)objective != 0xff)
        LevelMissionFailed(objective, -1, 0);
}

void LevelTimerEndCallback(void)
{
    uint8_t *player = gPlayerInfo[0];
    uint8_t *healthState = *(uint8_t **)(player + 24);

    if (*(int16_t *)(healthState + 8) > 0) {
        failTimedObjective(gLevData2[45]);
        if (gLevData2[18])
            DamageGOBJDestroy(player, player, gLevData2[18]);
    }
}

/* SF3 unit: level_mission_status_msg | LevelMissionStatusMsg */
#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP (mNextTick... is a level-module
 * variable, GP-relative in retail). Retail reaches gExeTick with lui at each
 * use: built with cc1 -G16 (compiler_extra_flags) and gExeTick declared as a
 * 12-byte view, so cc1 keeps it as a small-data macro access (no address CSE)
 * while the assembler (G8) expands it with lui. */
extern unsigned int gExeTick[3];
extern unsigned int mNextTickAllowMsgIncompleteObjectives;
extern int strlen(const char *text);
extern void SetNextTickAllowMsgLongText(unsigned int tick);
extern int InterfaceMessage(char *iface, char *text, int width);

void LevelMissionStatusMsg(char *text)
{
    if (gExeTick[0] > mNextTickAllowMsgIncompleteObjectives) {
        int width = strlen(text) * 2 + 24;
        SetNextTickAllowMsgLongText(mNextTickAllowMsgIncompleteObjectives = gExeTick[0] + width + 16);
        InterfaceMessage(0, text, width);
    }
}
/* SF3 unit: level_objectives_are_complete | iLevelObjectivesAreComplete */
#include <stdint.h>
#include <stddef.h>

/* mLevelObjectives and gObjectives are SF2 prototype SYPHON.MAP names.
 * Authored views: mLevelObjectives starts with the objective count and keeps
 * one pending byte per objective at +0x96; gObjectives (GP-relative) points
 * at a record whose +4 word masks completed objectives. An unused local
 * reproduces the retail 8-byte frame. */
typedef struct SfLevelObjectives {
    int count;
    unsigned char unknown_04[0x92];
    unsigned char pending[32];
} SfLevelObjectives;

extern SfLevelObjectives mLevelObjectives;
extern unsigned int *gObjectives;

int iLevelObjectivesAreComplete(void)
{
    int unused[1];
    int count = mLevelObjectives.count;
    int i;
    for (i = 0; i < count; i++) {
        unsigned int *objectives = gObjectives;
        if (objectives && (objectives[1] & (1 << i)))
            continue;
        if (mLevelObjectives.pending[i])
            return 0;
    }
    return 1;
}
/* SF3 unit: level_objectives_incomplete | LevelObjectivesIncomplete */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_level_objectives_incomplete.c; names from the SF2 SYPHON.MAP. */

void LevelObjectivesIncomplete(void)
{
    extern unsigned char gMissionFailed;
    extern int gStringTable[];
    extern void StringMissionFailedMsg(void);
    extern void LevelMissionStatusMsg(int);
    if (gMissionFailed)
        StringMissionFailedMsg();
    else
        LevelMissionStatusMsg(gStringTable[4]);
}

/* SF3 unit: level_checkpoint_msg | LevelCheckpointMsg */
/* LevelCheckpointMsg: name from SF3 linker symbols (engine naming); the message global name is a GUESS. */
extern char *gLevelCheckpointText[];
extern int strlen(const char *);
extern void LevelMissionCenterMsg(char *text, int width, int flag);

void LevelCheckpointMsg(void)
{
    char **text = gLevelCheckpointText;
    LevelMissionCenterMsg(*text, strlen(*text) * 2 + 24, 1);
}


/* SF3 unit: level_objective_fail | LevelObjectiveFail */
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


/* SF3 unit: level_check_objectives | LevelCheckObjectives */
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

/* SF3 unit: level_check_parameters_for_death | LevelCheckParametersForDeath */
#include "sf3/recovered.h"

void LevelCheckParametersForDeath(int16_t *gobj, int32_t type, uint8_t param)
{
    typedef struct {
        uint8_t unknown_00[0x18];
        int32_t count;
        uint8_t unknown_1c[0xb4];
        int16_t type[6];
        int16_t refID[6];
        uint8_t param[6];
    } SfLevelObjectives;
    extern uint8_t gMissionFailedFar[] __asm__("gMissionFailed");
    extern int16_t gSneakFailObjIDFar[] __asm__("gSneakFailObjID");
    extern SfLevelObjectives mLevelObjectives;
    extern uint8_t *gObjectives;
    extern uint8_t gLevelAlerted;
    extern void LevelMissionFailed(int16_t objective, int32_t a, uint8_t secondary);
    int32_t refID;
    int32_t i;
    int32_t count;

    if (gMissionFailedFar[0])
        return;
    refID = *(int16_t *)(gameObjectsInfo + gobj[1] * 76 + 74);
    count = mLevelObjectives.count;
    for (i = 0; i < count; i++) {
        if (gObjectives != 0 && (*(uint32_t *)(gObjectives + 32) & (1 << i)) && mLevelObjectives.type[i] == type &&
            (mLevelObjectives.refID[i] == refID || mLevelObjectives.refID[i] == -1) &&
            (mLevelObjectives.param[i] == 0 || mLevelObjectives.param[i] == param)) {
            if (!gLevelAlerted && gSneakFailObjIDFar[0] != -1 &&
                *(int16_t *)(gameObjectsInfo + gSneakFailObjIDFar[0] * 76 + 74) == i) {
                SysPostMessage(18, 5, gSneakFailObjIDFar[0], gSneakFailObjIDFar[0], 0, 0, 0, 0);
            } else {
                LevelMissionFailed(i, -1, 0);
            }
            return;
        }
    }
}
/* SF3 unit: i_level_adding_objective_msg_delayed | iLevelAddingObjectiveMsgDelayed */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_level_adding_objective_msg_delayed.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iLevelAddingObjectiveMsgDelayed(uint32_t unused)
{
    extern int gStringTable[];
    extern int InterfaceMessage(int, int, int);
    extern void TextStringMakeNoise(int, int);
    extern unsigned char gAddingObjectiveViaQuip;
    int id = InterfaceMessage(0, gStringTable[3], 0);
    if (id != -1)
        TextStringMakeNoise(id, 1);
    gAddingObjectiveViaQuip = 0;
}

/* SF3 unit: level_objective_xa | iLevelAddingObjectiveMsgDelayedByXA */
#include "sf3/recovered.h"

extern uint8_t sf3_level_objective_delay_byte;
void sf3_level_contact_queue_view(SfAddress entry, uint32_t second,
                                  uint32_t third);
void sf3_level_objective_delay_call_view(uint32_t value);

void iLevelAddingObjectiveMsgDelayedByXA(void)
{
    if (sf3_level_objective_delay_byte) {
        sf3_level_contact_queue_view(
            (SfAddress)(uintptr_t)iLevelAddingObjectiveMsgDelayedByXA, 1, 0);
    } else {
        sf3_level_objective_delay_call_view(0);
    }
}

/* SF3 unit: level_contact_radio | LevelRemoveContactMeiXingMsgForRadio */
#include "sf3/recovered.h"

extern uint8_t sf3_level_contact_message_byte;
extern uint8_t sf3_level_contact_delayed_entry[];
void sf3_level_replace_contact_message_view(uint32_t value);
void sf3_level_contact_queue_view(SfAddress entry, uint32_t second,
                                  uint32_t third);

void LevelRemoveContactMeiXingMsgForRadio(void)
{
    sf3_level_replace_contact_message_view(0);
    if (sf3_level_contact_message_byte) {
        sf3_level_contact_message_byte = 0;
        sf3_level_contact_queue_view(
            (SfAddress)(uintptr_t)sf3_level_contact_delayed_entry, 40, 0);
    }
}

/* SF3 unit: level_remove_contact_mei_xing_msg_for_adding_objective_msg | LevelRemoveContactMeiXingMsgForAddingObjectiveMsg */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_level_remove_contact_mei_xing_msg_for_adding_objective_msg.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(void)
{
    extern unsigned char gAddingObjectiveViaQuip;
    extern int gStringTable[];
    extern void StringReplaceContactMeiXingMsg(int);
    if (gAddingObjectiveViaQuip) {
        gAddingObjectiveViaQuip = 0;
        StringReplaceContactMeiXingMsg(gStringTable[3]);
    }
}

/* SF3 unit: level_objective_add | LevelObjectiveAdd */
#include "sf3/recovered.h"

/* LevelObjectiveAdd: SF2 SYPHON.MAP name by position (276 bytes in both games). Marks objective 'bit' as added
 * (three objective masks at +12/+16/+20) the first time it is set, and - at most once per exe tick - announces it:
 * drops a pending contact message, plays the given quip (-1: none) and, without a quip, queues the delayed
 * objective message (the XA variant while the player radio is busy). sf_* globals are guess names. */
void LevelObjectiveAdd(int32_t bit, int32_t quip)
{
    extern uint8_t *gObjectives;
    extern int32_t sf_level_objective_tick_801222BC;
    extern uint8_t sf_level_objective_msg_pending_80122314;
    extern int32_t gExeTick;
    extern uint8_t gPlayerRadioFlag;
    extern void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(int32_t a);
    extern int32_t ObjectDoQuip(int32_t quip);
    extern void iLevelAddingObjectiveMsgDelayed(uint32_t unused);
    extern void iLevelAddingObjectiveMsgDelayedByXA(void);
    uint8_t *obj = gObjectives;
    uint32_t mask;
    int32_t r;
    int16_t q;

    if (obj == 0)
        return;
    mask = 1 << bit;
    if (((uint32_t *)obj)[3] & mask)
        return;
    ((uint32_t *)obj)[3] |= mask;
    ((uint32_t *)obj)[4] |= mask;
    ((uint32_t *)obj)[5] |= mask;
    if (sf_level_objective_tick_801222BC == gExeTick)
        return;
    if (sf_level_objective_msg_pending_80122314)
        LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(0);
    sf_level_objective_msg_pending_80122314 = 0;
    q = quip;
    if (q != -1)
        r = ObjectDoQuip(q);
    else
        r = -1;
    if (r != -1) {
        sf_level_objective_msg_pending_80122314 = 1;
    } else if (gPlayerRadioFlag) {
        sf_level_objective_msg_pending_80122314 = 1;
        SysExeTickQueueTimer((SfAddress)iLevelAddingObjectiveMsgDelayedByXA, 1, 0);
    } else {
        SysExeTickQueueTimer((SfAddress)iLevelAddingObjectiveMsgDelayed, 1, 0);
    }
    sf_level_objective_tick_801222BC = gExeTick;
}
/* SF3 unit: level_get_menu_hog_header | LevelGetMenuHogHeader */
#include <stdint.h>

/* LevelGetMenuHogHeader: SF2 SYPHON.MAP name by position (LevelObjectiveAdd, LevelGetMenuHogHeader; 12 bytes in both
 * games). Returns the loaded menu HOG header; gLevelMenuHogHeader is a guessed name. */
extern void *gLevelMenuHogHeader; /* name is a guess */

void *LevelGetMenuHogHeader(void)
{
    return gLevelMenuHogHeader;
}
/* SF3 unit: level_get_menu_default | LevelGetMenuDefault */
/* LevelGetMenuDefault (name is a GUESS; SF3-only routine): returns the constant 704. It sits between
 * LevelGetMenuHogHeader and CameraActivate; earlier rounds gave it the LevelGetMenuHogHeader name by position, but the SF2
 * LevelGetMenuHogHeader (lw v0,gp; jr ra) is byte-identical to the SF3 routine just before it (0x8002F2EC). */
int LevelGetMenuDefault(void)
{
    return 704;
}

