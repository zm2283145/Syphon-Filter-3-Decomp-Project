/* SF3 retail BIN/TITLE2.OVL +0xAF54: iSetupMpMain. Ported from the SF2 recovered
 * src/recovered/title_overlay_round50.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iSetupMpMain(void)
{
    typedef struct TitleDataView {
        uint8_t unknown[0x8004];
        int32_t mp_window;
    } TitleDataView;
    extern char *mStrings[];
    extern char mMpScoreString[32], mMpTimeString[32];
    extern TitleDataView *mData;
    char buffer[32];
    int window;

    sprintf(buffer, mStrings[45], 100);
    sprintf(mMpScoreString, mStrings[41], buffer);
    sprintf(buffer, mStrings[46], 100);
    sprintf(mMpTimeString, mStrings[42], buffer);
    window = TextAddWindow(-89, -27, 178, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->mp_window = window;
}
