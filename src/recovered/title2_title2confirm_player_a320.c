/* SF3 retail BIN/TITLE2.OVL +0xA320. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern int32_t mCurItem[];
extern int32_t title2Word_8015D110;
extern int32_t title2Silent_8015E580;
extern void Title2Callee_B654(int32_t player, int32_t value);

void Title2ConfirmPlayer_A320(int32_t player)
{
    if (mCurItem[player] == 2) {
        title2Word_8015D110 = 1;
        Title2Callee_B654(player, 10);
        title2Silent_8015E580 |= 1;
        mCurItem[player] = 0;
    }
}

