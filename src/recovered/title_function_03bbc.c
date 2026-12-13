/* SF3 retail BIN/TITLE.OVL +0x3BBC..+0x3D0C: TitleFunction_03BBC (336 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* TitleFunction_03BBC (SF2 twin title_048A0): startup movie advance - once the interrupt time has passed and the movie ended, stops it, resumes terrain streaming and plays the next existing startup movie, or pushes title mode 0 after the last one. Renamed labels: D_80156BE4->mCurItem. */
/* TitleFunction_03BBC: Startup movie advance: once the interrupt time has passed and the movie has ended (or the item is past the third entry), stops the movie, resumes terrain streaming, steps to the next startup movie that exists (0xFF = missing) and plays it with a new 40-tick interrupt time, or pushes title mode 0 after the last one. */
void TitleFunction_03BBC(void)
{
    extern uint32_t mMovieInterruptTime;
    extern uint32_t mCurItem[];
    extern uint8_t movieOpenFlag;
    extern uint8_t *mStartupMovies[];
    extern void SysStopMovie(void);
    extern void UnpauseTerrainStream(void);
    extern void SysPlayMovie(uint8_t *movie);
    extern void iTitlePushMode(int32_t mode);

    if (gSystemTick[0] >= mMovieInterruptTime) {
        if ((int32_t)mCurItem[0] > 0 || !movieOpenFlag) {
            SysStopMovie();
            UnpauseTerrainStream();
            while (*mStartupMovies[++mCurItem[0]] == 0xFF && mCurItem[0] < 2)
                ;
            if (mCurItem[0] < 2) {
                SysPlayMovie(mStartupMovies[mCurItem[0]]);
                mMovieInterruptTime = gSystemTick[0] + 40;
            } else {
                iTitlePushMode(0);
            }
        }
    }
}
