/* SF3 retail BIN/TITLE2.OVL +0x46B4: iExecuteQuery. Ported from the SF2 recovered
 * src/recovered/title_overlay_round24.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iExecuteQuery(void)
{
    extern int32_t mQueryType;
    extern int32_t mCurItem;
    extern void (*mQueryCallback)(int32_t choice);
    extern void SysPlaySong(int32_t song, int32_t enabled, int32_t arg2,
                            int32_t arg3);
    extern void iTitlePopMode(void);
    int32_t choice;
    void (*callback)(int32_t);

    if (mQueryType != 4) {
        SysPlaySong(5, 1, 0, 0);
        choice = mCurItem;
        iTitlePopMode();
        callback = mQueryCallback;
        mQueryType = 0;
        if (callback) {
            mQueryCallback = 0;
            callback(choice);
        }
    }
}
