/* SF3 unit: sys_restore_ir | RestoreIRMode */
#include "sf3/recovered.h"

void RestoreIRMode(void)
{
    EGSDisplayInfraredOn(gCameraArray, 3);
}

/* SF3 unit: i_sys_start_state | iSysStartState */
#include "sf3/recovered.h"

/* iSysStartState: SYPHON.MAP name (SF2 port, adapted to SF3). Enters a new system state: 0 resumes play (sound unless
 * the halt state is 5, terrain stream, infrared and camera-3 flags), 3 pauses the terrain stream, 4 returns to the
 * title (unloads the level and loads the title overlay; sf_sys_alt_flag_80121B78 picks the alternate overlay name,
 * restart heap and stall name), 7 stalls into the pause menu, 11/12 play the level's intro or outro movie. Leaving
 * state 7 in multiplayer marks player 2's camera for refresh. sf_* globals are guess names (no SF3 map). */
void iSysStartState(uint32_t state, uint32_t pushing)
{
    typedef struct {
        uint8_t id;
        uint8_t flag;
        uint8_t mode;
        uint8_t pad;
        int16_t width;
        int16_t height;
        int16_t x;
        int16_t y;
        int32_t reserved[3];
    } MovieParams;
    extern int32_t gSystemState;
    extern uint8_t gSysHaltState;
    extern SfAddress gSysMovieDoneCallback;
    extern SfAddress gLevelRestartHeap;
    extern SfAddress sf_sys_alt_restart_heap_80121C08;
    extern uint8_t sf_sys_alt_flag_80121B78;
    extern uint8_t sf_sys_alt_flag_copy_80121B7A;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t sf_gPlayer2Info_rec[] __asm__("sf_gPlayer2Info");
    extern uint8_t gCameraArray[];
    extern uint8_t gSysInfo[];
    extern char sf_sys_title_overlay_name_8010BDC0[];
    extern char sf_sys_title_overlay_alt_name_8010BDB4[];
    extern char sf_sys_movie_overlay_name_8010BD60[];
    extern char sf_sys_menu_stall_name_80121BE0[8];
    extern char sf_sys_menu_stall_alt_name_80121BD8[8];
    extern uint8_t _SN_OVL_title_org[];
    extern void SysPauseSound(int mode);
    extern void SysStopXA(void);
    extern void SoundStopAmbientsBeforeEOLM(void);
    extern void SysPlayMovie_l(MovieParams *movie) __asm__("SysPlayMovie");
    extern void EGSDisplayStopLevel(void);
    extern void EGSDisplayFlush(void);
    extern void EGSDisplayResetOTs(void);
    extern void EGSDisplayMalloc_l(uint32_t size, int flags) __asm__("EGSDisplayMalloc");
    uint8_t *cam = gCameraArray;
    uint8_t *cam3 = cam + 1440;
    MovieParams movie;

    if (gSystemState == 7 && state != 7 && gMultiPlayerFlag) {
        *(uint16_t *)(**(uint8_t ***)(sf_gPlayer2Info_rec + 248) + 6) |= 1;
    }
    gSystemState = state;
    switch (state) {
    case 0:
        if (gSysHaltState != 5) {
            SysPauseSound(0);
        }
        UnpauseTerrainStream();
        if (*(uint16_t *)(cam + 6) & 0x100) {
            EGSDisplayQueueInterrupt((SfAddress)RestoreIRMode, 2, 0);
            *(uint16_t *)(cam + 6) &= ~0x100;
        }
        if (*(uint16_t *)(cam3 + 6) & 0x400) {
            *(uint16_t *)(cam3 + 6) = (*(uint16_t *)(cam3 + 6) & ~0x400) | 1;
        }
        break;
    case 3:
        PauseTerrainStream();
        break;
    case 11:
    case 12:
        if (pushing) {
            SysStopXA();
            StreamSynchronous();
            SoundStopAmbientsBeforeEOLM();
            if (state == 12) {
                movie.id = gSysInfo[*(int16_t *)gSysInfo + 148];
            } else {
                movie.id = gSysInfo[*(int16_t *)gSysInfo + 187];
            }
            movie.width = 512;
            movie.y = 40;
            movie.mode = 1;
            movie.height = 240;
            movie.x = 0;
            movie.flag = 0;
            SysPlayMovie_l(&movie);
        }
        break;
    case 4:
        if (pushing) {
            SysStopXA();
            StreamSynchronous();
            gSysMovieDoneCallback = 0;
            if (gLevelRestartHeap) {
                EGSDisplayStopLevel();
                EGSDisplayFlush();
                DrawSync(0);
            }
            SysLoadOverlay(sf_sys_alt_flag_80121B78 ? sf_sys_title_overlay_alt_name_8010BDB4 : sf_sys_title_overlay_name_8010BDC0, _SN_OVL_title_org, 4);
            SysLoadTextureCacheOverlay(sf_sys_movie_overlay_name_8010BD60, 0);
            sf_sys_alt_flag_copy_80121B7A = sf_sys_alt_flag_80121B78;
            if (gLevelRestartHeap) {
                EGSDisplayFlush();
                EGSMemSetHeap(sf_sys_alt_flag_80121B78 ? sf_sys_alt_restart_heap_80121C08 : gLevelRestartHeap);
                EGSDisplayResetOTs();
                EGSDisplayMalloc_l(EGSMemAvail(), 0);
            }
        }
        break;
    case 7:
        if (pushing) {
            SysStall(sf_sys_alt_flag_80121B78 ? sf_sys_menu_stall_alt_name_80121BD8 : sf_sys_menu_stall_name_80121BE0, 14, (SfAddress)iSysFinallyPause);
        }
        break;
    case 15:
        break;
    }
}
/* SF3 unit: sys_state_stack | SysStatePop SysStatePush */
#include "sf3/recovered.h"

