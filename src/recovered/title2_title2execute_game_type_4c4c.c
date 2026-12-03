/* SF3 retail BIN/TITLE2.OVL +0x4C4C. Name is a guess: confirms the single/multiplayer
 * choice (item 0 -> mode 15, item 1 -> clear MP stats and mode 8). */
#include "sf2/recovered.h"

extern int32_t mCurItem;
extern uint8_t *mData;
extern uint8_t title2Byte_80122388;
extern uint8_t title2Byte_80122374;
extern uint8_t title2Byte_80121B76;
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern void Title2Native_800A86B4(uint8_t *text, int32_t id);
extern void iTitlePushMode(int32_t mode);
extern void Title2ClearMpPlayerStats_0978(void);

void Title2ExecuteGameType_4C4C(void)
{
    int32_t item = mCurItem;
    SysPlaySong(5, 1, 0, 0);
    Title2Native_800A86B4(mData + 0x8098, 410);
    switch (item) {
    case 0:
        title2Byte_80122388 = 0;
        iTitlePushMode(15);
        title2Byte_80122374 = 0;
        title2Byte_80121B76 = 1;
        break;
    case 1:
        title2Byte_80122388 = 0;
        Title2ClearMpPlayerStats_0978();
        iTitlePushMode(8);
        title2Byte_80122374 = 1;
        title2Byte_80121B76 = 0;
        break;
    }
}
