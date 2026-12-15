/* SF3 unit: main | main */
#include "sf3/mp_game_info.h"

/* main: SF2 prototype SYPHON.MAP name (port of the SF2 agent source sf2_main.c with the SF3
 * changes: sets ssScriptFlag2, the multiplayer record block is 196 bytes and its first option byte
 * starts at 0, and gLanguage (the byte SF2 used as gCurrentDisc) is reset to -1). gcc emits the SDK
 * __main call itself. AUTHORED names (no MAP symbol): sf_main_cheat_available_801223a4,
 * sf_main_default_player_name_80121b60, MainLoop (SF2 counterpart name of 0x80029FB8). */
extern char sf_main_default_player_name_80121b60[5] __attribute__((aligned(4)));
extern uint8_t ssScriptFlag2;
extern void EGSMiscMemset(uint32_t *dst, int value, int size);
extern int ResetCallback(void);
extern void EGSDeviceSetVideoType(int32_t type);
extern void MainLoop(void);

int main(void)
{
    extern uint8_t sf_main_cheat_available_801223a4[];
    extern int8_t gLanguage_a[] __asm__("gLanguage");
    SfMpPlayer *p;
    int32_t *def;
    int i;

    ssScriptFlag2 = 1;
    sf_main_cheat_available_801223a4[0] = 0;
    EGSMiscMemset((uint32_t *)&gMpGameInfo, 0, sizeof(gMpGameInfo));
    gMpGameInfo.a = 0;
    gMpGameInfo.b = 10;
    gMpGameInfo.flags |= 1;
    gMpGameInfo.flags &= ~2;
    for (i = 0, def = (int32_t *)sf_main_default_player_name_80121b60; i < 2; i++) {
        p = &gMpGameInfo.player[i];
        __builtin_memcpy(p, def, 5);
        p->flags0 = 0;
        p->options = 7;
        p->value = 100;
    }
    ResetCallback();
    EGSDeviceSetVideoType(0);
    gLanguage_a[0] = -1;
    MainLoop();
    return 0;
}

/* SF3 unit: main_loop | MainLoop */
#include "sf3/main_names.h"
#include <stdint.h>

/* MainLoop 0x80029FB8 (SF2/SF1 name; the SF3 system frame loop, 2,588 B + .rodata 0x8010B7D4: the demo path format
 * string and the 14-entry state jump table, 80 B). Fresh SF3 decompilation with SF1 claude/sf1-match-main MainLoop
 * (claude_main_r8.c) as the guide; SF3 adds the halt-state 5 restart path (alternate-save flags, overlay save-screen
 * entry 0x80159FD0), the debug-cheat pad combination, two-player gobj add/remove/face reset, states 4 and 9-13.
 * Natural C, no forcing. KEYS: the halted state compared as the literal 2 (gcc reuses the state register); the text
 * window word D_80117478 declared as an array (its address is hoisted into s5 like &gPlayerInfo); the pad flag in
 * case 8 reuses the function-scope 'state' variable (retail keeps it in s0, which 'state' owns).
 * ORIGINAL INLINE ASM: retail 0x8002A24C is a lone 'break 0' (word 0x0000000D) executed when the four debug buttons
 * are held; C cannot emit it, so it is written as inline asm (same treatment as AllocateFromTerrainCache's
 * 'break 255', listed in agents/_claims/INLINE-ASM-FUNCTIONS.txt). Nothing else in the routine is asm. */

#ifdef SF_PS1_MATCHING
#define SF_MAIN_LOOP_DEBUG_BREAK() __asm__ volatile("break 0")
#else
#define SF_MAIN_LOOP_DEBUG_BREAK() ((void)0)
#endif
#define SF_ML_BIT_TEST(ptr, idx) ({ \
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
#define SF_ML_ABS(v) ({ int32_t v_ = (v); if (v_ < 0) { v_ = -v_; } v_; })