void SysStatePush(uint32_t state)
{
    ++mSystemStateDepth;
    mSystemStateStack[mSystemStateDepth] = state;
    iSysStartState(state, 1);
}

void SysStatePop(void)
{
    --mSystemStateDepth;
    iSysStartState(mSystemStateStack[mSystemStateDepth], 0);
}

/* SF3 unit: sys_save_screen | SysSaveScreen */
#include "sf3/recovered.h"

void SysSaveScreen(uint32_t value)
{
    PauseTerrainStream();
    SysStatePush(4);
    /* Screen dispatch shares the existing HOG footer gate byte. */
    if (sf3_hog_store_cd_footer)
        sf3_save_screen_selected(value);
    else
        sf3_save_screen_default(value);
}

/* SF3 unit: sys_is_paused | SysIsPaused */
#include "sf3/recovered.h"

int32_t SysIsPaused(void)
{
    uint32_t state = sf3_system_state;
    uint32_t paused = 0;
    if (state != 0 && state - 5u >= 2u)
        paused = state != 9;
    return paused;
}

/* SF3 unit: sys_halt | SysHalt SysReallyHalt */
#include "sf3/recovered.h"

void SysReallyHalt(void)
{
    uint32_t state = gSysHaltState;
    EGSDeviceControllerVibrate(2, 0, 0, 0);
    EGSDeviceControllerVibrate(2, 4, 0, 0);
    if (state == 3)
        SysStopAllSongs();
    else if (state != 4)
        SysStopSound();
    if (state == 5)
        iSysCloseWindows();
    SysStatePush(2);
    TextInitialize(0);
}

void SysHalt(uint32_t state)
{
    gSysHaltState = (uint8_t)state;
}

/* SF3 unit: sys_movie_status | SysGetMovieStatus */
#include "sf3/recovered.h"

uint32_t SysGetMovieStatus(void)
{
    return sf3_movie_status_bytes[3];
}

/* SF3 unit: fade_cb | FadeCB */
#include <stdint.h>
#include <stddef.h>

/* Adapted from SF2 src/recovered/sf2_fade_cb.c: SF3 keeps the player's
 * record pointer at +0xf8 and both globals use absolute addressing here.
 * Names from the SF2 SYPHON.MAP. */
void FadeCB(void)
{
    extern char *gPlayerInfo[];
    extern unsigned char gPlayerRadioFlag[];
    extern void InterfaceSetMode(int, int);
    char *player = gPlayerInfo[0];
    if (player && !gPlayerRadioFlag[0] && *(int *)(*(char **)(*(char **)(player + 0x20) + 0xf8) + 0x134) != 17)
        InterfaceSetMode(0, 1);
}
/* SF3 unit: sys_start_level | SysStartLevel */
#include "sf3/recovered.h"

