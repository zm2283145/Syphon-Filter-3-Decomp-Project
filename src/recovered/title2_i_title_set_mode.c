/* SF3 retail BIN/TITLE2.OVL +0x201C: iTitleSetMode, a 432-byte .text.
 * No SF1/SF2 source; written from the retail disassembly. The name is the
 * one the existing TITLE2 rows already link at 0x8015296C. */
#include "sf2/recovered.h"

typedef struct SfTitleModeDesc {
    void (*leave)(void);
    uint8_t unknown_04[28];
} SfTitleModeDesc;

extern SfTitleModeDesc mTitleModeTable[];
extern int32_t mTitleMode;
extern int32_t mNewMenu;
extern int32_t mCurItem[2];
extern int32_t mTitleMpMode[3];
extern int32_t mMpPositions[2];
typedef struct SfTitleMpPlayer {
    char name[8];
    unsigned int team : 8;
    unsigned int ready : 1;
    unsigned int unknown_bits : 23;
    uint8_t unknown_0c[56];
} SfTitleMpPlayer;

extern SfTitleMpPlayer gMpGameInfo[];
extern uint8_t gEOLMultiPlayerDone;
extern char *D_8015C6BC;
extern int32_t D_8015E2E8[4];
extern int32_t D_8015E308[4];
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
        SfTitleMpPlayer *player = gMpGameInfo;

        mTitleMpMode[1] = 2;
        mTitleMpMode[0] = 0;
        mTitleMpMode[2] = 3;
        i = 0;
    next_player:
        player->ready = 0;
        if (!gEOLMultiPlayerDone) {
            player->team = 0;
            strcpy(player->name, D_8015C6BC);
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

        D_8015E2E8[3] = 0;
        D_8015E2E8[2] = 0;
        D_8015E2E8[1] = 0;
        D_8015E2E8[0] = 0;
        D_8015E308[3] = 0;
        D_8015E308[2] = 0;
        D_8015E308[1] = 0;
        D_8015E308[0] = 0;
        for (j = 0; j < 6; j++) {
            mTitleSelection[j * 2] = mTitleSelection[j * 2 + 1] = 0;
        }
    }
    iRemoveWindows();
}
