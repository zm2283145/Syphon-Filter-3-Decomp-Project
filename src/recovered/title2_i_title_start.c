/* SF3 retail BIN/TITLE2.OVL +0x2458: iTitleStart (776 bytes), the TITLE2 twin of TITLE iTitleStart. The assembler pads its .text to 784 (8 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iTitleStart (TITLE2): as TITLE iTitleStart, but clears gGameOptionFlags to 255, allocates the larger multiplayer work area (0x46D34 bytes; mData sits at +0x29810 of it, the block base kept in D_8015D1F4), has no per-language mode keys and clears the TITLE2 frame buffers (1296, 1296 and 1128 bytes). Written for SF3 from the retail disassembly. */
typedef struct SfTitlePlasma {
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
} SfTitlePlasma;

typedef struct SfTitleData {
    SfAddress text;
    uint8_t unknown0004[0x8004 - 0x4];
    int32_t windows[7];
    uint8_t unknown8020[0x8098 - 0x8020];
    uint8_t font[0x9A7C - 0x8098];
    int32_t state;
    uint8_t unknown9A80[0x9A98 - 0x9A80];
    uint8_t sprites[0x9CE0 - 0x9A98];
    uint8_t hogBuffer[0x17CE0 - 0x9CE0];
    SfTitlePlasma plasma;
} SfTitleData;

typedef struct SfTitleCorner {
    uint32_t tag;
    uint16_t h4;
    uint16_t h6;
    uint8_t unknown8[7];
    uint8_t flags;
    int32_t xy[4];
} SfTitleCorner;

/* A HOG object: EGSHogOpen_Common allocates it with EGSMemMalloc(8) and stores the header address in its first word. */
typedef struct SfTitleHog {
    SfAddress header;
    uint32_t unknown4;
} SfTitleHog;

typedef struct SfTitleModeKey {
    uint8_t key;
    uint8_t unknown1[23];
} SfTitleModeKey;

void iTitleStart(void)
{
    extern SfTitleData *mData;
    extern int32_t mTitleModeStackDepth;
    extern uint8_t gGameOptionFlags;
    extern uint8_t *D_8015D1F4;
    extern char D_80150EB8[];
    extern char D_80150EC8[];
    extern char *D_8015E708[];
    extern SfTitleCorner mTitleSelectionCorners[];
    extern int32_t mTitleSelection[];
    extern int32_t D_8015D228[];
    extern int32_t D_8015D738[];
    extern int32_t D_8015DC48[];
    extern uint8_t D_80150E28[];
    extern uint8_t *EGSDisplayPacketAreaMalloc(int32_t size);
    extern void iTitleInit(SfTitleData *data);
    extern uint32_t EGSHogGetBlockByName(SfTitleHog *hog, const char *name, uint32_t *output);
    extern void iSetupTextPointers(int32_t count, char **table, SfAddress base);
    extern void TitleCallee_80148240(void);
    extern void PlasmaInitPalette(int32_t count, uint8_t *keys);
    extern void PlasmaInit(SfTitlePlasma *plasma, int32_t width, int32_t height, int32_t type);
    SfTitleHog hog;
    SfAddress file;
    uint8_t *base;
    uint8_t *buffer;
    int32_t window;
    int32_t i;
    SfTitleData *data;
    SfTitlePlasma *plasma;
    SfTitleCorner *corner;
    int32_t *xy;
    int32_t *wh;

    InitStreamRequests();
    InterfaceForceOff(0, 0);
    mTitleModeStackDepth = 0;
    gGameOptionFlags = 255;
    base = EGSDisplayPacketAreaMalloc(0x46D34);
    D_8015D1F4 = base;
    mData = (SfTitleData *)(base + 0x29810);
    iTitleInit(mData);
    buffer = mData->hogBuffer;
    EGSFileOpen(D_80150EB8, &file);
    EGSHogOpen_Common(file, 0, 0, buffer, 0xE000);
    hog.header = (SfAddress)buffer;
    EGSHogGetBlockByName(&hog, D_80150EC8, (uint32_t *)mData);
    iSetupTextPointers(156, D_8015E708, mData->text);
    TitleCallee_80148240();
    window = TextAddWindow(-114, -38, 220, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->windows[0] = window;
    TextSpriteInitialize(mData->sprites, 20);
    for (i = 0; i < 2; i++) {
        corner = &mTitleSelectionCorners[i];
        EGSDisplayBuildPoly4F((uint8_t *)corner, i == 0 ? 0x5A3228 : 0x325A28, 0, 0, 0, 0);
        corner->h4 = 1;
        corner->h6 = 1;
        corner->flags |= 2;
        EGSDisplayAddPoly((uint8_t *)gTextCamera, (uint8_t *)corner);
    }
    xy = mTitleSelection;
    for (i = 0; i < 6; i++) {
        wh = xy + 1;
        wh[i * 2] = 0;
        xy[i * 2] = 0;
    }
    TextSpriteInitialize(mData->font, 410);
    data = mData;
    plasma = &data->plasma;
    EGSMiscMemset((uint32_t *)D_8015D228, 0, 1296);
    EGSMiscMemset((uint32_t *)D_8015D738, 0, 1296);
    EGSMiscMemset((uint32_t *)D_8015DC48, 0, 1128);
    PlasmaInitPalette(4, D_80150E28);
    PlasmaInit(plasma, 16, 64, 26);
    data->plasma.b4 = 8;
    data->plasma.b6 = 4;
    data->plasma.b5 = 32;
    data->plasma.b7 = 32;
    plasma->mode |= 2;
    data->plasma.speed = 4075;
}