void MainLoop(void)
{
    typedef struct SfMlPad { uint8_t status; uint8_t pad01[3]; uint8_t buttons[4]; } SfMlPad;
    typedef struct SfMlAnim { uint8_t pad00[10]; uint8_t flags; uint8_t pad0b[29]; void *faceList; } SfMlAnim;
    typedef struct SfMlGobj { uint8_t pad00[8]; SfMlAnim *anim; } SfMlGobj;
    typedef struct SfMlPlayer { SfMlGobj *gobj; uint8_t pad04[1424]; } SfMlPlayer;
    typedef struct SfMlXY { int16_t x, y; } SfMlXY;
    typedef struct SfMlIface { uint8_t pad00[32]; int32_t active; } SfMlIface;
    extern uint32_t gSystemTick;
    extern int32_t D_80122380;
    extern uint8_t D_801223D4;
    extern int32_t gSystemState;
    extern uint8_t gSysHaltState;
    extern int32_t mSystemStateDepth;
    extern uint8_t D_80121B78, D_80121B79, D_80121B7A;
    extern uint8_t gMultiPlayerFlag;
    extern int16_t gLevelStageRestart;
    extern uint8_t D_801223A4;
    extern uint8_t D_8014AF10;
    extern int8_t D_80122358;
    extern int32_t gSaveTimer;
    extern SfMlPlayer gPlayerInfo[2];
    extern SfMlIface *gInterface, *D_80117470;
    extern uint8_t D_801223A8;
    extern int32_t gLoadingString;
    extern char D_80121B6C[4];
    extern int32_t D_80117478[];
    extern uint8_t *D_801223EC;
    extern uint8_t D_8014E950[];
    extern int16_t gSysInfo;
    extern char *gLevelNames[];
    extern uint8_t D_8016FEE0[];
    extern SfMlXY gScreenOffset;
    extern SfMlXY POSITION;
    extern int32_t D_80121B68;
    extern uint32_t gExeTick;
    extern void SysStatePop(void);
    extern void SysStatePush(int32_t state);
    extern void SysInit(uint8_t mode);
    extern uint8_t sf_func_80156FD8(void);
    extern void sf_func_80159FD0(int32_t);
    extern void EGSDeviceControllerRead(SfMlPad **pad, int32_t port);
    extern void EGSDeviceControllerPoll(void);
    extern void SysStopMovie(void);
    extern void JoystickProcess(SfMlGobj *gobj);
    extern void SwapStart(int32_t, int32_t);
    extern void GameUpdateFrameTasks(void);
    extern int32_t MovementAddGobj(SfMlGobj *gobj);
    extern int32_t MovementRemoveGobj(SfMlGobj *gobj);
    extern uint8_t SysGetMovieStatus(void);
    extern void GameSysEOL(int32_t);
    extern void SysHalt(int32_t);
    extern void *memset(void *, int, unsigned int);
    extern void sf_func_80159DE8(void);
    extern void sf_func_80156B24(void);
    extern void sf_func_8014F07C(void);
    extern void sf_func_8014F51C(void);
    extern void StreamSynchronous(void);
    extern void PlayerClearNoFallFlag(void);
    extern void EGSDisplayQueueInterrupt(void (*fn)(void), int32_t, int32_t);
    extern void SysPauseXA(int32_t);
    extern void CheckStreamRequests(uint8_t);
    extern int32_t TextReplaceString(int32_t id, char *text);
    extern void TextRemoveString(int32_t id);
    extern int32_t TextRemoveWindowNow(int32_t index);
    extern void InterfaceForceOff(int32_t, int32_t);
    extern int32_t EGSMemAvail(void);
    extern void EGSDisplayMalloc(int32_t, int32_t);
    extern int sprintf(char *buf, const char *fmt, ...);
    extern int32_t SysLoadData(const char *name, uint8_t **buf, int32_t size);
    extern void TextUpdate(void);
    extern void PlasmaRun(uint8_t *);
    extern void TextSetStringIntensity(int32_t id, uint8_t r, uint8_t g, uint8_t b);
    extern void InterfaceAnimate(int32_t);
    extern void SysStallCheck(void);
    extern void SwapExec(void);
    extern void EGSDeviceGraphicsGetResolution(uint16_t *w, uint16_t *h);
    extern uint8_t SysIsPaused(void);
    extern void EGSDisplaySort(int32_t draw, uint32_t tick);
    extern void EGSDisplayNoSort(void);
    extern void SysReallyHalt(void);    SfMlPad *pad;
    SfMlPad *pad1;
    SfMlPad *pad2;
    uint8_t mode;
    int32_t state;

    gSystemTick = 0;
    D_80122380 = 0;
    D_801223D4 = 0;
    for (;;) {
        if (gSystemState == 2) {
            if (gSysHaltState == 2) {
                mSystemStateDepth = 1;
                gSysHaltState = 4;
            } else {
                SysStatePop();
            }
        }
        mode = gSysHaltState;
        if (mode == 5) {
            uint8_t alt = D_80121B7A;
            if (alt)
                D_80121B79 = 1;
            gSysHaltState = 0;
            SysStatePush(4);
            SysStatePush(6);
            if (D_80121B79)
                gSystemTick = 0;
            if (D_80121B78) {
                if (alt && !gMultiPlayerFlag && (gLevelStageRestart || sf_func_80156FD8()))
                    sf_func_80159FD0(0);
                else
                    sf_func_80159FD0(-1);
            }
        } else {
            gSysHaltState = 0;
            SysInit(mode);
        }
        while (gSysHaltState == 0) {
            gSystemTick++;
            if (D_801223A4) {
                uint8_t *buttons;
                EGSDeviceControllerRead(&pad, 0);
                buttons = pad->buttons;
                if (SF_ML_BIT_TEST(buttons, 2) && SF_ML_BIT_TEST(buttons, 0) &&
                    SF_ML_BIT_TEST(buttons, 3) && SF_ML_BIT_TEST(buttons, 1))
                    SF_MAIN_LOOP_DEBUG_BREAK();
            }
            EGSDeviceControllerPoll();
            switch (gSystemState) {
            case 3:
                if (!D_8014AF10)
                    SysStopMovie();
                else
                    JoystickProcess(gPlayerInfo[0].gobj);
                break;
            case 0:
            case 5:
                if (D_80122358 < 0) {
                    SwapStart(0, 1);
                } else {
                    GameUpdateFrameTasks();
                    gSaveTimer++;
                    MovementAddGobj(gPlayerInfo[0].gobj);
                    if (gMultiPlayerFlag)
                        MovementAddGobj(gPlayerInfo[1].gobj);
                }
                break;
            case 11:
            case 12:
                if (!SysGetMovieStatus()) {
                    state = gSystemState;
                    SysStatePop();
                    if (state == 11)
                        GameSysEOL(0);
                    else
                        SysHalt(4);
                }
                break;
            case 4:
                if (gPlayerInfo[0].gobj) {
                    memset(gPlayerInfo, 0, sizeof(gPlayerInfo));
                    if (gInterface)
                        gInterface->active = 0;
                    if (D_80117470)
                        D_80117470->active = 0;
                    D_80117470 = 0;
                }
                if (D_80121B78)
                    sf_func_80159DE8();
                else
                    sf_func_80156B24();
                break;
            case 7:
                D_801223A8 = 1;
                if (D_80121B78)
                    sf_func_8014F07C();
                else
                    sf_func_8014F51C();
                state = gSystemState;
                if (state != 7) {
                    gSystemState = 0;
                    StreamSynchronous();
                    gSystemState = state;
                    EGSDisplayQueueInterrupt(PlayerClearNoFallFlag, 5, 0);
                    SysPauseXA(0);
                } else {
                    CheckStreamRequests(0);
                }
                break;
            case 8: {
                EGSDeviceControllerRead(&pad1, 0);
                EGSDeviceControllerRead(&pad2, 4);
                state = 0;
                if (pad1->status != 0xFF && (!gMultiPlayerFlag || pad2->status != 0xFF)) {
                    if (SF_ML_BIT_TEST(pad1->buttons, 6) || (gMultiPlayerFlag && SF_ML_BIT_TEST(pad2->buttons, 6)))
                        state = 1;
                }
                if (state || D_801223D4) {
                    TextRemoveString(TextReplaceString(gLoadingString, D_80121B6C));
                    TextRemoveWindowNow(D_80117478[0]);
                    InterfaceForceOff(0, 1);
                    gLoadingString = -1;
                    D_80117478[0] = -1;
                    EGSDisplayMalloc(EGSMemAvail(), 0);
                    D_801223EC = 0;
                    if (D_801223D4) {
                        char name[32];

                        D_801223EC = D_8014E950;
                        sprintf(name, "\\COMMON\\%s.DEM;1", gLevelNames[gSysInfo]);
                        if (!SysLoadData(name, &D_801223EC, 4096))
                            D_801223D4 = 0;
                    }
                    SysStatePop();
                    gSystemTick = 0;
                } else {
                    TextUpdate();
                    PlasmaRun(D_8016FEE0);
                }
                if (!(gSystemTick & 0xF) && gLoadingString != -1) {
                    uint32_t blink = (gSystemTick & 0x10) >> 4;
                    TextSetStringIntensity(gLoadingString, blink * 200, blink * 200, blink * 255);
                }
                break;
            }
            case 9:
                MovementRemoveGobj(gPlayerInfo[0].gobj);
                if (gMultiPlayerFlag)
                    MovementRemoveGobj(gPlayerInfo[1].gobj);
                CheckStreamRequests(0);
                InterfaceAnimate(0);
                TextUpdate();
                SysStallCheck();
                break;
            case 10: {
                SfMlPad *p;
                EGSDeviceControllerRead(&p, 0);
                if (p->status != 0xFF && *(uint16_t *)p->buttons) {
                    TextRemoveWindowNow(D_80117478[0]);
                    D_80117478[0] = -1;
                    SysStatePop();
                } else {
                    TextUpdate();
                }
                break;
            }
            case 13:
                InterfaceAnimate(0);
                TextUpdate();
                SwapExec();
                break;
            }
            {
                uint16_t x, y, w, h;
                y = gScreenOffset.y;
                x = gScreenOffset.x;
                if (SF_ML_ABS((int16_t)gScreenOffset.x) > 16 || SF_ML_ABS((int16_t)y) > 16) {
                    x = y = 0;
                    gScreenOffset.y = 0;
                    gScreenOffset.x = 0;
                }
                EGSDeviceGraphicsGetResolution(&w, &h);
                POSITION.x = x + ((int16_t)w >> 1);
                POSITION.y = y + ((int16_t)h >> 1);
            }
            if (D_80121B68 == gSystemState) {
                uint8_t paused = SysIsPaused();
                EGSDisplaySort(paused == 0, paused ? 0x7FFFFFFF : gExeTick);
            } else {
                EGSDisplayNoSort();
                if (gSystemState != 6)
                    D_80121B68 = gSystemState;
                else
                    SysStatePop();
                if (gPlayerInfo[0].gobj && gPlayerInfo[0].gobj->anim) {
                    gPlayerInfo[0].gobj->anim->faceList = 0;
                    gPlayerInfo[0].gobj->anim->flags &= ~2;
                }
                if (gPlayerInfo[1].gobj && gPlayerInfo[1].gobj->anim) {
                    gPlayerInfo[1].gobj->anim->faceList = 0;
                    gPlayerInfo[1].gobj->anim->flags &= ~2;
                }
            }
        }
        SysReallyHalt();
    }
}
/* SF3 unit: sys_game_init | SYSGameInit */
#include "sf3/recovered.h"

