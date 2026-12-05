/* SF3 retail BIN/TITLE2.OVL +0xA388..0xA658: iExecuteMpOptions and
 * iExecuteMpPlayer, linked as one 720-byte .text. Both names come from the
 * execute slots of SF3's mMpModes table (the same layout as SF2's
 * title_mp_modes.c). Written from the retail disassembly; iExecuteMpOptions
 * follows SF2's control flow plus SF3's extra settings-file checks. */
#include "sf2/recovered.h"

extern int32_t mCurItem[];
extern uint8_t *mData;
extern uint8_t D_8015E5F8;
extern uint8_t mNumSyphonFiles;
extern uint8_t D_8015E5B8;
extern char *D_8015E908;
extern char *D_8015E90C;
extern char *D_8015E968;
typedef struct MpGameInfo { int32_t pad[2]; uint32_t flags; int32_t rest[14]; } MpGameInfo;
extern MpGameInfo gMpGameInfo[];
extern uint8_t D_8012D734;
extern int32_t D_8015D114[];
extern uint32_t mNewMenu;
extern int32_t titleSelectedLevel;
extern int32_t *D_8015CFDC[];
extern char *D_8015E880;
extern void iKillCursor(int32_t which);
extern void iTitlePushMode(int32_t mode);
extern void iCardCheckError(int32_t error);
extern void iQuery(char *text, int32_t type, int32_t unused, void (*callback)(int32_t));
extern void iSaveSettings(int32_t save);
extern void SysPlaySong(int32_t bank, int32_t sound, int32_t volume, int32_t position);
extern void iStartFirstLevel(int32_t mode);
extern void Title2Function_01C0C(void);
extern int32_t TextReplaceString(int32_t string, char *text);
extern void iChangeMpGeneric(int32_t player, int32_t item, int32_t change);

void iExecuteMpOptions(int32_t player)
{
    if (mCurItem[player] == 6) {
        int32_t state;
        iKillCursor(0);
        iKillCursor(1);
        iTitlePushMode(14);
        state = *(int32_t *)(mData + 0x9A7C);
        if (state == 1)
            goto one;
        if (state == 0)
            goto zero;
        if (state == 2)
            goto two;
        goto zero;
one:
        iCardCheckError(1);
        goto done;
two:
        iCardCheckError(2);
        goto done;
zero:
        if (D_8015E5F8 >= 15 && mNumSyphonFiles == 0) {
            iQuery(D_8015E5B8 ? D_8015E90C : D_8015E908, 1, 0, 0);
            goto done;
        }
        if (D_8015E5B8)
            goto settings;
        iQuery(D_8015E968, 2, 0, iSaveSettings);
        goto done;
settings:
        iSaveSettings(1);
done:
        ;
    }
}

void iExecuteMpPlayer(int32_t player)
{
    int32_t item = mCurItem[player];
    int32_t *cur = &mCurItem[player];
    MpGameInfo *info = &gMpGameInfo[player];
    int32_t *text;
    uint32_t bits;

    switch (item) {
    case 4:
        D_8015D114[player] = player + 4;
        bits = mNewMenu;
        *cur = 0;
        mNewMenu = bits | (1 << (player + 1));
        break;
    case 5:
        info->flags |= 0x100;
        if ((gMpGameInfo[1 - player].flags >> 8) & 1) {
            SysPlaySong(5, 1, 0, 0);
            iKillCursor(0);
            iKillCursor(1);
            titleSelectedLevel = D_8012D734 + 29;
            iStartFirstLevel(1);
            Title2Function_01C0C();
            break;
        }
        text = D_8015CFDC[player * 18];
        *text = TextReplaceString(*text, D_8015E880);
        iChangeMpGeneric(player, 5, 0);
        break;
    }
}
