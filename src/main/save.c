/* SF3 unit: save_sol_state | SaveReturnToSOL SaveSOLState */
#include "sf3/recovered.h"

/* SaveReturnToSOL/SaveSOLState: ported from the SF2 matched source (save_player_virginal.c) with SF3's 0xB0-byte start-of-level slots and 0x2C-byte player block. Names and globals from the SF2 SYPHON.MAP. Compiled with gcc-2.7.2-cdk. */

/* SF3 saves 40 items per player record, so each start-of-level slot is 0xB0 bytes and the
   live player data block is 0x2C bytes (SF2: 0x98 / 0x26). */
void SaveReturnToSOL(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mPlayerData[];
    extern uint8_t mSolData[];
    extern void EGSMiscMemcpy(void *dest, const void *source, uint32_t size);
    EGSMiscMemcpy(mPlayerData, mSolData + gSysInfo * 0xB0, 0x2C);
}

void SaveSOLState(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mPlayerData[];
    extern uint8_t mSolData[];
    extern void EGSMiscMemcpy(void *dest, const void *source, uint32_t size);
    EGSMiscMemcpy(mSolData + gSysInfo * 0xB0, mPlayerData, 0x2C);
}
/* SF3 unit: save_eol | SaveEOL */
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
/* SF3 unit: save_player_preserve | SavePlayerPreserve */
#include "sf3/recovered.h"

/* SavePlayerPreserve: name and globals from the SF2 SYPHON.MAP counterpart (same size 248, beside SaveSOLState); layout shared with the matched SavePlayerRestore (SF3: 40 items). Health is raised to at least 10 before saving. Compiled with gcc-2.7.2-psx. */

/* Counterpart of SavePlayerRestore (same SF3 player-save layout: 40 items, 0x2C-byte block). */
int32_t SavePlayerPreserve(void)
{
    typedef struct { uint8_t b[4]; } SfSaveWord;
    typedef struct { uint16_t health; uint16_t armor; uint8_t weapon; uint8_t pad[3]; int32_t a; int32_t b; SfSaveWord items[40]; } SfPlayerSave;
    typedef struct { int32_t a; int32_t b; SfSaveWord items[40]; } SfPlayerState;
    extern SfAddress gPlayerInfo[];
    extern SfPlayerSave mPlayerData;
    extern int16_t gSysInfo[];
    extern uint8_t mLevelData[];
    extern uint8_t SaveIsPlayerVirginal(void);
    extern void SaveSOLState(void);
    uint8_t *player = (uint8_t *)gPlayerInfo[0];
    uint8_t *info = *(uint8_t **)(player + 0x20);
    SfPlayerState *state;
    SfPlayerSave *save = &mPlayerData;
    int32_t i;
    state = (SfPlayerState *)(info + 0x3C);
    if (*(int16_t *)(*(uint8_t **)(player + 0x18) + 8) < 10)
        *(int16_t *)(*(uint8_t **)(player + 0x18) + 8) = 10;
    save->health = *(uint16_t *)(*(uint8_t **)(player + 0x18) + 8);
    mPlayerData.armor = *(uint16_t *)(*(uint8_t **)(player + 0x18) + 6);
    mPlayerData.weapon = *(int32_t *)(info + 0xE4);
    mPlayerData.a = *(int32_t *)(info + 0x3C);
    mPlayerData.b = *(int32_t *)(info + 0x40);
    for (i = 0; i < 40; i++)
        save->items[i] = state->items[i];
    mLevelData[0] = gSysInfo[0];
    if (SaveIsPlayerVirginal())
        SaveSOLState();
    return 1;
}
/* SF3 unit: save_player_restore | SavePlayerRestore */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/save_player_restore.c, SF2 retail 0x800AD35C); names from the SF2 SYPHON.MAP. */