extern uint16_t gMoveRequestCount;
extern uint16_t gPrevMoveRequestCount;
extern uint32_t sf3_game_init_word[];

void SYSGameInit(void)
{
    gMoveRequestCount = 0;
    gPrevMoveRequestCount = 0;
    __asm__ volatile ("" : : : "memory");
    sf3_game_init_word[0] = 0;
    __asm__ volatile ("" : : : "memory");
}

/* SF3 unit: game_time | GameSysIsTime */
#include "sf3/recovered.h"

extern volatile uint32_t gExeTick;

uint8_t GameSysIsTime(uint32_t start, uint32_t duration)
{
    return gExeTick - start >= duration;
}

/* SF3 unit: game_sys_table_hook | GameSysTableHook */
#include "sf3/recovered.h"

extern uint8_t gameSysTable[];
extern SfAddress sf3_game_sys_table_slot;

void GameSysTableHook(void)
{
    sf3_game_sys_table_slot = (SfAddress)(uintptr_t)gameSysTable;
    __asm__ volatile ("" : : : "memory");
}

/* SF3 unit: game_sys_update | GameSysUpdate */
#include <stdint.h>
#include <stddef.h>
#include "sf3/scratchpad.h"

/* Per-frame system update. TerrainUpdateActivation runs on the scratchpad
 * stack (0x1F8003DC) as in retail. Names from the SF2 prototype SYPHON.MAP;
 * player records are 0x594 bytes (authored view); gMultiPlayerFlag uses an incomplete type to keep absolute addressing. */

