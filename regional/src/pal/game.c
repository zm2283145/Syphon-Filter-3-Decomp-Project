/* SF3 unit: main | main */
/* PAL adaptation of src/recovered/main.c. Address notes below refer to US. */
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
    EGSDeviceSetVideoType(1);
    gLanguage_a[0] = -1;
    MainLoop();
    return 0;
}

/* SF3 unit: main_loop | MainLoop */
#include "sf3/main_names.h"
/* PAL adaptation of src/recovered/main_loop.c. Address notes below refer to US. */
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
    extern int32_t VSync(int32_t);
    extern int32_t palFrameVSync;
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
            palFrameVSync = VSync(1);
        }
        SysReallyHalt();
    }
}

