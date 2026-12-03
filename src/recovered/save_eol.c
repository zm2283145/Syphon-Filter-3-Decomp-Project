#include "sf3/recovered.h"

/* SaveEOL: SYPHON.MAP name by position (between SaveSOLState and SavePlayerPreserve; same references gLevelIsGabe,
 * gSysInfo, mLevelData, gLevelIsCarryover, mSolData, mPlayerData, SavePlayerPreserve, EGSMiscMemcpy). End of level:
 * preserves the player, advances the current level and the highest level reached, then copies the player data into
 * the start-of-level slot of every following level with the same Gabe/other-character flag until the first level
 * that does not carry the player over. SF3 adds a guard word at 0x8012238C (mSaveEOLLock, guessed name). */
extern uint32_t gLevelIsGabe[];
extern uint32_t gLevelIsCarryover[];
extern int16_t gSysInfo[];
extern uint8_t mLevelData[];
extern uint8_t mSolData[];
extern uint8_t mPlayerData[];
extern int32_t mSaveEOLLock;
extern void SavePlayerPreserve(void);

static inline int32_t iBitArrayTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}

static inline uint32_t iBitArrayGet(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return bits[word] & mask;
}

void SaveEOL(void)
{
    int32_t gabe;
    int32_t same;
    uint32_t carry;
    int16_t level;
    int32_t i;

    gabe = iBitArrayTest(gLevelIsGabe, gSysInfo[0]);
    SavePlayerPreserve();
    level = gSysInfo[0];
    mLevelData[0] = level + 1;
    if (level < 18 && mSaveEOLLock == 0) {
        if (mLevelData[1] <= level) {
            mLevelData[1] = level + 1;
        }
        i = level + 1;
        same = iBitArrayTest(gLevelIsGabe, i);
        carry = iBitArrayGet(gLevelIsCarryover, i);
        while (i < 39) {
            if (gabe == same) {
                if (!carry) {
                    return;
                }
                EGSMiscMemcpy(mSolData + i * 176, mPlayerData, 44);
            }
            i++;
            same = iBitArrayTest(gLevelIsGabe, i);
            carry = iBitArrayGet(gLevelIsCarryover, i);
        }
    }
}