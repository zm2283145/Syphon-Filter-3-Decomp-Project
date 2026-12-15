enum { SAVE_ITEM_COUNT = 40, SAVE_MIN_HEALTH = 10 };

typedef struct SfSaveVitals {
    uint8_t unknown00[6];
    uint16_t armor;
    int16_t health;
} SfSaveVitals;

typedef struct SfSaveWord {
    uint8_t bytes[4];
} SfSaveWord;

/* The first two words and the item array are copied both ways from +0x3C
 * in the live player info. Their individual bit meanings are not known. */
typedef struct SfPlayerState {
    int32_t word3C, word40;
    SfSaveWord items[SAVE_ITEM_COUNT];
} SfPlayerState;

typedef struct SfPlayerSave {
    uint16_t health, armor;
    uint8_t weapon;
    uint8_t pad[3];
    int32_t word3C, word40;
    SfSaveWord items[SAVE_ITEM_COUNT];
} SfPlayerSave;

extern SfAddress gPlayerInfo[];
extern SfPlayerSave mPlayerData;
extern int16_t gSysInfo[];
extern uint8_t mLevelData[];
