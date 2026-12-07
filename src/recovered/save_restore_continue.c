#include <stdint.h>

/* SaveRestoreContinue: SYPHON.MAP name by position (SF2 order: directly before SavePrepareMemoryCardSave,
 * which follows this 1008-byte routine at 0x800B0940; fresh C, no SF1/SF2 source). Restores the
 * continue snapshot kept in mLevelData when gSaveContinueFlag is set: weapon and player state,
 * objective counters, camera/level fields, countdown, tick, hotbox bits, per-object visibility and
 * flag bits with saved object messages, NPC generator words, script state, terrain VRAM and fog.
 * The bit tests use the same inline alignment-tagged helper as SaveEOL. gbfHotboxLength
 * (0x80121F78) is a guessed name. */

extern uint8_t mLevelData[];
extern int32_t gSaveContinueFlag;
extern uint8_t *gObjectives;
extern uint8_t **gPlayerCameraF8;
extern uint8_t *gLevData;
extern uint8_t *gLevData2;
extern uint8_t *gPlayerInfo[];
extern uint8_t *gFlakJacketMarker;
extern int32_t gExeTick;
extern uint8_t *gbfHotboxOn;
extern int32_t gbfHotboxLength;
extern int32_t gLevelGameObjCount;
extern uint8_t **gGobjArray;
extern int32_t gNPCGeneratorCount;
extern uint16_t *generatorInfo;
extern int32_t gTerrainFog;
extern int32_t sf3_save_word_2728[1];
extern uint8_t D_80117DBC[];
extern uint32_t D_80122028;

extern int32_t WeaponRestoreSaveInfo(int16_t *data);
extern int32_t SavePlayerRestore(void);
extern void TerrainFuckWithMyHead(uint8_t *player, uint8_t *a, uint8_t *b, int32_t c);
extern void JoystickCameraRequestCutToBehind(uint8_t *player);
extern void InterfaceCountdownReset(uint8_t *marker, int32_t value);
extern void EGSMiscBitCopy(uint8_t *dst, uint8_t *src, int32_t count);
extern void SysPostMessage(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, void *a4, void *a5, uint32_t a6, uint32_t a7);
extern void ScriptRestore(int32_t *data);
extern void TerrainReplaceVram(uint8_t *pages);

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

int32_t SaveRestoreContinue(void)
{
    int16_t *sol;
    int16_t *rec;
    uint8_t *gobj;
    int32_t i;

    if (gSaveContinueFlag == 0)
        return 0;
    WeaponRestoreSaveInfo((int16_t *)(mLevelData + 0x1778));
    SavePlayerRestore();
    if (gObjectives != 0) {
        *(int32_t *)(gObjectives + 0x4) = *(int32_t *)(mLevelData + 0xC);
        *(int32_t *)(gObjectives + 0x8) = *(int32_t *)(mLevelData + 0x10);
        *(int32_t *)(gObjectives + 0xC) = *(int32_t *)(mLevelData + 0x14);
        *(int32_t *)(gObjectives + 0x10) = *(int32_t *)(mLevelData + 0x18);
        *(int32_t *)(gObjectives + 0x14) = *(int32_t *)(mLevelData + 0x1C);
        *(int32_t *)(gObjectives + 0x1C) = *(int32_t *)(mLevelData + 0x20);
        *(int32_t *)(gObjectives + 0x20) = *(int32_t *)(mLevelData + 0x24);
    }
    *(int16_t *)(*gPlayerCameraF8 + 0x1A0) = *(int32_t *)(gLevData + 0x8C) = mLevelData[2];
    TerrainFuckWithMyHead(gPlayerInfo[0], mLevelData + 0x44, mLevelData + 0x34, mLevelData[2]);
    JoystickCameraRequestCutToBehind(gPlayerInfo[0]);
    rec = (int16_t *)(mLevelData + 0x218);
    InterfaceCountdownReset(gFlakJacketMarker, *(int32_t *)(mLevelData + 0x28));
    sol = (int16_t *)(mLevelData + 0xB78);
    gExeTick = *(int32_t *)(mLevelData + 0x30);
    EGSMiscBitCopy(gbfHotboxOn, mLevelData + 0x154, gbfHotboxLength);
    for (i = 0; i < gLevelGameObjCount; i++) {
        gobj = gGobjArray[i];
        if (gobj != 0) {
            if (!iBitArrayTest((uint32_t *)(mLevelData + 0x178), i))
                *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) = -1;
            if (iBitArrayTest((uint32_t *)(mLevelData + 0x1C8), i))
                gobj[0x27] &= ~2;
            else
                gobj[0x27] |= 2;
        }
        if (gobj[0x26] == 2) {
            if (*sol == i) {
                SysPostMessage(0x28, 5, 0xFFFE, i, sol + 2, 0, 0, 0);
                sol += 12;
            } else
                SysPostMessage(0x28, 5, 0xFFFE, i, D_80117DBC, 0, 0, 0);
        } else if (*rec == i) {
            SysPostMessage(0x28, 5, 0xFFFE, i, rec + 2, rec + 1, 0, 0);
            rec += 4;
        } else
            SysPostMessage(0x28, 5, 0xFFFE, i, &D_80122028, &D_80122028, 0, 0);
    }
    for (i = 0; i < gNPCGeneratorCount; i++)
        generatorInfo[i * 8] = ((uint16_t *)(mLevelData + 0x54))[i];
    for (i = 0; i < 1; i++)
        sf3_save_word_2728[i] = ((int32_t *)(mLevelData + 0x1868))[i];
    gLevData2[0x2C] = mLevelData[0x2168];
    ScriptRestore((int32_t *)(mLevelData + 0x186C));
    TerrainReplaceVram(mLevelData + 0x2170);
    gTerrainFog = *(int32_t *)(mLevelData + 0x216C);
    return 1;
}