int32_t SavePlayerRestore(void)
{
    typedef struct { uint8_t b[4]; } SfSaveWord;
    typedef struct { uint16_t health; uint16_t armor; uint8_t weapon; uint8_t pad[3]; int32_t a; int32_t b; SfSaveWord items[40]; } SfPlayerSave;
    typedef struct { int32_t a; int32_t b; SfSaveWord items[40]; } SfPlayerState;
    extern SfAddress gPlayerInfo[];
    extern SfPlayerSave mPlayerData;
    extern uint8_t gWeaponInfo[];
    extern int16_t gSysInfo[];
    extern uint8_t mLevelData[];
    extern void WeaponSelect(uint8_t *, int32_t, int32_t);
    extern void WeaponReplace(uint8_t *);
    extern void PlayerCASInit(uint8_t *, int32_t);
    uint8_t *player = (uint8_t *)gPlayerInfo[0];
    uint8_t *info = *(uint8_t **)(player + 0x20);
    SfPlayerState *state;
    SfPlayerSave *save = &mPlayerData;
    int32_t i;
    *(uint16_t *)(*(uint8_t **)(player + 0x18) + 8) = save->health;
    *(uint16_t *)(*(uint8_t **)(player + 0x18) + 6) = mPlayerData.armor;
    state = (SfPlayerState *)(info + 0x3C);
    *(int32_t *)(info + 0x3C) = mPlayerData.a;
    *(int32_t *)(info + 0x40) = mPlayerData.b;
    for (i = 0; i < 40; i++)
        state->items[i] = save->items[i];
    WeaponSelect(player, save->weapon, 0);
    WeaponReplace(player);
    PlayerCASInit(player, (*(uint32_t *)(gWeaponInfo + *(int32_t *)((uint8_t *)state + 0xA8) * 0x24 + 0xC) >> 27) & 7);
    mLevelData[0] = gSysInfo[0];
    return 1;
}

/* SF3 unit: save_create_continue | SaveCreateContinue */
#include "sf3/recovered.h"

void iSaveCreateContinue(void);

uint32_t SaveCreateContinue(void)
{
    EGSDisplayQueueInterrupt((SfAddress)iSaveCreateContinue, 2, 0xe0c00000);
    return 1;
}

/* SF3 unit: i_save_create_continue | iSaveCreateContinue */
#include <stdint.h>

/* Continue snapshot callback registered by SaveCreateContinue. The SF2 prototype
 * SYPHON.MAP names its corresponding callback iSaveCreateContinue. The inverse
 * SaveRestoreContinue establishes the shared field roles; all accesses and the
 * seven objective fields below follow SF3 retail. Local names and byte views
 * describe minimum observed accesses, not complete original record layouts.
 *
 * SF1's committed objective/timer helpers provide save-lifecycle context. SF3
 * captures gExeTick directly and retains its own countdown and record layout.
 */

extern uint8_t mLevelData[];
extern uint8_t *gPlayerInfo[];
extern uint8_t gMissionFailed;
extern uint8_t **gPlayerCameraF8;
extern uint8_t *gObjectives;
extern uint8_t *gFlakJacketMarker;
extern int32_t gExeTick;
extern int32_t gLevelGameObjCount;
extern uint8_t **gGobjArray;
extern int32_t gNPCGeneratorCount;
extern uint16_t *generatorInfo;
extern uint8_t *gbfHotboxOn;
extern int32_t gbfHotboxLength;
extern int32_t sf3_save_word_2728[1];
extern uint8_t *gLevData2;
extern uint8_t D_8013A6E0[];
extern int32_t gTerrainFog;
extern int32_t gSaveContinueFlag;

extern uint32_t SaveCreateContinue(void);
extern void SavePlayerPreserve(void);
extern void ScriptSave(int32_t *data, int32_t size);
extern int32_t FriendlyGobjGetReferenceY(uint8_t *player, int32_t mode);
extern int32_t InterfaceCountdownGet(uint8_t *iface, int32_t *first, int32_t *second);
extern void SysPostMessage(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, void *a4, void *a5, uint32_t a6, uint32_t a7);
extern void EGSMiscBitCopy(uint8_t *dst, uint8_t *src, int32_t count);
extern void WeaponGetSaveInfo(int16_t *data);
extern void EGSMiscMemcpy(void *dst, void *src, uint32_t count);

