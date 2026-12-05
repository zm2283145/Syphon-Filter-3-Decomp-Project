#include "sf2/recovered.h"

/* SF3 retail BIN/TITLE2.OVL +0xA710: iChangeMpMain, 172 bytes. Ported unchanged from SF2
 * src/recovered/title_overlay_ovla_d.c. */
void iChangeMpMain(int32_t player, int32_t item)
{
    extern int32_t mCurItem[2];
    extern int32_t mMpArenasUnlocked;
    extern uint8_t gMpGameInfo;
    extern void SysPlaySong(int32_t song, int32_t a, int32_t b, int32_t c);
    extern void iChangeMpGeneric(int, int, int);
    SfAddress bits;
    int32_t bit;
    uint32_t tag;
    int32_t word_index;
    uint32_t mask;
    uint32_t word;
    if (mCurItem[player] == 0) {
        bits = (SfAddress)(uintptr_t)&mMpArenasUnlocked;
        bit = (&gMpGameInfo)[136];
        tag = bits & 3;
        if (tag != 0) {
            bit += tag << 3;
            bits &= ~3u;
        }
        word_index = bit >> 5;
        mask = 1u << (bit & 31);
        word = ((const uint32_t *)(uintptr_t)bits)[word_index];
        if (!(word & mask)) {
            SysPlaySong(5, 0, 0, 0);
            return;
        }
    }
    iChangeMpGeneric(player, item, 0);
}
