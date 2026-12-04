/* SF3 retail BIN/MENU.OVL +0x7C94 and +0x7E20, linked as one 1344-byte .text.
 * iMenuTextFinallyHere: counterpart name from the SF2 SYPHON.MAP, ported from
 * the SF2 reconstruction in src/recovered/overlay_menu_ovlb7.c (MIT).
 * SF3 copies 776 words from interface offset 0x6C74, sets up 120 strings,
 * places the font at 0x3BA0 and asks query text 76 (SF2: 700, 0x5F9C, 118,
 * 0x3288 and 75).
 * MenuFunction_07E20 is named by its MENU.OVL file offset; it allocates the
 * menu work area, streams the menu HOG block with iMenuTextFinallyHere as the
 * completion callback, and builds the text windows, frame lines and plasma. */
#include "sf2/recovered.h"

void iMenuTextFinallyHere(void)
{
    struct SF2Font16 {
        uint32_t word[4];
    };
    extern uint8_t gInterface[];
    extern char *mMenuStringTable[];
    extern int32_t mMainMenuWindow;
    extern struct SF2MenuEntry12 {
        int32_t value;
        char **text;
        int32_t *string;
    } mMainMenuEntries[];
    extern uint8_t gMultiPlayerFlag;
    extern int32_t mMenuMode;
    extern uint32_t mMenuChangeTime;
    extern struct SF2SelectionRect {
        int16_t target[4];
        int16_t current[4];
        int16_t step[4];
    } mSelectionRect;
    extern void iMenuSetupTextPointers(int32_t count, char **table, uint8_t *base);
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, struct SF2Font16 *font);
    extern void TextSetStringSpeed(int32_t string, int32_t speed);
    extern void iMenuStop(void);
    extern void iMenuQuery(int32_t text, int32_t a, int32_t b, void (*callback)(void));
    extern void iMenuAbortGame(void);
    extern void iChangeMain(int32_t item);
    extern int32_t TextStringLength(int32_t string, int32_t on);
    uint8_t *base = (uint8_t *)*(SfAddress *)(gInterface + 0x21c);
    struct SF2Font16 *font = (struct SF2Font16 *)(base + 0x3ba0);
    struct SF2MenuEntry12 *entry;
    uint32_t i;
    EGSMiscMemcpy(base, base + 0x6c74, 776);
    iMenuSetupTextPointers(120, mMenuStringTable, base);
    entry = mMainMenuEntries;
    for (i = 0; i < 6; i++, entry++) {
        *entry->string = TextAddString(mMainMenuWindow, *entry->text, -1, font);
        if (*entry->string == -1) {
            iMenuStop();
            break;
        }
        TextSetStringSpeed(*entry->string, 2048);
        font += TextStringLength(*entry->string, 1);
    }
    if (gMultiPlayerFlag) {
        mMenuMode = 5;
        iMenuQuery(76, 2, 0, iMenuAbortGame);
    } else {
        mSelectionRect.current[0] = 4160;
        mSelectionRect.current[1] = 640;
        mSelectionRect.current[2] = 0;
        mSelectionRect.current[3] = 704;
        iChangeMain(0);
    }
    mMenuChangeTime = gSystemTick[0] + 1;
}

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

void MenuFunction_07E20(void)
{
    extern uint8_t gInterface[];
    extern char *gLevelNames[];
    extern int16_t MenuShort_8012E2C4;
    extern uint8_t *MenuGlobal_80122720;
    extern int32_t mMenuWindowB0;
    extern int32_t mMainMenuWindow;
    extern int32_t mMenuWindowB8;
    extern int32_t mMenuWindowBC;
    extern char D_80146D7C[];
    extern char D_80146D8C[];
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

    base = EGSDisplayPacketAreaMalloc(0x1eebc);
    ((SfMenuIfaceView *)gInterface)->menu = (SfAddress)base;
    sprintf(name, D_80146D7C, gLevelNames[MenuShort_8012E2C4]);
    header = LevelGetMenuHogHeader();
    *(uint32_t *)(base + 0x6c70) = header;
    OpenHogForStreaming(name, (SfHogSectorHeaderView *)header);
    StreamHogBlock(D_80146D8C, (SfAddress)(base + 0x6c74), 0x17000, -1,
                   (SfAddress)iMenuTextFinallyHere);
    *(int32_t *)(base + 0x1e28c) = 0;
    TextSpriteInitialize(base + 0x3ba0, 46);
    TextSpriteInitialize(base + 0x3e80, 410);
    TextSpriteInitialize(base + 0x5820, 25);
    TextActivateAllWindows(0);
    mMenuWindowB0 = TextAddWindow(-140, -91, 165, 168);
    mMainMenuWindow = TextAddWindow(65, 12, 90, 100);
    mMenuWindowBC = TextAddWindow(44, -80, 109, 70);
    mMenuWindowB8 = TextAddWindow(-140, 80, 165, 10);
    TextSetWindowColor(mMenuWindowB0, 110, 130, 200);
    TextSetWindowColor(mMenuWindowBC, 110, 130, 200);
    TextSetWindowColor(mMainMenuWindow, 110, 130, 200);
    TextSetWindowJustification(mMainMenuWindow, 0);
    TextSetWindowMini(mMenuWindowBC, 1);
    TextSetWindowJustification(mMenuWindowB8, 0);
    lines = base + 0x69d0;
    for (row = 0, top = 10, bottom = 21; row < 6; top += 16, row++, bottom += 16) {
        for (i = 0; i < 4; i++) {
            xy0 = ((i & 2) ? 155 : 65) | (((i & 2) ? bottom : top) << 16);
            xy1 = ((i & 1) ? 155 : 65) | ((!(i & 1) ? bottom : top) << 16);
            EGSDisplayBuildLineF(lines + (i + row * 4) * 24, 0x00c8826e, xy0, xy1);
        }
    }
    DrawSync(0);
    StoreImage(D_80146988, base + 0x1e2b0);
    plasma = (SfMenuPlasma *)(base + 0x1e6b0);
    PlasmaInitPalette(4, D_80146978);
    PlasmaInit(plasma, 16, 64, 26);
    plasma->b4 = 8;
    plasma->b6 = 4;
    plasma->b5 = 32;
    plasma->b7 = 32;
    plasma->mode |= 2;
    plasma->speed = 4075;
    sprite = base + 0x6c10;
    MenuPlasmaCallee_800C5168(plasma, sprite, 1, 1);
    *(uint32_t *)(sprite + 12) = 0x2c604040;
    sprite[15] |= 2;
    ((SfMenuSpriteView *)sprite)->h4 = 2;
    *(uint16_t *)(sprite + 6) = 1;
    EGSDisplayAddPoly(MenuGlobal_80122720, sprite);
}
