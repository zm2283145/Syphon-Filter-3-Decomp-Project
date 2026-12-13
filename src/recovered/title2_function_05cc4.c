/* SF3 retail BIN/TITLE2.OVL +0x5CC4 (runtime 0x80156614): Title2Function_05CC4 (2,500 bytes), multiplayer match-setup joystick
   handler (confirm, cancel/teardown, up/down window select, left/right value change). Written for SF3 from the retail disassembly.
   FORCED (see the config row's forced_match): the three right-press stores of firstPlayer/model/arena go through the held
   choices pointer with integer address arithmetic (MP_INFO_FROM_CHOICES). Retail addresses them as -0x88/-0x44/-0x8 off the
   &choices register; plain 'gMpGameInfo.x = v' stores are emitted absolute because gcc 2.7.2 cse's path from the function top
   (PATHLENGTH 10) ends at the switch tree. Best natural form: 48 aligned diff lines (2,492/2,500 bytes). */#include <stdint.h>

typedef struct MatchSelectionView {
    char name[8];
    uint8_t firstPlayer;
    uint8_t unknown01[0x43];
    uint8_t model;
    uint8_t unknown45[0x3B];
    uint8_t arena;
    uint8_t unknown81[7];
    uint8_t choices[10][5];
} MatchSelectionView;
typedef struct SfMpSprite {
    uint8_t unknown00[0x14];
    uint8_t r, g, b;
    uint8_t unknown17[0x28 - 0x17];
    int32_t handle;
} SfMpSprite;

typedef struct SfTitle2Data {
    uint8_t unknown0000[0x1C4F0];
    SfMpSprite arenaSprites[10];
    SfMpSprite modelSprites[12];
    uint8_t unknown1C8B8[0x1CB78 - 0x1C8B8];
    SfMpSprite missionSprites[5];
    uint8_t unknown1CC54[0x1D048 - 0x1CC54];
    SfMpSprite levelSprites[6];
} SfTitle2Data;

extern MatchSelectionView gMpGameInfo;
extern char **D_8015C774, **D_8015C77C, **D_8015C780, **D_8015C784;
extern int32_t D_8015C76C, D_8015D1FC, titleSelectedLevel;
extern uint32_t gCheatInfo, mMpArenasUnlocked;
extern int16_t D_80121B70, D_80121B72, D_80121B74;
extern int8_t titleFlagB_80121B79;
extern int32_t D_80121BC0, D_801223B8, mTitleMode;
extern SfTitle2Data *mData;
extern char *D_8015C728[12];
extern char *D_8015C758[5];
extern void *gTextCamera;
extern void iKillCursor(int32_t);
extern void iStartFirstLevel(int32_t);
extern void Title2Function_01C0C(void);
extern char *strcpy(char *, const char *);
extern void InterfaceForceOff(int32_t, int32_t);
extern void EGSDisplayDeleteSprite(void *, SfMpSprite *);
extern void EGSDeviceGraphicsClearScreen(int32_t);
extern void Title2Shutdown_2760(void);
extern void SysPlaySong(int32_t, int32_t, int32_t, int32_t);
extern void Title2Function_05A98(char *);
extern void Title2Function_059F4(int32_t, int32_t);
extern void Title2SelectWindow_5980(int32_t);

/* FORCED: integer address arithmetic - recover the gMpGameInfo record from the held choices pointer (choices is at +0x90) so the
   stores are addressed off the same register as retail; written plainly they assemble absolute. */
#define MP_INFO_FROM_CHOICES(c) ((MatchSelectionView *)((uint8_t *)(c) - 0x90))