extern void TerrainUpdateActivation(int);
extern void TerrainGetCollisionSector(int);
extern void CheckStreamRequests(int);
extern void SysPostMessage(int, int, int, int, int, int, int, int);
extern unsigned char gMultiPlayerFlag[];
extern struct { char *gobj; char pad[0xf4]; int *sector; char pad2[0x498]; } gPlayerInfo[];

void GameSysUpdate(void)
{
    SF_SCRATCHPAD_CALL(TerrainUpdateActivation(0));
    if (gMultiPlayerFlag[0])
        TerrainGetCollisionSector(*gPlayerInfo[1].sector);
    CheckStreamRequests(0);
    SysPostMessage(15, 0, 0xfffe, 0xfffe, 0, 0, 0, 0);
}
/* SF3 unit: game_sys_level_stop | GameSysLevelStop */
/* GameSysLevelStop: name by position from the SF2 prototype SYPHON.MAP (between GameSysUpdate and GameSysFrameInit);
 * EGSDisplayStopMonitors (0x80016F80) is a GUESSED callee name. */
#include <stdint.h>
#include <stddef.h>
extern int32_t gContinueLevel;
extern uint8_t gPlayerInfo[];
extern uint8_t *gInterface[];
extern uint8_t gStreamReqListRun[];
extern void InterfaceForceOff(void *iface, int flag);
extern void SysStopAllSongs(void);
extern void SysStopSound(void);
extern void EGSDisplayStopMonitors(void);
extern void EGSDisplayClear(void);
extern void FlushStreamReqList(void *list);
extern void *memset(void *, int, unsigned int);

