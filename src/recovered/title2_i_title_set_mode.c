/* SF3 retail BIN/TITLE2.OVL +0x201C: iTitleSetMode, a 432-byte .text.
 * No SF1/SF2 source; written from the retail disassembly. The name is the
 * one the existing TITLE2 rows already link at 0x8015296C. */
#include "sf2/recovered.h"
#include "sf3/mp_game_info.h"

typedef struct SfTitleModeDesc {
    void (*leave)(void);
    uint8_t unknown_04[28];
} SfTitleModeDesc;

extern SfTitleModeDesc mTitleModeTable[];
extern int32_t mTitleMode;
extern int32_t mNewMenu;
extern int32_t mCurItem[2];
extern uint32_t D_8015D110, D_8015D114, D_8015D118[5];
extern int32_t mMpPositions[2];
extern uint8_t gEOLMultiPlayerDone;
extern uint32_t D_8015C6BC[27];
typedef struct { uint8_t unknown[16]; int32_t xy[4]; } TitleCorner;
extern TitleCorner mTitleSelectionCorners[2];
extern int32_t mTitleSelection[12];
extern void iRemoveWindows(void);

void iTitleSetMode(int32_t mode)
{
    void (*leave)(void) = mTitleModeTable[mTitleMode].leave;
    int32_t i;

    if (leave)
        leave();
    mTitleMode = mode;
    if (mode == 15 || mode != 8) {
        mNewMenu = 1;
        mCurItem[0] = 0;
    } else {
        int32_t *item = mCurItem;
        SfMpPlayer *player = gMpGameInfo.player;

        D_8015D114 = 2;
        D_8015D110 = 0;
        D_8015D118[0] = 3;
        i = 0;
    next_player:
        player->flags8 = 0;
        if (!gEOLMultiPlayerDone) {
            player->flags0 = 0;
            strcpy((char *)player, (const char *)D_8015C6BC[0]);
        }
        *item++ = 0;
        mMpPositions[i] = 1;
        i++;
        player++;
        if (i < 2)
            goto next_player;
        mNewMenu = 7;
    }
    if (mode == 0) {
        int32_t j;

        mTitleSelectionCorners[0].xy[3] = 0;
        mTitleSelectionCorners[0].xy[2] = 0;
        mTitleSelectionCorners[0].xy[1] = 0;
        mTitleSelectionCorners[0].xy[0] = 0;
        mTitleSelectionCorners[1].xy[3] = 0;
        mTitleSelectionCorners[1].xy[2] = 0;
        mTitleSelectionCorners[1].xy[1] = 0;
        mTitleSelectionCorners[1].xy[0] = 0;
        for (j = 0; j < 6; j++) {
            mTitleSelection[j * 2] = mTitleSelection[j * 2 + 1] = 0;
        }
    }
    iRemoveWindows();
}