void Title2Function_05CC4(uint32_t pressed)
{
    auto inline uint32_t BitArrayTest(uint32_t *bits, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bits, int32_t index)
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
        return bits[word] & mask;
    }
    uint32_t firstPlayer = gMpGameInfo.firstPlayer;
    int32_t arena = gMpGameInfo.arena;
    uint32_t model = gMpGameInfo.model;
    uint8_t (*choices)[5] = gMpGameInfo.choices;
    int32_t limit = choices[arena][model];
    int32_t i;
    SfMpSprite *sprite;

    if (BitArrayTest(&pressed, 6)) {
        char *playerName = gMpGameInfo.name;
        if (model == 1 && !BitArrayTest(&gCheatInfo, 15))
            {
                SysPlaySong(5, 0, 0, 0);
                return;
            }
        if (!BitArrayTest(&mMpArenasUnlocked, arena))
            {
                SysPlaySong(5, 0, 0, 0);
                return;
            }
        if (limit < D_8015C76C)
            {
                SysPlaySong(5, 0, 0, 0);
                return;
            }
        iKillCursor(0);
        titleSelectedLevel = arena + 19;
        iStartFirstLevel(1);
        Title2Function_01C0C();
        D_80121B70 = model;
        D_80121B74 = 0;
        D_80121B72 = D_8015C76C;
        strcpy(playerName, D_8015C728[firstPlayer]);
        SysPlaySong(5, 2, 0, 0);
        return;
    }
    if (BitArrayTest(&pressed, 4)) {
        iKillCursor(0);
        InterfaceForceOff(0, 0);
        for (i = 0; i < sizeof(D_8015C728) / sizeof(D_8015C728[0]); i++) {
            sprite = &mData->modelSprites[i];
            if (sprite->handle)
                EGSDisplayDeleteSprite(gTextCamera, sprite);
        }
        for (i = 0; i < 10; i++) {
            sprite = &mData->arenaSprites[i];
            if (sprite->handle)
                EGSDisplayDeleteSprite(gTextCamera, sprite);
        }
        for (i = 0; i < sizeof(D_8015C758) / sizeof(D_8015C758[0]); i++) {
            sprite = &mData->missionSprites[i];
            if (sprite->handle)
                EGSDisplayDeleteSprite(gTextCamera, sprite);
        }
        for (i = 0; i < 6; i++) {
            sprite = &mData->levelSprites[i];
            if (sprite->handle)
                EGSDisplayDeleteSprite(gTextCamera, sprite);
        }
        SysPlaySong(5, 0, 0, 0);
        EGSDeviceGraphicsClearScreen(0);
        D_801223B8 = 0;
        Title2Shutdown_2760();
        mTitleMode = 20;
        D_80121BC0 = 0;
        titleFlagB_80121B79 = 0;
        return;
    }
    if (pressed & 0xF000) {
        if (BitArrayTest(&pressed, 14)) {
            if (D_8015D1FC == 1 && limit < D_8015C76C)
                {
                    SysPlaySong(5, 0, 0, 0);
                    return;
                }
            if (D_8015D1FC == 2 && !BitArrayTest(&mMpArenasUnlocked, arena))
                {
                    SysPlaySong(5, 0, 0, 0);
                    return;
                }
            if (D_8015D1FC == 0 && model == 1 && !BitArrayTest(&gCheatInfo, 15))
                {
                    SysPlaySong(5, 0, 0, 0);
                    return;
                }
            D_8015D1FC = (D_8015D1FC + 1) % 4;
        } else if (BitArrayTest(&pressed, 12)) {
            if (D_8015D1FC == 1 && limit < D_8015C76C)
                {
                    SysPlaySong(5, 0, 0, 0);
                    return;
                }
            if (D_8015D1FC == 2 && !BitArrayTest(&mMpArenasUnlocked, arena))
                {
                    SysPlaySong(5, 0, 0, 0);
                    return;
                }
            if (D_8015D1FC == 0 && model == 1 && !BitArrayTest(&gCheatInfo, 15))
                {
                    SysPlaySong(5, 0, 0, 0);
                    return;
                }
            if (--D_8015D1FC < 0)
                D_8015D1FC = 3;
        } else if (BitArrayTest(&pressed, 13)) {
            switch (D_8015D1FC) {
            case 3:
                firstPlayer = (firstPlayer + 1) % 12;
                MP_INFO_FROM_CHOICES(choices)->firstPlayer = firstPlayer;
                Title2Function_05A98(D_8015C77C[firstPlayer]);
                break;
            case 0:
                model = (model + 1) % 5;
                MP_INFO_FROM_CHOICES(choices)->model = model;
                Title2Function_05A98(D_8015C784[model]);
                Title2Function_059F4(arena, model);
                break;
            case 1:
                if (D_8015C76C >= 4)
                    D_8015C76C = 0;
                else if (D_8015C76C == 3)
                    D_8015C76C = limit == 5 ? 5 : 4;
                else
                    D_8015C76C++;
                Title2Function_05A98(D_8015C780[D_8015C76C]);
                break;
            case 2:
                arena = (arena + 1) % 10;
                MP_INFO_FROM_CHOICES(choices)->arena = arena;
                Title2Function_05A98(D_8015C774[arena]);
                Title2Function_059F4(arena, model);
                break;
            }
        } else if (BitArrayTest(&pressed, 15)) {
            switch (D_8015D1FC) {
            case 3:
                firstPlayer--;
                if ((int32_t)firstPlayer < 0)
                    firstPlayer = 11;
                gMpGameInfo.firstPlayer = firstPlayer;
                Title2Function_05A98(D_8015C77C[firstPlayer]);
                break;
            case 0:
                model--;
                if ((int32_t)model < 0)
                    model = 4;
                gMpGameInfo.model = model;
                Title2Function_05A98(D_8015C784[model]);
                Title2Function_059F4(arena, model);
                break;
            case 1:
                if (D_8015C76C == 0)
                    D_8015C76C = limit == 5 ? 5 : 4;
                else if (D_8015C76C >= 4)
                    D_8015C76C = 3;
                else
                    D_8015C76C--;
                Title2Function_05A98(D_8015C780[D_8015C76C]);
                break;
            case 2:
                arena--;
                if (arena < 0)
                    arena = 9;
                gMpGameInfo.arena = arena;
                Title2Function_05A98(D_8015C774[arena]);
                Title2Function_059F4(arena, model);
                break;
            }
        }
        SysPlaySong(5, 2, 0, 0);
        Title2SelectWindow_5980(D_8015D1FC);
    }
}