void GameSysLevelStop(void)
{
    gContinueLevel = 0;
    InterfaceForceOff(NULL, 0);
    SysStopAllSongs();
    SysStopSound();
    EGSDisplayStopMonitors();
    EGSDisplayClear();
    FlushStreamReqList(gStreamReqListRun);
    memset(gPlayerInfo, 0, 2856);
    if (gInterface[0] != NULL) {
        *(int32_t *)(gInterface[0] + 32) = 0;
    }
    gInterface[1] = NULL;
}


/* SF3 unit: game_sys_eol | GameSysEOL */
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

/* SF3 unit: game_frame_init | GameSysFrameInit */
#include "sf3/recovered.h"

void GameSysFrameInit(void)
{
}

/* SF3 unit: game_sys_request_move | GameSysRequestMove */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_game_sys_request_move.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void GameSysRequestMove(int request)
{
    extern short gMoveRequestCount;
    extern int gMoveRequests[];
    short count = gMoveRequestCount;
    if (count < 30) {
        gMoveRequestCount = count + 1;
        gMoveRequests[count] = request;
    }
}

/* SF3 unit: game_sys_move_other | GameSysMoveOther */
#include "sf3/recovered.h"

/* SF3 MAIN 0x8002D608 (544 bytes). GameSysMoveOther: SF2 prototype SYPHON.MAP name (0x8002C740, unique best opcode-
 * shape twin, ratio 0.966). Port of SF2 GameSysMoveOther (claude/sf2-match-main a425eb4,
 * src/recovered/sf2_claude_main_r9.c, SF2 0x8002CAB8, 508 bytes); SF3 adds one early return: a gobj whose flag byte
 * +0x27 has bit 0x80 set is only moved when its kind byte +0x26 is 2. Applies the gobj's pending move (movement info
 * +324) to its frame position and the position/velocity slots, then clears it. */
