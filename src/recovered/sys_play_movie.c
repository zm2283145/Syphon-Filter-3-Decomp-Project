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