void SysStartLevel(void)
{
    gLevelReady = 1;
    SysStopMovie();
}

/* SF3 unit: sys_stop_movie | SysStopMovie */
#include "sf3/recovered.h"

/* SysStopMovie: SF2 SYPHON.MAP name (prototype 0x8002BAB0); ported from SF2 main-a's match, SF3 sets interface mode 11.
 * Ends FMV playback: mutes the sound master volume (restored at the end), removes
 * the movie from the camera, restores 384x240 16-bit display and the movie heap, resumes terrain streaming (twice),
 * pops the movie system state; if a movie was playing it is closed and, unless the state is 4 or 11/12, the texture
 * pages marked in gTexturePageMap (0..11 and 16..27) are streamed back synchronously; then the interface fades in
 * (FadeCB) unless the state is 4. The movie's completion message is posted (31 = queue GameSysEOL), the done
 * callback runs once, and outside a level state the movie-finished message is posted; the movie id is reset. */
void SysStopMovie(void)
{
    typedef struct {
        uint8_t id;
        uint8_t msg;
        uint8_t pad2;
        uint8_t playing;
        uint8_t pad4[8];
        int32_t arg0;
        int32_t arg1;
    } MovieInfo;
    extern MovieInfo gMovieInfo;
    extern uint8_t gTexturePageMap[];
    extern int32_t sState __asm__("gSystemState");
    extern void (*gSysMovieDoneCallback)(void);
    extern void SysSoundSetMasterVolume(int32_t which, int32_t volume);
    extern void EGSDisplayMovieMalloc(int32_t a, int32_t b);
    extern void EGSDisplayFlush(void);
    extern void StreamVramPage(int32_t page, int32_t mode);
    extern void FadeCB(void);
    extern void GameSysEOL(void);
    int32_t volume = SysSoundGetMasterVolume(2);
    int32_t i;
    int32_t msg;

    SysSoundSetMasterVolume(2, 0);
    EGSDisplayDeleteMovie(gCameraArray);
    EGSDeviceGraphicsSetResolution(384, 240);
    EGSDeviceGraphicsSetColorMode(0);
    EGSDisplayMovieMalloc(0, 0);
    UnpauseTerrainStream();
    UnpauseTerrainStream();
    if (sState == 3)
        SysStatePop();
    if (gMovieInfo.playing) {
        MovieClose();
        EGSDisplayFlush();
        if (sState != 4 && !(sState == 11 || sState == 12)) {
            for (i = 0; i < 12; i++) {
                if (gTexturePageMap[i])
                    StreamVramPage(i, 0);
                if (gTexturePageMap[i + 16])
                    StreamVramPage(i + 16, 0);
            }
            StreamSynchronous();
        }
    }
    if (sState != 4) {
        InterfaceForceOff(0, 1);
        InterfaceSetMode(0, 11);
        InterfaceSetDoneCallback(0, (SfAddress)FadeCB);
    }
    msg = gMovieInfo.msg;
    gMovieInfo.playing = 0;
    if (msg != 0) {
        if (msg == 31)
            EGSDisplayQueueInterrupt((SfAddress)GameSysEOL, 2, 0);
        else
            SysPostMessage(msg, 3, gMovieInfo.arg0, gMovieInfo.arg1, 0, 0, 0, 0);
    }
    SysSoundSetMasterVolume(2, volume);
    EGSDisplayFlush();
    if (gSysMovieDoneCallback != 0) {
        void (*cb)(void) = gSysMovieDoneCallback;

        gSysMovieDoneCallback = 0;
        cb();
    }
    if (sState == 0)
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, gMovieInfo.id | 0x1E0000, 0, 0, 0);
    gMovieInfo.id = 255;
}

/* SF3 unit: sys_play_movie_cb | SysPlayMovieCB */
/* SysPlayMovieCB: name from the SF2 prototype SYPHON.MAP. Movie start callback: stops controller vibration, allocates
 * the movie buffer, pushes the movie system state (unless already in state 4) and raises the music excite level,
 * flags the movie as playing, switches the display to the movie resolution, hides the interface, adds the movie
 * display and prepares the movie sound. gMovieInfo field names are guesses. */
