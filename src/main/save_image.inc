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
    uint8_t sol[SAVE_SLOT_COUNT][SAVE_PLAYER_BYTES];
    uint8_t player[SAVE_PLAYER_BYTES];
    uint8_t level[SAVE_LEVEL_BYTES];
} SfSaveImage;
typedef struct SfGameOptionFlags {
    uint32_t pad0 : 9;
    uint32_t flag9 : 1;
    uint32_t flag10 : 1;
    uint32_t flag11 : 1;
    uint32_t pad12 : 20;
} SfGameOptionFlags;

extern uint8_t mSolData[SAVE_SLOT_COUNT][SAVE_PLAYER_BYTES];
extern uint8_t mPlayerData[];
extern uint8_t mLevelData[];
extern int32_t gJoyMap[8];
extern SfGameOptionFlags gGameOptionFlags;
extern int32_t gAmbientLight;
extern int16_t gScreenOffset[2];
extern uint8_t gDifficultyHard;
extern int32_t gSaveTimer;
