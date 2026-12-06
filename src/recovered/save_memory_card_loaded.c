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