#include <stdint.h>

typedef struct {
    uint8_t unknown_00[3];
    uint8_t playing;
    int16_t width;
    int16_t height;
    uint8_t unknown_08[12];
    int32_t bufferSize;
} SfMovieInfo;

extern SfMovieInfo gMovieInfo;
extern int32_t gSystemState;
extern uint8_t sf3_heap_origin[];
extern uint8_t gCameraArray[];
extern void EGSDeviceControllerVibrate(int32_t port, int32_t motor, int32_t a, int32_t b);
extern void EGSDisplayMovieMalloc(void *heap, int32_t size);
extern void SysStatePush(int32_t state);
extern void SysSetMusicExciteLevel(int32_t level);
extern void EGSDisplayFlush(void);
extern void EGSDeviceGraphicsSetResolution(int32_t w, int32_t h);
extern void InterfaceForceOff(void *iface, int32_t flag);
extern void EGSDisplayAddMovie(void *camera, int32_t flag);
extern void snd_PrepareMovieSound(int32_t a, int32_t b);

void SysPlayMovieCB(void)
{
    EGSDeviceControllerVibrate(2, 0, 0, 0);
    EGSDeviceControllerVibrate(2, 4, 0, 0);
    EGSDisplayMovieMalloc(sf3_heap_origin, gMovieInfo.bufferSize);
    if (gSystemState != 4) {
        SysStatePush(3);
        SysSetMusicExciteLevel(1);
    }
    gMovieInfo.playing = 1;
    EGSDisplayFlush();
    EGSDeviceGraphicsSetResolution(gMovieInfo.width, gMovieInfo.height);
    InterfaceForceOff(0, 0);
    EGSDisplayAddMovie(gCameraArray, 1);
    snd_PrepareMovieSound(80, 0);
}
/* SF3 unit: i_sys_start_movie | iSysStartMovie */
#include "sf2/recovered.h"

void iSysStartMovie(void)
{
    extern uint8_t sf3_heap_origin[];
    extern int32_t gSystemStateWord __asm__("gSystemState");
    extern struct {
        uint8_t index;
        uint8_t unknown_01;
        uint8_t color24;
        uint8_t playing;
        uint8_t unknown_04[4];
        int16_t width;
        int16_t height;
        uint8_t unknown_0c[8];
        int32_t frame_size;
    } gMovieInfo;
    extern uint8_t gMovieCount;
    extern int32_t gMovieStartSector[];
    extern int32_t gMovieEndSector[];
    extern int32_t MovieSetStreamBufferNumSectors(int32_t sectors);
    extern int32_t MovieSetDoubleDecodeBuffers(uint8_t enable);
    extern int32_t MovieOpen(int32_t start, int32_t end, int32_t min_x, int32_t min_y,
                             int32_t end_frame, int32_t callback, int32_t buffer, int32_t buffer_size);
    extern void SysPlayMovieCB(void);
    uint8_t *buffer = sf3_heap_origin;
    int32_t result;

    if (gSystemStateWord == 9)
        SysStatePop();
    MovieSetStreamBufferNumSectors(25);
    MovieSetDoubleDecodeBuffers(0);
    if (gMovieInfo.color24)
        EGSDeviceGraphicsSetColorMode(1);
    if (gMovieInfo.height)
        gMovieInfo.frame_size = 0x20f58;
    else
        gMovieInfo.frame_size = 0x25d78;
    if (gMovieInfo.index >= gMovieCount)
        result = 5;
    else
        result = MovieOpen(gMovieStartSector[gMovieInfo.index], gMovieEndSector[gMovieInfo.index],
                           gMovieInfo.width, gMovieInfo.height, -1, (int32_t)(uintptr_t)SysStopMovie,
                           (int32_t)(uintptr_t)buffer,
                           gMovieInfo.frame_size);
    if (result == 0) {
        SysPlayMovieCB();
    } else {
        gMovieInfo.playing = 0;
        if (gSystemStateWord == 3)
            SysStatePop();
        SysStopMovie();
    }
}



/* SF3 unit: sys_movie_init | SysMovieInit */
#include "sf3/recovered.h"

