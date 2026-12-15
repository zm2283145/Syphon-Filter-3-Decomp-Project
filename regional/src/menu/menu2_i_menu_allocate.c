/* PAL member of src/recovered/menu2_i_menu_text_finally_here.c, adapted from SF2 overlay_menu_ovlb7.c (MIT). */
#include "sf2/recovered.h"

extern void iMenuTextFinallyHere(void);

typedef struct SfMenuIfaceView {
    uint8_t pad[0x21c];
    SfAddress menu;
} SfMenuIfaceView;

typedef struct SfMenuSpriteView {
    uint8_t pad[4];
    uint16_t h4;
} SfMenuSpriteView;

typedef struct SfMenuPlasma {
    uint32_t type : 8;
    uint32_t flag : 1;
    uint32_t mode : 7;
    uint32_t width : 8;
    uint32_t height : 8;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    int32_t speed;
} SfMenuPlasma;

void iMenuAllocate(void)
{
    extern uint8_t gInterface[];
    extern char *gLevelNames[];
    extern int16_t MenuShort_8012E2C4;
    extern uint8_t *MenuGlobal_80122720;
    extern int32_t mMenuWindowB0;
    extern int32_t mMainMenuWindow;
    extern int32_t mMenuWindowB8;
    extern int32_t mMenuWindowBC;
    extern char D_80146D34[];
    extern char D_80146D44[];
    extern uint8_t D_80146988[];
    extern uint8_t D_80146978[];
    extern uint8_t *EGSDisplayPacketAreaMalloc(uint32_t size);
    extern void TextActivateAllWindows(int32_t on);
    extern void StoreImage(void *rect, void *data);
    extern void PlasmaInitPalette(int32_t count, void *keys);
    extern void PlasmaInit(SfMenuPlasma *plasma, int32_t width, int32_t height, int32_t type);
    extern void MenuPlasmaCallee_800C5168(SfMenuPlasma *plasma, uint8_t *sprite,
                                          int32_t a, int32_t b);
    char name[32];
    uint8_t *base;
    uint8_t *lines;
    SfMenuPlasma *plasma;
    uint8_t *sprite;
    uint32_t header;
    uint32_t row;
    int32_t i;
    int32_t top;
    int32_t bottom;
    uint32_t xy0;
    uint32_t xy1;

    base = EGSDisplayPacketAreaMalloc((0x1eebc + SF3_PAL_MENU_DELTA_B));
    ((SfMenuIfaceView *)gInterface)->menu = (SfAddress)base;
    sprintf(name, D_80146D34, gLevelNames[MenuShort_8012E2C4]);
    header = LevelGetMenuHogHeader();
    *(uint32_t *)(base + (0x6c70 + SF3_PAL_MENU_DELTA_B)) = header;
    OpenHogForStreaming(name, (SfHogSectorHeaderView *)header);
    StreamHogBlock(D_80146D44, (SfAddress)(base + (0x6c74 + SF3_PAL_MENU_DELTA_B)), 0xc000, -1,
                   (SfAddress)iMenuTextFinallyHere);
    *(int32_t *)(base + (0x1e28c + SF3_PAL_MENU_DELTA_B)) = 0;
    TextSpriteInitialize(base + (0x3ba0 + SF3_PAL_MENU_DELTA_A), PAL_LABEL_COUNT);
    TextSpriteInitialize(base + (0x3e80 + PAL_ENTRY_SHIFT), PAL_ENTRY_COUNT);
    TextSpriteInitialize(base + (0x5820 + PAL_INSTRUCTION_SHIFT), PAL_INSTRUCTION_COUNT);
    TextActivateAllWindows(0);
    mMenuWindowB0 = TextAddWindow(-140, -91, 165, 168);
    mMainMenuWindow = TextAddWindow(PAL_MENU_X, 12, PAL_MENU_WIDTH, 100);
    mMenuWindowBC = TextAddWindow(44, -80, 109, 70);
    mMenuWindowB8 = TextAddWindow(-140, 80, 165, 10);
    TextSetWindowColor(mMenuWindowB0, 110, 130, 200);
    TextSetWindowColor(mMenuWindowBC, 110, 130, 200);
    TextSetWindowColor(mMainMenuWindow, 110, 130, 200);
    TextSetWindowJustification(mMainMenuWindow, 0);
    TextSetWindowMini(mMenuWindowBC, 1);
    TextSetWindowJustification(mMenuWindowB8, 0);
    lines = base + (0x69d0 + SF3_PAL_MENU_DELTA_B);
    for (row = 0, top = 10, bottom = 21; row < 5; top += 16, row++, bottom += 16) {
        for (i = 0; i < 4; i++) {
            xy0 = ((i & 2) ? PAL_MENU_X + PAL_MENU_WIDTH : PAL_MENU_X) | (((i & 2) ? bottom : top) << 16);
            xy1 = ((i & 1) ? PAL_MENU_X + PAL_MENU_WIDTH : PAL_MENU_X) | ((!(i & 1) ? bottom : top) << 16);
            EGSDisplayBuildLineF(lines + (i + row * 4) * 24, 0x00c8826e, xy0, xy1);
        }
    }
    DrawSync(0);
    StoreImage(D_80146988, base + (0x1e2b0 + SF3_PAL_MENU_DELTA_B));
    plasma = (SfMenuPlasma *)(base + (0x1e6b0 + SF3_PAL_MENU_DELTA_B));
    PlasmaInitPalette(4, D_80146978);
    PlasmaInit(plasma, 16, 64, 26);
    plasma->b4 = 8;
    plasma->b6 = 4;
    plasma->b5 = 32;
    plasma->b7 = 32;
    plasma->mode |= 2;
    plasma->speed = 4075;
    sprite = base + (0x6c10 + SF3_PAL_MENU_DELTA_B);
    MenuPlasmaCallee_800C5168(plasma, sprite, 1, 1);
    *(uint32_t *)(sprite + 12) = 0x2c604040;
    sprite[15] |= 2;
    ((SfMenuSpriteView *)sprite)->h4 = 2;
    *(uint16_t *)(sprite + 6) = 1;
    EGSDisplayAddPoly(MenuGlobal_80122720, sprite);
}
