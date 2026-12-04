#include "sf3/recovered.h"

/* SF3-only routine (no SF2 prototype counterpart between SaveIsPlayerVirginal and iShadowGetColor). Name is a GUESS: clears mSolData (6864), mPlayerData (176), mLevelData (8624) with EGSMiscMemset plus two gp save words (sf3_save_word_2728 / sf3_save_word_2020, guessed names). */

extern uint32_t mSolData[];
extern uint32_t mPlayerData[];
extern uint32_t mLevelData[];
extern uint32_t sf3_save_word_2728;
extern int32_t sf3_save_word_2020;

void SaveClearData(void)
{
    EGSMiscMemset(mSolData, 0, 6864);
    EGSMiscMemset(mPlayerData, 0, 176);
    EGSMiscMemset(mLevelData, 0, 8624);
    EGSMiscMemset(&sf3_save_word_2728, 0, 4);
    sf3_save_word_2020 = 0;
}