static inline void iBitArraySet(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;
    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 31);
    bits[word] |= mask;
}

static inline void iBitArrayClear(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;
    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 31);
    bits[word] &= ~mask;
}

void iSaveCreateContinue(void)
{
    typedef struct { int32_t word[4]; } SaveVector;
    uint8_t *player = gPlayerInfo[0];
    uint8_t *data;
    uint8_t *gobj;
    uint8_t *position;
    int16_t *rec;
    int16_t *npc;
    int32_t objectCount, npcCount;
    int32_t i, j, countdownSecond, generatorCount;

    if (player == 0)
        return;
    data = mLevelData;
    if ((*(uint32_t *)(*(uint8_t **)(player + 0xC) + 0x104) & 0x400) == 0) {
        SaveCreateContinue();
        return;
    }
    if (gMissionFailed || *(int16_t *)(*(uint8_t **)(player + 0x18) + 8) <= 0)
        return;
    rec = (int16_t *)(data + 0x218);
    SavePlayerPreserve();
    ScriptSave((int32_t *)(data + 0x186C), 0x8FC);
    mLevelData[2] = *(uint16_t *)(*gPlayerCameraF8 + 0x1A0);
    position = *(uint8_t **)(*(uint8_t **)(player + 8) + 0xC);
    *(int32_t *)(mLevelData + 0x34) = *(int16_t *)(position + 4);
    *(int32_t *)(mLevelData + 0x38) = *(int16_t *)(position + 0xA);
    *(int32_t *)(mLevelData + 0x3C) = *(int16_t *)(position + 0x10);
    *(int32_t *)(mLevelData + 0x38) = -*(int32_t *)(mLevelData + 0x38);
    *(SaveVector *)(mLevelData + 0x44) = **(SaveVector **)(player + 0xC);
    *(int32_t *)(mLevelData + 0x48) = FriendlyGobjGetReferenceY(player, 1) + 105;
    *(int32_t *)(mLevelData + 0xC) = *(int32_t *)(gObjectives + 4);
    *(int32_t *)(mLevelData + 0x10) = *(int32_t *)(gObjectives + 8);
    *(int32_t *)(mLevelData + 0x14) = *(int32_t *)(gObjectives + 0xC);
    *(int32_t *)(mLevelData + 0x18) = *(int32_t *)(gObjectives + 0x10);
    *(int32_t *)(mLevelData + 0x1C) = *(int32_t *)(gObjectives + 0x14);
    *(int32_t *)(mLevelData + 0x20) = *(int32_t *)(gObjectives + 0x1C);
    *(int32_t *)(mLevelData + 0x24) = *(int32_t *)(gObjectives + 0x20);
    InterfaceCountdownGet(gFlakJacketMarker, (int32_t *)(data + 0x28), &countdownSecond);
    *(int32_t *)(mLevelData + 0x30) = gExeTick;
    npc = (int16_t *)(data + 0xB78);
    objectCount = 0;
    npcCount = 0;
    for (i = 0; i < gLevelGameObjCount; i++) {
        gobj = gGobjArray[i];
        if (gobj != 0) {
            if (*(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0)
                iBitArraySet((uint32_t *)(data + 0x178), i);
            else
                iBitArrayClear((uint32_t *)(data + 0x178), i);
            if (gobj[0x27] & 2)
                iBitArrayClear((uint32_t *)(data + 0x1C8), i);
            else
                iBitArraySet((uint32_t *)(data + 0x1C8), i);
        }
        if (gobj[0x26] == 2) {
            if (npcCount < 128) {
                for (j = 4; j >= 0; j--)
                    ((int32_t *)(npc + 2))[j] = 0;
                SysPostMessage(0x27, 5, 0xFFFE, i, npc + 2, 0, 0, 0);
                for (j = 0; j < 5; j++)
                    if (((int32_t *)(npc + 2))[j] != 0)
                        break;
                if (j != 5) {
                    *npc = i;
                    npc += 12;
                    npcCount++;
                }
            }
        } else if (objectCount < 300) {
            rec[1] = 0;
            *(int32_t *)(rec + 2) = 0;
            SysPostMessage(0x27, 5, 0xFFFE, i, rec + 2, rec + 1, 0, 0);
            if (rec[1] != 0 || *(int32_t *)(rec + 2) != 0) {
                *rec = i;
                rec += 4;
                objectCount++;
            }
        }
    }
    i = 0;
    generatorCount = gNPCGeneratorCount;
    *rec = -1;
    *npc = -1;
    while (i < generatorCount) {
        ((uint16_t *)(data + 0x54))[i] = generatorInfo[i * 8];
        i++;
    }
    EGSMiscBitCopy(data + 0x154, gbfHotboxOn, gbfHotboxLength);
    WeaponGetSaveInfo((int16_t *)(data + 0x1778));
    *(int16_t *)(data + 4) = gLevelGameObjCount;
    *(int16_t *)(data + 6) = objectCount;
    *(int16_t *)(data + 8) = npcCount;
    *(int16_t *)(data + 0xA) = gNPCGeneratorCount;
    for (i = 0; i < 1; i++)
        ((int32_t *)(data + 0x1868))[i] = sf3_save_word_2728[i];
    data[0x2168] = gLevData2[0x2C];
    EGSMiscMemcpy(data + 0x2170, D_8013A6E0, 16);
    *(int32_t *)(data + 0x216C) = gTerrainFog;
    gSaveContinueFlag = 1;
}

/* SF3 unit: save_restore_continue | SaveRestoreContinue */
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

/* SF3 unit: save_prepare_memory_card_save | SavePrepareMemoryCardSave */
#include "sf3/recovered.h"

/* SavePrepareMemoryCardSave: SYPHON.MAP name by position (SF2 order: after SaveRestoreContinue, before SaveVerifyData).
 * Builds the memory-card image: version 3, the saved options (pad map, display flags, ambient light level, volumes,
 * stereo, difficulty, continue flag, screen offset, timer), the 39 start-of-level slots, the player data and the
 * level data, then an xor and a sum checksum over the image; returns the image size. Mirror of SaveMemoryCardLoaded;
 * option field names are authored, gGameOptionFlags and gSaveContinueFlag are guessed names. */
typedef struct SfSaveOptions {
    uint32_t flag0 : 1;
    uint32_t stereo : 1;
    uint32_t cont : 1;
    uint32_t flag3 : 1;
    uint32_t flag4 : 1;
    uint32_t pad5 : 3;
    uint32_t light : 6;
    uint32_t hard : 1;
    uint32_t pad15 : 1;
    uint8_t volume[3];
    uint8_t joy[8];
    uint8_t pad_0d;
    int16_t screen_x;
    int16_t screen_y;
    uint8_t pad_12[2];
    int32_t timer;
} SfSaveOptions;
typedef struct SfSaveImage {
    int32_t version;
    SfSaveOptions options;
    uint8_t sol[39][176];
    uint8_t player[176];
    uint8_t level[1];
} SfSaveImage;
typedef struct SfGameOptionFlags {
    uint32_t pad0 : 9;
    uint32_t flag9 : 1;
    uint32_t flag10 : 1;
    uint32_t flag11 : 1;
    uint32_t pad12 : 20;
} SfGameOptionFlags;

extern uint8_t mSolData[39][176];
extern uint8_t mPlayerData[];
extern uint8_t mLevelData[];
extern int32_t gJoyMap[8];
extern SfGameOptionFlags gGameOptionFlags;
extern int32_t gAmbientLight;
extern int16_t gScreenOffset[2];
extern uint8_t gDifficultyHard;
extern int32_t gSaveTimer;
extern int32_t gSaveContinueFlag;
extern int32_t SysSoundGetStereoFlag(void);

int32_t SavePrepareMemoryCardSave(uint8_t *data)
{
    uint32_t check_xor = 0;
    uint32_t check_sum = 0;
    SfSaveImage *save = (SfSaveImage *)data;
    int32_t i;
    uint32_t *word;
    uint32_t *end;

    save->version = 3;
    for (i = 0; i < 8; i++) {
        save->options.joy[i] = gJoyMap[i];
    }
    save->options.flag0 = gGameOptionFlags.flag9;
    save->options.flag3 = gGameOptionFlags.flag10;
    save->options.flag4 = gGameOptionFlags.flag11;
    for (i = 0; i < 39; i++) {
        EGSMiscMemcpy(save->sol[i], mSolData[i], 44);
    }
    EGSMiscMemcpy(save->player, mPlayerData, 44);
    EGSMiscMemcpy(save->level, mLevelData, 2156);
    save->options.light = gAmbientLight;
    save->options.volume[0] = SysSoundGetMasterVolume(0);
    save->options.volume[1] = SysSoundGetMasterVolume(1);
    save->options.volume[2] = SysSoundGetMasterVolume(2);
    save->options.stereo = SysSoundGetStereoFlag();
    save->options.hard = gDifficultyHard;
    save->options.cont = gSaveContinueFlag;
    save->options.screen_x = gScreenOffset[0];
    save->options.screen_y = gScreenOffset[1];
    save->options.timer = gSaveTimer;
    end = (uint32_t *)((uint8_t *)save + 15736);
    for (word = (uint32_t *)save; word < end; word++) {
        check_sum += *word;
        check_xor ^= *word;
    }
    *(uint32_t *)((uint8_t *)save + 15736) = check_xor;
    *(uint32_t *)((uint8_t *)save + 15740) = check_sum;
    return 15744;
}
/* SF3 unit: save_verify | SaveVerifyData */
#include "sf3/recovered.h"

uint32_t SaveVerifyData(const uint32_t *data)
{
    register uint32_t sum __asm__("$6") = 0;
    register uint32_t checksum __asm__("$5");
    const uint32_t *end = data + 0xf5e;
    register uint32_t expected __asm__("$3");
    register uint32_t result __asm__("$2");
    __asm__("" : "=r"(sum) : "0"(sum));
    checksum = 0;
    while (data < end) {
        uint32_t value = *data++;
        sum += value;
        checksum ^= value;
    }
    expected = *data++;
    result = 0;
    if (expected == checksum) {
        result = *data == sum;
    }
    return result;
}

/* SF3 unit: save_memory_card_loaded | SaveMemoryCardLoaded */
#include "sf3/recovered.h"

/* SF3 MAIN 0x800B0BE0 (516 bytes). SaveMemoryCardLoaded: SF2 prototype SYPHON.MAP name (0x800A8FD8; follows SaveVerifyData
 * in both images, opcode-shape ratio 0.858) and the same references as the SF2 routine (mSolData, mPlayerData,
 * mLevelData, gJoyMap, gScreenOffset, gDifficultyHard, gSaveTimer, SysSoundSetMasterVolume, SysSoundSetStereoFlag).
 * Own SF3 reconstruction: main-b's draft (agents/_wip/main-b/save_memory_card_loaded_7diff.c), closed by match-main
 * with the retail tail order (difficulty, screen x/y, timer, continue flag, then the level byte as the return value)
 * and gp-relative gSaveTimer. Accepts a loaded memory-card image (version 3; SaveVerifyData is called without an
 * argument, as in retail where a0 still holds the image), copies the 39 start-of-level slots, the player data and the
 * level data out of it and applies the saved options (pad map, display flags, ambient light level, volumes, stereo,
 * screen offset, difficulty, timer, continue flag); unlike SF2 it returns the current level instead of calling
 * SysChangeLevel. Option field names are authored; gGameOptionFlags (0x8012D6B4) and gSaveContinueFlag (0x8012236C)
 * are guessed names. */
typedef struct SfSaveOptions {
    uint32_t flag0 : 1;
    uint32_t stereo : 1;
    uint32_t cont : 1;
    uint32_t flag3 : 1;
    uint32_t flag4 : 1;
    uint32_t pad5 : 3;
    uint32_t light : 6;
    uint32_t hard : 1;
    uint32_t pad15 : 1;
    uint8_t volume[3];
    uint8_t joy[8];
    uint8_t pad_0d;
    int16_t screen_x;
    int16_t screen_y;
    uint8_t pad_12[2];
    int32_t timer;
} SfSaveOptions;
typedef struct SfSaveImage {
    int32_t version;
    SfSaveOptions options;
    uint8_t sol[39][176];
    uint8_t player[176];
    uint8_t level[1];
} SfSaveImage;
typedef struct SfGameOptionFlags {
    uint32_t pad0 : 9;
    uint32_t flag9 : 1;
    uint32_t flag10 : 1;
    uint32_t flag11 : 1;
    uint32_t pad12 : 20;
} SfGameOptionFlags;

extern uint8_t mSolData[39][176];
extern uint8_t mPlayerData[];
extern uint8_t mLevelData[];
extern int32_t gJoyMap[8];
extern SfGameOptionFlags gGameOptionFlags;
extern int32_t gAmbientLight;
extern int16_t gScreenOffset[2];
extern uint8_t gDifficultyHard;
extern int32_t gSaveTimer;
extern int32_t gSaveContinueFlag;
extern void SysSoundSetMasterVolume(int32_t channel, int32_t volume);
extern void SysSoundSetStereoFlag(int32_t stereo);

int32_t SaveMemoryCardLoaded(SfSaveImage *save)
{
    SfSaveOptions *options;
    int32_t i;
    int32_t light;
    uint8_t level;

    if (save->version != 3) {
        return 0;
    }
    if (!((uint8_t (*)(void))SaveVerifyData)()) {
        return 0;
    }
    for (i = 0; i < 39; i++) {
        EGSMiscMemcpy(mSolData[i], save->sol[i], 44);
    }
    EGSMiscMemcpy(mPlayerData, save->player, 44);
    EGSMiscMemcpy(mLevelData, save->level, 2156);
    options = &save->options;
    for (i = 0; i < 8; i++) {
        gJoyMap[i] = options->joy[i];
    }
    gGameOptionFlags.flag9 = options->flag0;
    gGameOptionFlags.flag10 = options->flag3;
    gGameOptionFlags.flag11 = options->flag4;
    light = options->light;
    gAmbientLight = (light << 16) + (light << 8) + light;
    SysSoundSetMasterVolume(0, options->volume[0]);
    SysSoundSetMasterVolume(1, options->volume[1]);
    SysSoundSetMasterVolume(2, options->volume[2]);
    SysSoundSetStereoFlag(options->stereo);
    gDifficultyHard = options->hard;
    gScreenOffset[0] = options->screen_x;
    gScreenOffset[1] = options->screen_y;
    gSaveTimer = options->timer;
    gSaveContinueFlag = options->cont;
    return mLevelData[0];
}

/* SF3 unit: save_get_highest_level | SaveGetHighestLevel */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/save_player_virginal.c, SF2 retail 0x800AE288); names from the SF2 SYPHON.MAP. */

uint32_t SaveGetHighestLevel(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mLevelData[];
    if (gSysInfo < 0x13 && gSysInfo >= mLevelData[1]) {
        mLevelData[1] = gSysInfo;
    }
    return mLevelData[1];
}

/* SF3 unit: save_is_player_virginal | SaveIsPlayerVirginal */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/save_player_virginal.c, SF2 retail 0x800AE2D4); names from the SF2 SYPHON.MAP. */

int32_t SaveIsPlayerVirginal(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mSolData[];
    return *(uint16_t *)(mSolData + gSysInfo * 0xB0) == 0;
}

/* SF3 unit: save_clear_data | SaveClearData */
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