/* SysMovieInit: name from the SF2 prototype SYPHON.MAP (positional between iSysStartMovie and
 * SysPlayMovie). Opens the language's movie file, reads its sector header and builds the start /
 * end sector table (2336-byte XA sectors rounded up to 2048-byte CD sectors), at most 27 movies.
 * Returns 0, the open error, or 41 when no language is set. Language/file-table names are
 * guesses. */
typedef struct {
    int32_t pad0;
    int32_t count;
    int32_t table;
} MovieFileHeader;

extern int8_t gLanguage[];            /* guess */
extern char *gMovieFileNames[];       /* guess */
extern uint8_t gMovieCount;
extern int32_t gMovieStartSector[];
extern int32_t gMovieEndSector[];

int SysMovieInit(void)
{
    uint8_t buffer[2048];
    MovieFileHeader *header = (MovieFileHeader *)buffer;
    SfAddress file;
    int32_t result;
    int32_t base;
    int32_t *offsets;
    int32_t sector;
    int32_t offset;
    int i;

    if (gLanguage[0] < 0)
        return 41;
    result = EGSFileOpen(gMovieFileNames[gLanguage[0]], &file);
    if (result == 0) {
        base = CdPosToInt((const uint8_t *)file) + 1;
        EGSFileReadHogDirectory((SfFileSlot *)file, (SfHogSectorHeaderView *)header);
        gMovieCount = header->count;
        offsets = (int32_t *)((uint8_t *)header + header->table);
        if (gMovieCount >= 28)
            gMovieCount = 27;
        for (i = 0; i < gMovieCount; i++, offsets++) {
            offset = offsets[0];
            sector = base + offset;
            gMovieStartSector[i] = sector;
            gMovieEndSector[i] = sector + ((uint32_t)((offsets[1] - offset) * 2336 + 2047) >> 11);
        }
        EGSFileClose(&file);
    } else {
        gMovieCount = 0;
    }
    return result;
}
/* SF3 unit: sys_play_movie | SysPlayMovie */
#include "sf3/recovered.h"

/* SysPlayMovie: SF2 prototype SYPHON.MAP name. Prepares the system for a movie (movie table,
 * text over movies off, player cleanup, stream lock / XA stop), copies the movie request and
 * starts it now when stalled (state 4) or already playing, otherwise through a stall.
 * The stall token name is a guess. */
typedef struct {
    uint8_t index;
    uint8_t unknown_01;
    uint8_t color24;
    uint8_t playing;
    uint8_t unknown_04[4];
    int16_t width;
    int16_t height;
    uint8_t unknown_0c[8];
    int32_t frame_size;
} MovieInfo;

extern MovieInfo gMovieInfo;
extern uint8_t gMovieCount;
extern int32_t gSystemState;
extern char gMovieStallToken[8];      /* guess (gp) */
extern int SysMovieInit(void);        /* SF2 map name by position: 0x8002CD94 */
extern void PlayerCleanupBeforeNastiness(uint8_t *player);
extern void SysStopXA(void);
extern void iSysStartMovie(void);

void SysPlayMovie(MovieInfo *info)
{
    extern uint8_t *gTextCamera_l[] __asm__("gTextCamera");
    extern uint8_t *gPlayerInfo_l[] __asm__("gPlayerInfo");
    uint8_t playing;

    if (!gMovieCount)
        SysMovieInit();
    EGSDisplayTextOverMovies(gTextCamera_l[0], 0);
    if (gPlayerInfo_l[0])
        PlayerCleanupBeforeNastiness(gPlayerInfo_l[0]);
    if (!(uint8_t)StreamLock()) {
        if ((uint8_t)SysSoundIsXAPlaying()) {
            SysStopXA();
        } else {
            PauseTerrainStream();
            UnpauseTerrainStream();
            StreamLock();
        }
    }
    playing = gMovieInfo.playing;
    gMovieInfo = *info;
    if (gSystemState != 4) {
        if (!playing) {
            SysStall(gMovieStallToken, 0, (SfAddress)iSysStartMovie);
            return;
        }
        SysStopMovie();
        gMovieInfo.playing = 0;
    }
    iSysStartMovie();
}

