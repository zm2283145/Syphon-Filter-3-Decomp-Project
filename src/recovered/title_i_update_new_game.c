/* SF3 retail BIN/TITLE.OVL +0x5350: iUpdateNewGame. Exact at its own bytes; the standalone .text adds 4 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/title_overlay_newgame.c (iUpdateNewGame, SF2 637040a). SF3 walks six entries (SF2 five). */
void iUpdateNewGame(void)
{
    typedef struct { uint8_t r, g, b, cd; } SfTitleColor;
    typedef struct { uint8_t r, g, b; uint8_t unknown3[41]; } SfTitleNewGameEntry;
    typedef struct { uint8_t unknown0[0x9BEC]; SfTitleNewGameEntry entries[5]; } SfTitleData;
    extern uint8_t gMovieOpenFlag;
    extern uint32_t gMovieFrameNumber;
    extern uint8_t *mData;
    extern int32_t mCurItem;
    extern void iTitleMovieDone(void);
    SfTitleColor color;
    int32_t i;

    if (gMovieOpenFlag) {
        for (i = 0; i < 6; i++) {
            color.r = ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].r;
            color.g = ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].g;
            color.b = ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].b;
            if (i < 3 || gMovieFrameNumber >= 0x275) {
                if (color.r == 0)
                    continue;
                if (color.r < 11)
                    color.r = 0;
                else
                    color.r -= 10;
            } else if (i == mCurItem + 3) {
                if (color.r == 200)
                    continue;
                if (color.r >= 190)
                    color.r = 200;
                else
                    color.r += 10;
            } else {
                if (color.r == 70)
                    continue;
                if (color.r > 80)
                    color.r -= 10;
                else if (color.r < 60)
                    color.r += 10;
                else
                    color.r = 70;
            }
            color.g = color.b = color.r;
            ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].r = color.r;
            ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].g = color.g;
            ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].b = color.b;
        }
    } else {
        iTitleMovieDone();
    }
}
