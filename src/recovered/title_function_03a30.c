/* SF3 retail BIN/TITLE.OVL +0x3A30..+0x3BBC: TitleFunction_03A30 (396 bytes); the assembler pads its .text to 400 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* TitleFunction_03A30 (SF2 twin title_04714): save menu confirm - reports a pending card error (states 1, 2, 4) or, below level 19, asks the card-space query or queues the save; other entries close the save menu. Renamed labels: D_80156BE4->mCurItem, D_80157370->D_80158DC0, D_80158804->D_8015E908, D_80158808->D_8015E90C. */
/* TitleFunction_03A30: Save menu confirm: plays the select sound, then for the save entry reports a pending card error (states 1, 2, 4) or, below level 21, asks the card-space query or queues the save; other entries close the save menu. */
void TitleFunction_03A30(void)
{
    extern uint8_t *mData;
    extern int32_t mCurItem;
    extern int16_t gSysInfo;
    extern uint8_t mSettingsExist;
    extern uint8_t mNumSyphonFiles;
    extern uint8_t D_80158DC0;
    extern char *D_8015E908;
    extern char *D_8015E90C;
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iKillCursor(int32_t a);
    extern void iSaveReallyComplete(int32_t a);
    extern void iTitlePushMode(int32_t mode);
    extern int32_t iCardCheckError(int32_t err);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    extern void iOperationPush(int32_t op);
    extern void iSaveGame(int32_t a);
    int32_t k;

    SysPlaySong(5, 1, 0, 0);
    switch (mCurItem) {
    case 0:
    default:
        iKillCursor(0);
        iSaveReallyComplete(0);
        break;
    case 1:
        switch (*(uint32_t *)(mData + 0x9A7C)) {
        case 1:
            iTitlePushMode(5);
            iCardCheckError(1);
            break;
        case 4:
            iTitlePushMode(5);
            iCardCheckError(4);
            break;
        case 2:
            iTitlePushMode(5);
            iCardCheckError(2);
            break;
        case 0:
        default:
            if (gSysInfo < 19) {
                k = 2;
                if (!mSettingsExist)
                    k = 3;
                if (D_80158DC0 > 15 - k && !mNumSyphonFiles) {
                    iQuery(mSettingsExist ? D_8015E90C : D_8015E908, 1, 0, 0);
                } else {
                    iOperationPush(6);
                    iSaveGame(1);
                }
            }
            break;
        }
        break;
    }
}
