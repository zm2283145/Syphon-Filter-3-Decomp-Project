/* SF3 retail BIN/MOVIE.OVL +0x340: movieResetStreaming. Ported from the SF2 recovered
 * src/recovered/movie_overlay_round18.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

int32_t movieResetStreaming(void)
{
    extern SfFileSlot *gMovieFile;
    extern int32_t gEndFrameNumber;
    extern uint8_t gMustStartStreamingFlag;
    extern void StSetMask(int32_t, int32_t, int32_t);
    extern void StClearRing(void);
    extern void MovieClose(void);
    int32_t result = EGSFileRewind(gMovieFile);

    if (result != 0) {
        MovieClose();
        return result;
    }
    StSetMask(1, 1, gEndFrameNumber);
    StClearRing();
    gMustStartStreamingFlag = 1;
    return 0;
}