void GameSysMoveOther(uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } Vec;
    extern void EGSFrameUpdateHierarchy(void *frame);
    uint8_t *mi = *(uint8_t **)(gobj + 12);
    uint8_t *frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    Vec delta;
    Vec pos;
    Vec vel;

    if (mi == 0)
        return;
    if ((gobj[0x27] & 0x80) && gobj[0x26] != 2)
        return;
    delta = *(Vec *)(mi + 324);
    if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
        pos.vx = *(int32_t *)(frame + 20);
        pos.vy = *(int32_t *)(frame + 24);
        pos.vz = *(int32_t *)(frame + 28);
        pos.vy = -pos.vy;
        pos.vx += delta.vx;
        pos.vy += delta.vy;
        pos.vz += delta.vz;
        EGSFrameSetPosition((SfFrame *)frame, 0, (void *)&pos);
    }
    vel.vx = delta.vx << 12;
    vel.vy = delta.vy << 12;
    vel.vz = delta.vz << 12;
    if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
        *(Vec *)(mi + 0) = pos;
        *(Vec *)(mi + 64) = pos;
    }
    *(Vec *)(mi + 16) = vel;
    *(Vec *)(mi + 80) = vel;
    *(Vec *)(mi + 32) = vel;
    *(Vec *)(mi + 96) = vel;
    if (*(int32_t *)(frame + 32) != 0)
        EGSFrameUpdateHierarchy(frame);
    *(int32_t *)(mi + 324) = 0;
    *(int32_t *)(mi + 328) = 0;
    *(int32_t *)(mi + 332) = 0;
}

/* SF3 unit: game_sys_process_move_requests | GameSysProcessMoveRequests */
#include "sf3/recovered.h"

void GameSysProcessMoveRequests(void)
{
    struct v4 { int32_t v[4]; };
    extern int16_t gPrevMoveRequestCount;
    extern int16_t gMoveRequestCount;
    extern uint8_t *gPrevMoveRequests[];
    extern uint8_t *gMoveRequests[];
    extern struct v4 sf_game_sys_zero_vector_8010910c;
    extern void GameSysMoveOther(uint8_t *gobj);
    int16_t i;

    for (i = 0; i < gPrevMoveRequestCount; i++) {
        uint8_t *gobj = gPrevMoveRequests[i];
        uint8_t *move = *(uint8_t **)(gobj + 12);
        int j;
        for (j = 0; j < gMoveRequestCount; j++) {
            if (gobj == gMoveRequests[j]) {
                move = 0;
                break;
            }
        }
        if (move != 0) {
            struct v4 zero = sf_game_sys_zero_vector_8010910c;
            *(struct v4 *)(move + 16) = zero;
            *(struct v4 *)(move + 80) = zero;
            *(struct v4 *)(move + 32) = zero;
            *(struct v4 *)(move + 96) = zero;
        }
    }
    for (i = 0; i < gMoveRequestCount; i++) {
        GameSysMoveOther(gMoveRequests[i]);
    }
}

/* SF3 unit: game_sys_clear_move_requests | GameSysClearMoveRequests */
#include "sf3/recovered.h"

/* Names are SF2 prototype SYPHON.MAP names. Requests are one word each;
 * the element type is an authored view. */
extern int16_t gMoveRequestCount;
extern int16_t gPrevMoveRequestCount;
extern uint32_t gMoveRequests[];
extern uint32_t gPrevMoveRequests[];

void GameSysClearMoveRequests(void)
{
    int16_t i;
    for (i = 0; i < gMoveRequestCount; i++)
        gPrevMoveRequests[i] = gMoveRequests[i];
    gPrevMoveRequestCount = gMoveRequestCount;
    gMoveRequestCount = 0;
}
/* SF3 unit: gamesys_create_frame_copy_matrix | GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO */
#include "sf3/recovered.h"

/* GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX and ..._FOR_GOBJ_WITH_MOVE_INFO: SYPHON.MAP names (SF2
 * 0x8002CB5C / 0x8002CC94; SF3 drops SF2's EGSDebugAssert calls). Re-create a frame linked under 'parent' while keeping
 * the old frame's matrix with the Y axis flipped (odd matrix elements and translation Y negated), then update the
 * hierarchy. The gobj variant works on the move info's frame (+12) and re-attaches the gobj to its parent frame. */
