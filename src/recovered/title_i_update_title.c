/* SF3 retail BIN/TITLE.OVL +0x50C0: iUpdateTitle (604 bytes), the title-menu update callback (mode 0 of the TITLE mode table at 0x80157434). Written for SF3 from the retail disassembly; the assembler pads its .text to 608 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iUpdateTitle: drops the cursor off item 1 while the card state is set, then (while the title movie is open) fades the six menu entries: disabled entries (item 0 in card state 6, item 1 with a card state or no Syphon Filter files, item 2 outside state 6, items 3-5, and every entry after movie frame 629) dim by 10 to 0; the current item brightens to 200, the others settle at 70. The fade writes the grey level back in each branch (gcc cross-jumps the identical tails). Without the movie it calls iTitleMovieDone. */
void iUpdateTitle(void)
{
    typedef struct { uint8_t r, g, b, cd; } SfTitleColor;
    typedef struct { uint8_t r, g, b; uint8_t unknown3[41]; } SfTitleMenuEntry;
    typedef struct { uint8_t unknown0[0x9A7C]; int32_t state; uint8_t unknown9A80[0x9BEC - 0x9A80]; SfTitleMenuEntry entries[6]; } SfTitleData;
    extern uint8_t gMovieOpenFlag;
    extern uint32_t gMovieFrameNumber;
    extern SfTitleData *mData;
    extern uint8_t mNumSyphonFiles;
    extern int32_t mCurItem[];
    extern void iTitleMovieDone(void);
    SfTitleColor color;
    int32_t i;

    if (mCurItem[0] == 1 && mData->state != 0)
        mCurItem[0] = 0;
    if (gMovieOpenFlag) {
        for (i = 0; i < 6; i++) {
            color.r = ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].r;
            color.g = ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].g;
            color.b = ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].b;
            if ((i == 0 && mData->state == 6) || (i == 1 && (mData->state != 0 || !mNumSyphonFiles)) ||
                (i == 2 && mData->state != 6) || i >= 3 || gMovieFrameNumber >= 0x275) {
                if (color.r == 0)
                    continue;
                if (color.r > 10)
                    color.r -= 10;
                else
                    color.r = 0;
                color.g = color.b = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].r = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].g = color.g;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].b = color.b;
            } else {
                if (i == mCurItem[0]) {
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
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].r = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].g = color.g;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].b = color.b;
            }
        }
    } else {
        iTitleMovieDone();
    }
}
