/* SF3 retail BIN/MOVIE.OVL +0x3B0: movieStartStreaming. Ported from the SF2 recovered
 * src/recovered/movie_overlay_round17.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

int32_t movieStartStreaming(void)
{
    extern void StClearRing(void);
    extern void StSetMask(int32_t, int32_t, int32_t);
    extern void EGSFileStreamPlay(void *, int32_t, int32_t);
    extern int32_t gEndFrameNumber;
    extern void *gMovieFile;
    extern uint8_t gMustStartStreamingFlag;

    StClearRing();
    StSetMask(0, 1, gEndFrameNumber);
    EGSFileStreamPlay(gMovieFile, 0, 0);
    gMustStartStreamingFlag = 0;
    return 0;
}
