/* SF3 retail BIN/TITLE2.OVL +0x4730..+0x4930: Title2Function_04730 (512 bytes); its .text is exactly the retail allocation. */
#include "sf3/recovered.h"

/* Title2Function_04730: TITLE2 save menu confirm. Renamed labels: iSaveReallyComplete->Title2SaveFinished_27E0, iSaveGame->iSaveSettings. */
void Title2Function_04730(void)
{
    extern uint8_t *mData;
    extern int32_t mCurItem;
    extern int32_t D_8015D1F8;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t mSettingsExist;
    extern uint8_t mNumSyphonFiles;
    extern uint8_t D_8015E5F8;
    extern char *D_8015E908;
    extern char *D_8015E90C;
    extern char *D_8015E968;
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iKillCursor(int32_t a);
    extern void Title2SaveFinished_27E0(int32_t a);
    extern void iTitlePushMode(int32_t mode);
    extern int32_t iCardCheckError(int32_t err);
    extern void iQuery(char *text, int32_t a, int32_t b, void (*cb)(int32_t));
    extern void iSaveSettings(int32_t a);
    int32_t k;
    uint32_t state;

    SysPlaySong(5, 1, 0, 0);
    switch (mCurItem) {
    case 0:
    default:
        iKillCursor(0);
        Title2SaveFinished_27E0(0);
        break;
    case 1:
        state = *(uint32_t *)(mData + 0x9A7C);
        D_8015D1F8 = 0;
        switch (state) {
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
            if (gMultiPlayerFlag)
                break;
            k = 2;
            if (!mSettingsExist)
                k = 3;
            if (D_8015E5F8 > 15 - k && !mNumSyphonFiles) {
                iQuery(mSettingsExist ? D_8015E90C : D_8015E908, 1, 0, 0);
                break;
            }
            switch (*(uint32_t *)(mData + 0x9A7C)) {
            case 1:
                iCardCheckError(1);
                break;
            case 2:
                iCardCheckError(2);
                break;
            case 0:
            default:
                if (!mSettingsExist)
                    iQuery(D_8015E968, 2, 0, iSaveSettings);
                else
                    iSaveSettings(1);
                break;
            }
            break;
        }
        break;
    }
}