typedef struct { int16_t m[9]; int16_t pad; int32_t t[3]; } SfFrameMatrix;

extern void EGSFrameCreateWithNode(SfAddress *frame, SfAddress parent);
extern void EGSFrameSetMatrix(SfAddress frame, int32_t mode, SfFrameMatrix *matrix);
extern void EGSFrameUpdateHierarchy(SfAddress frame);
extern void MovementGobjAttachToParentFrame(uint8_t *gobj, SfAddress parent);

void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress *frame, SfAddress parent)
{
    SfFrameMatrix m;
    SfFrameMatrix *src;

    if (frame != 0 && (src = (SfFrameMatrix *)*frame) != 0) {
        m.m[0] = src->m[0];
        m.m[1] = -src->m[1];
        m.m[2] = src->m[2];
        m.m[3] = -src->m[3];
        m.m[4] = src->m[4];
        m.m[5] = -src->m[5];
        m.m[6] = src->m[6];
        m.m[7] = -src->m[7];
        m.m[8] = src->m[8];
        m.t[0] = src->t[0];
        m.t[1] = -src->t[1];
        m.t[2] = src->t[2];
        EGSFrameCreateWithNode(frame, parent);
        EGSFrameSetMatrix(*frame, 0, &m);
        EGSFrameUpdateHierarchy(*frame);
    }
}

void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO(uint8_t *gobj, SfAddress parent)
{
    SfFrameMatrix m;
    SfFrameMatrix *src;
    uint8_t *move = *(uint8_t **)(gobj + 8);
    SfAddress *frame = (SfAddress *)(move + 12);

    if ((src = (SfFrameMatrix *)*frame) != 0) {
        m.m[0] = src->m[0];
        m.m[1] = -src->m[1];
        m.m[2] = src->m[2];
        m.m[3] = -src->m[3];
        m.m[4] = src->m[4];
        m.m[5] = -src->m[5];
        m.m[6] = src->m[6];
        m.m[7] = -src->m[7];
        m.m[8] = src->m[8];
        m.t[0] = src->t[0];
        m.t[1] = -src->t[1];
        m.t[2] = src->t[2];
        EGSFrameCreateWithNode(frame, 0);
        EGSFrameSetMatrix(*frame, 0, &m);
        MovementGobjAttachToParentFrame(gobj, parent);
        EGSFrameUpdateHierarchy(*frame);
    }
}
/* SF3 unit: velocity_to_mph | GameVelocityToMilesPerHour */
#include "sf3/recovered.h"

int32_t GameVelocityToMilesPerHour(int32_t value)
{
    return ((value / 4096) * 72000) / 168960;
}

/* SF3 unit: highest_set_state | GetHighestSetState */
#include "sf3/recovered.h"

/* Adapted from the SF2 project's MIT-licensed matching C. */
int32_t GetHighestSetState(const uint8_t *flags, int32_t count)
{
    int32_t index = count - 1;
    while (index >= 0) {
        uint32_t address = (uint32_t)(uintptr_t)flags;
        int32_t bit = index;
        int32_t word_index;
        int32_t bit_index;
        if (address & 3u) {
            bit += (address & 3u) << 3;
            address &= ~3u;
        }
        word_index = bit >> 5;
        bit_index = bit & 31;
        if (((const uint32_t *)(uintptr_t)address)[word_index] &
            (1 << bit_index))
            return index;
        --index;
    }
    return -1;
}

/* SF3 unit: set_or_clear_state | SetOrClearState */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_set_or_clear_state.c; names from the SF2 SYPHON.MAP. */

int SetOrClearState(uint32_t *states, int count, int index, unsigned char set, int *highest)
{
#define BIT_ARRAY_SET(ptr, idx) ({ \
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
        bits_[word_] |= mask_; \
    })


#define BIT_ARRAY_CLEAR(ptr, idx) ({ \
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
        bits_[word_] &= ~mask_; \
    })


    int before = GetHighestSetState((const uint8_t *)states, count);

    if (set) {
        BIT_ARRAY_SET(states, index);
    } else {
        BIT_ARRAY_CLEAR(states, index);
    }
    *highest = GetHighestSetState((const uint8_t *)states, count);
    return *highest != before;
}

