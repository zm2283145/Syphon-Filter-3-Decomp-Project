#ifdef SF_PS1_MATCHING
#define MultiPlayerResetHitpoints SF3FOG_Arena1SetupObject_518
#define MovementGobjResetPeek SF3FOG_Arena1ResetObject_58C
#define mLastSpawnID sf3_fog_arena1_word_1190
#define arenaSetReferenceAnim sf3_fog_arena1_native_call_160E8
#define arenaAllowSliding sf3_fog_arena1_native_call_920DC
#endif

typedef struct {
    uint8_t reserved[6];
    int16_t armor, health;
    uint8_t reserved0A[4];
    int16_t half0E;
} ArenaVitals;

typedef struct {
    uint8_t reserved[0xF8];
    void **camera;
    uint8_t reservedFC[0x568 - 0xFC];
    int32_t resetSlots[3];
} ArenaPlayerInfo;

typedef struct {
    uint8_t reserved[8];
    void *animation;
    uint8_t *view;
    uint8_t reserved10[4];
    uint32_t *flags;
    ArenaVitals *vitals;
    uint8_t reserved1C[4];
    ArenaPlayerInfo *info;
} ArenaPlayer;
