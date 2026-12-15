/* SF3 unit: sys_stop_movie | SysStopMovie */
/* PAL adaptation of src/recovered/sys_stop_movie.c. Address notes below refer to US. */
#include "sf3/recovered.h"

/* SysStopMovie: SF2 SYPHON.MAP name (prototype 0x8002BAB0); ported from SF2 main-a's match, SF3 sets interface mode 11.
 * Ends FMV playback: mutes the sound master volume (restored at the end), removes
 * the movie from the camera, restores 384x255 16-bit display and the movie heap, resumes terrain streaming (twice),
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
    EGSDeviceGraphicsSetResolution(384, 255);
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