/* SF3 unit: sys_script_play_movie | SysScriptPlayMovie */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_sys_script_play_movie.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void SysScriptPlayMovie(unsigned char id)
{
    struct movie { unsigned char id, b, c, d; short w, h, x, y; int extra[3]; };
    extern void SysPlayMovie(struct movie *);
    struct movie movie;
    movie.w = 512;
    movie.h = 240;
    movie.y = 40;
    movie.id = id;
    movie.x = 0;
    movie.c = 1;
    movie.b = 0;
    SysPlayMovie(&movie);
}

/* SF3 unit: sys_exe_tick_queue_init | SysExeTickQueueInit */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_sys_exe_tick_queue_init.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void SysExeTickQueueInit(void)
{
    extern int exeTickTimerList;
    extern struct { int a, b, c; } exeTickTimerArray[];
    int i;
    exeTickTimerList = 0;
    for (i = 0; i < 16; i++) {
        exeTickTimerArray[i].a = 0;
        exeTickTimerArray[i].b = 0;
        exeTickTimerArray[i].c = 0;
    }
}

/* SF3 unit: sys_exe_tick_queue_timer | SysExeTickQueueTimer */
/* SysExeTickQueueTimer: name from the SF2 prototype SYPHON.MAP. Queues (or re-arms) a per-tick timer: an existing
 * entry with the same callback and argument gets the new tick count, or is removed when ticks == 0; otherwise a free
 * entry of the 16-entry pool is filled and linked into the timer list. Global names are GUESSES. */
#include <stdint.h>

typedef struct { void *callback; int32_t ticks; int32_t arg; } SfTickTimer;
typedef struct SfListNode { void *item; int32_t unknown_04; struct SfListNode *next; } SfListNode;

extern SfListNode *gExeTickTimerList;
extern SfTickTimer gExeTickTimerPool[16];
extern void *EGSListRemove(SfListNode **list, SfListNode *node);
extern void *EGSListAdd(SfListNode **list, void *item);

void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t arg)
{
    SfListNode *node;
    SfTickTimer *timer;
    int32_t i;

    for (node = gExeTickTimerList; node != 0; node = node->next) {
        timer = node->item;
        if (timer->callback == callback && timer->arg == arg) {
            if (ticks == 0) {
                EGSListRemove(&gExeTickTimerList, node);
                timer->callback = 0;
            } else {
                timer->ticks = ticks;
            }
            return;
        }
    }
    if (ticks == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        timer = &gExeTickTimerPool[i];
        if (timer->callback == 0) {
            break;
        }
    }
    timer->callback = callback;
    timer->ticks = ticks;
    timer->arg = arg;
    EGSListAdd(&gExeTickTimerList, timer);
}
/* SF3 unit: sys_exe_tick_check_timer_queue | SysExeTickCheckTimerQueue */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_sys_exe_tick_check_timer_queue.c; names from the SF2 SYPHON.MAP. */

void SysExeTickCheckTimerQueue(void)
{
    extern SfAddress exeTickTimerList;
    SfListNode *node = (SfListNode *)exeTickTimerList;
    while (node) {
        int *timer = (int *)node->value;
        SfListNode *next = (SfListNode *)node->next;
        if (--timer[1] == 0) {
            void (*callback)(int) = (void (*)(int))timer[0];
            timer[0] = 0;
            EGSListRemove(&exeTickTimerList, node);
            callback(timer[2]);
        }
        node = next;
    }
}

/* SF3 unit: validate_hmd | ValidateHMD */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_validate_hmd.c; names from the SF2 SYPHON.MAP. */

int ValidateHMD(int index)
{
    SfAddress gobj = gGobjArray[index];
    int valid = 0;
    if (gobj != 0)
        valid = *(int *)(gobj + 12) != 0;
    return valid;
}

/* SF3 unit: sys_scenery_update | SysSceneryUpdate */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_sys_scenery_update.c; names from the SF2 SYPHON.MAP. */

void SysSceneryUpdate(uint32_t scenery)
{
    SysPostMessage(9, 5, scenery & 0xffff, scenery & 0xffff, 0, 0, 0, 0);
    EGSDisplayQueueInterrupt((SfAddress)SysSceneryUpdate, 1, scenery);
}

