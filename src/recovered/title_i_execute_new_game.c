/* SF3 retail BIN/TITLE.OVL +0x4028..+0x425C: iExecuteNewGame (564 bytes); the assembler pads its .text to 576 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iExecuteNewGame (SF2 twin name): title menu New Game handler. Renamed labels: D_80157370->D_80158DC0, TitleCallee_801520AC->iTitleStop. */
/* iExecuteNewGame: Starts a new game from the title menu: clears save data, drains pending memory-card operations, then either asks about overwriting/creating save data or starts the first level; item 1 switches to multiplayer. */
void iExecuteNewGame(void)
{
    extern int32_t mCurItem;
    extern int32_t mStartLevel;
    extern uint8_t *mData;
    extern uint8_t D_80158DC0;
    extern uint8_t mNumSyphonFiles;
    extern uint8_t mSettingsExist;
    extern uint8_t gDifficultyHard;
    extern SfAddress mStrings;
    extern void SysPlaySong(int32_t, int32_t, int32_t, int32_t);
    extern void TitleScreenDone(void);
    extern void SaveClearData(void);
    extern uint8_t iCardWaitForCompletion(void);
    extern int32_t iOperationPop(void);
    extern void iCardDo(int32_t);
    extern void iTitlePushMode(int32_t);
    extern void iQuery(void *, int32_t, int32_t, void *);
    extern void iStartFirstLevel(int32_t);
    extern void iTitleStop(void);
    extern int32_t mTitleMode;
    auto inline int32_t pending(void)
    {
        uint8_t *state = mData;
        int16_t *current = (int16_t *)(state + 0x9A50);
        return *current < *(int16_t *)(state + 0x9A52);
    }
    int32_t cur = mCurItem;
    int32_t n;
    void *msg;

    SysPlaySong(5, 1, 0, 0);
    TitleScreenDone();
    TextSpriteInitialize(mData + 0x8098, 410);
    EGSDisplayTextOverMovies((uint8_t *)gTextCamera, 0);
    switch (cur) {
    case 1:
        iTitleStop();
        mTitleMode = 20;
        break;
    case 2:
        iTitleStop();
        mTitleMode = 21;
        break;
    case 0:
        SaveClearData();
        gMultiPlayerFlag = 0;
        mStartLevel = 0;
        if (gDifficultyHard)
            SysPlaySong(5, 6, 0, 0);
        while (pending()) {
            iCardWaitForCompletion();
            iCardDo(iOperationPop());
        }
        iCardWaitForCompletion();
        n = 2;
        if (!mSettingsExist)
            n = 3;
        if (*(int32_t *)(mData + 0x9A7C) == 0 && 15 - n < D_80158DC0) {
            if (!mNumSyphonFiles) {
                if (mSettingsExist)
                    msg = (void *)(uintptr_t)(&mStrings)[99];
                else
                    msg = (void *)(uintptr_t)(&mStrings)[98];
            } else
                msg = (void *)(uintptr_t)(&mStrings)[100];
            iTitlePushMode(5);
            iQuery(msg, 2, 1, iStartFirstLevel);
        } else {
            iStartFirstLevel(1);
        }
        break;
    }
}
