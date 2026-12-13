/* SF3 retail BIN/TITLE2.OVL +0x68D4: Title2Function_068D4 (1,644 bytes), the setup slot of the TITLE2 mode-table entry at 0x8015CEC4
 * (setup 0x80157224, update Title2Function_07BFC, leave Title2Function_07E3C). Written for SF3 from the retail disassembly.
 * The assembler pads its .text to 1,648 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

typedef struct SfMpSprite {
    uint8_t unknown00[0x14];
    uint8_t r, g, b;
    uint8_t unknown17[44 - 0x17];
} SfMpSprite;

typedef struct SfMpColour {
    uint8_t r, g, b, a;
} SfMpColour;

typedef struct SfTitle2Data {
    uint8_t unknown0000[0x8004];
    int32_t windows[7];
    int32_t texts[4];
    uint8_t unknown8030[0x17CE8 - 0x8030];
    int32_t plasmaSpeed;
    uint8_t unknown17CEC[0x1C4F0 - 0x17CEC];
    SfMpSprite arenaSprites[10];
    SfMpSprite modelSprites[12];
    uint8_t unknown1C8B8[0x1CB78 - 0x1C8B8];
    SfMpSprite missionSprites[5];
    uint8_t unknown1CC54[0x1D048 - 0x1CC54];
    SfMpSprite levelSprites[6];
} SfTitle2Data;

/* Title2Function_068D4: multiplayer match-setup screen. Records the three sound volumes (MenuCallee_8008F4F4 channels 0-2) in the
 * option bytes 0x8012D739..B, opens the four caption windows (Model, Mission, Level, Arena) in mData windows 3/0/1/2 with their text ids,
 * runs Title2Function_06704, opens \MPTITLE2.HOG into the work block at D_8015D1F4 and sets the plasma speed to 4096, then creates the
 * 12 model, 10 arena (ARENA0n/ARENAn.TIM), 5 mission and 6 difficulty (MGDIFFn.TIM) sprites with the white D_801511A0 tint at their
 * fixed screen positions and closes the HOG. */
void Title2Function_068D4(void)
{
    extern SfTitle2Data *mData;
    extern int16_t POSITION[];
    extern SfMpColour D_801511A0;
    extern uint8_t title2Option_8012D739, D_8012D73A, D_8012D73B;
    extern char D_80151198[], D_801511A4[], D_801511AC[], D_801511B4[], D_801511BC[];
    extern char D_801511CC[], D_801511D4[], D_801511E4[], D_801511F0[];
    extern char *D_8015C728[12];
    extern char *D_8015C758[5];
    extern uint8_t *D_8015D1F4;
    extern uint8_t MenuCallee_8008F4F4(int32_t channel);
    extern void Title2Function_06704(void);
    extern int32_t sf3_hog_open_with_buffer(const char *name, uint32_t parameter, SfAddress *hog, uint8_t *buffer, uint32_t size);
    extern void sf3_hog_close(SfAddress *hog);
    extern uint32_t EGSHogGetBlockByName(SfAddress hog, const char *name, void *output);
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureLoad(void *texture);
    extern void EGSTextureCreateSprite(void *texture, SfMpSprite *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureSetSpriteTransparency(SfMpSprite *sprite, int32_t on);
    uint8_t *texture[12];
    SfMpColour colour = D_801511A0;
    char name[24];
    SfAddress hog;
    int32_t window;
    int32_t i;
    SfMpSprite *sprite;
    int32_t x = POSITION[0];
    int32_t y = POSITION[1];
    int32_t modelX = x + 0x32;
    int32_t modelY = y - 2;
    int32_t arenaX = x + 0x1F;
    int32_t arenaY = y - 0x53;
    int32_t missionX = x - 0x78;
    int32_t missionY = y - 0x41;
    int32_t levelX = x - 0x78;
    int32_t levelY = y + 0x11;

    title2Option_8012D739 = MenuCallee_8008F4F4(0);
    D_8012D73A = MenuCallee_8008F4F4(1);
    D_8012D73B = MenuCallee_8008F4F4(2);
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 10);
    window = TextAddWindow(-8, 56, 180, 20);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->windows[3] = window;
    mData->texts[3] = TextAddString(window, D_801511A4, -1, 0);
    window = TextAddWindow(-180, -9, 180, 20);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->windows[0] = window;
    mData->texts[0] = TextAddString(window, D_801511AC, -1, 0);
    window = TextAddWindow(-180, 74, 180, 20);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->windows[1] = window;
    mData->texts[1] = TextAddString(window, D_801511B4, -1, 0);
    window = TextAddWindow(-7, -26, 180, 20);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->windows[2] = window;
    mData->texts[2] = TextAddString(window, D_80151198, -1, 0);
    Title2Function_06704();
    sf3_hog_open_with_buffer(D_801511BC, 0, &hog, D_8015D1F4, 0x29810);
    mData->plasmaSpeed = 4096;
    for (i = 0; i < sizeof(D_8015C728) / sizeof(D_8015C728[0]); i++) {
        sprintf(name, D_801511CC, D_8015C728[i]);
        EGSHogGetBlockByName(hog, name, texture);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        sprite = &mData->modelSprites[i];
        EGSTextureCreateSprite(texture, sprite, modelX, modelY, 0, 0);
        sprite->r = colour.r;
        sprite->g = colour.g;
        sprite->b = colour.b;
        EGSTextureSetSpriteTransparency(sprite, 1);
    }
    for (i = 0; i < 10; i++) {
        sprintf(name, i < 9 ? D_801511D4 : D_801511E4, i + 1);
        EGSHogGetBlockByName(hog, name, texture);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        sprite = &mData->arenaSprites[i];
        EGSTextureCreateSprite(texture, sprite, arenaX, arenaY, 0, 0);
        sprite->r = colour.r;
        sprite->g = colour.g;
        sprite->b = colour.b;
        EGSTextureSetSpriteTransparency(sprite, 1);
    }
    for (i = 0; i < sizeof(D_8015C758) / sizeof(D_8015C758[0]); i++) {
        sprintf(name, D_801511CC, D_8015C758[i]);
        EGSHogGetBlockByName(hog, name, texture);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        sprite = &mData->missionSprites[i];
        EGSTextureCreateSprite(texture, sprite, missionX, missionY, 0, 0);
        sprite->r = colour.r;
        sprite->g = colour.g;
        sprite->b = colour.b;
        EGSTextureSetSpriteTransparency(sprite, 1);
    }
    for (i = 0; i < 6; i++) {
        sprintf(name, D_801511F0, i + 1);
        EGSHogGetBlockByName(hog, name, texture);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        sprite = &mData->levelSprites[i];
        EGSTextureCreateSprite(texture, sprite, levelX, levelY, 0, 0);
        sprite->r = colour.r;
        sprite->g = colour.g;
        sprite->b = colour.b;
        EGSTextureSetSpriteTransparency(sprite, 1);
    }
    sf3_hog_close(&hog);
    DrawSync(0);
}



