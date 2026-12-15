/* SF3 unit: sys_play_movie_cb | SysPlayMovieCB */
/* Localized PAL version of src/recovered/sys_play_movie_cb.c. Address notes below refer to that source. */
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
    snd_PrepareMovieSound(100, 0);
}

