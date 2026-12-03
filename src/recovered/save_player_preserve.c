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