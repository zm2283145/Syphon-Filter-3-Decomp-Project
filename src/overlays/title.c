/* SF3 unit: title_movie_done | iTitleMovieDone */
#include "sf3/recovered.h"

/* Named by the SF2 prototype caller; these SF3 targets are role bindings. */
extern void sf3_title_screen_done_role(void);
extern void sf3_title_push_mode_role(uint32_t mode);

void iTitleMovieDone(void)
{
    sf3_title_screen_done_role();
    sf3_title_push_mode_role(12);
}

/* SF3 unit: title_function_00944 | AnimateLevel AnimateMemCardScreen TitleFunction_00944 iSetSelection */
#include "sf3/recovered.h"

/* AnimateMemCardScreen (TITLE +0x560, 488 bytes) and AnimateLevel (+0x748, 508 bytes) precede TitleFunction_00944 (+0x944, 64 bytes, which dispatches to them) and iSetSelection (+0x984, 220 bytes) in this source: the 1,280-byte .text is exactly the retail allocation 0x560-0xA60. */
/* SF3 port of SF2 src/recovered/title_overlay_sf3_title2.c (AnimateMemCardScreen, SF2 637040a). SF3 interface lines at gInterface+0xCCC/+0xCE4 (SF2 +0xCC8/+0xCE0; the known +4 interface shift) and the frame packets at mData+0x17CE0 (SF2 +0x19CB4). Renamed SF2-address labels: D_8014BA70->D_80150A58, D_80157388->D_80157650, D_801578F8->D_80157FB0, D_80157E68->D_80158910, TitleCallee_800621C4->TitleCallee_80064664, TitleCallee_800623B8->TitleCallee_80064858. */
uint8_t AnimateMemCardScreen(uint8_t start, int32_t step)
{
    extern int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *object);
    extern uint8_t *gInterface;
    extern uint8_t *mData;
    extern uint8_t D_80150A58[];
    extern uint32_t D_80157650[];
    extern uint32_t D_80157FB0[];
    extern uint32_t D_80158910[];
    extern void TitleCallee_80064664(int32_t kind, void *style, uint32_t *frame, uint32_t *line,
                                     uint8_t *packets);
    extern void TitleCallee_80064858(uint32_t *line, int32_t cols, int32_t rows, int32_t x,
                                     int32_t y, int32_t dx, int32_t dy, int32_t w, int32_t h);
    extern void InterfaceAnimateBorder(int32_t step, int32_t total, uint32_t *frame,
                                       uint32_t *line);
    extern void InterfaceAnimateGrid(int32_t step, int32_t cols, int32_t rows, uint32_t *line);
    uint8_t *iface = gInterface;
    uint8_t *line = iface + 3276;

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            TitleCallee_80064664(13, D_80150A58, D_80157650, D_80157FB0, mData + 0x17CE0);
            TitleCallee_80064858(D_80158910, 20, 10, -124, 120, -42, 58, 5, 6);
            EGSDisplayBuildLineF(line, 0xB4645A, 0x440080, 0x440080);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
            line = iface + 3300;
            EGSDisplayBuildLineF(line, 0xB4645A, 0x370080, 0x440080);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
        } else {
            EGSDisplayDeletePoly(gTextCamera, line);
            line = iface + 3300;
            EGSDisplayDeletePoly(gTextCamera, line);
        }
    } else {
        *(uint32_t *)(iface + 3292) = ((128 - step * 139 / 12) & 0xFFFF) | 0x440000;
    }
    InterfaceAnimateBorder(step, 13, D_80157650, D_80157FB0);
    InterfaceAnimateGrid(step, 20, 10, D_80158910);
    return 1;
}

/* SF3 port of SF2 src/recovered/overlay_sweep_round9.c (AnimateLevel, SF2 637040a). SF3 interface lines at gInterface+0xCCC/+0xCE4 (SF2 +0xCC8/+0xCE0; the known +4 interface shift) and the frame packets at mData+0x17CE0 (SF2 +0x19CB4). Renamed SF2-address labels: D_8014BC88->D_80150AC8, D_80157388->D_80157650, D_801578F8->D_80157FB0, D_80157E68->D_80158910, TitleCallee_800621C4->TitleCallee_80064664, TitleCallee_800623B8->TitleCallee_80064858. */
/* AnimateLevel: Title level-select panel animation: builds or deletes the two frame lines and animates the border and grid. */
uint8_t AnimateLevel(uint8_t start, int32_t step)
{
    extern int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *object);
    /* gInterface read as a one-element array (retail keeps its address in a saved register). */
    extern uint8_t *interface[] __asm__("gInterface");
    extern uint8_t *mData;
    extern uint8_t D_80150AC8[];
    extern uint32_t D_80157650[];
    extern uint32_t D_80157FB0[];
    extern uint32_t D_80158910[];
    extern void TitleCallee_80064664(int32_t kind, void *style, uint32_t *frame, uint32_t *line,
                                     uint8_t *packets);
    extern void TitleCallee_80064858(uint32_t *line, int32_t cols, int32_t rows, int32_t x,
                                     int32_t y, int32_t dx, int32_t dy, int32_t w, int32_t h);
    extern void InterfaceAnimateBorder(int32_t step, int32_t total, uint32_t *frame,
                                       uint32_t *line);
    extern void InterfaceAnimateGrid(int32_t step, int32_t cols, int32_t rows, uint32_t *line);
    uint8_t *line = interface[0] + 0xCCC;
    uint8_t *iface = line - 0xCCC;

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            TitleCallee_80064664(14, D_80150AC8, D_80157650, D_80157FB0, mData + 0x17CE0);
            TitleCallee_80064858(D_80158910, 16, 18, -90, 102, -95, 88, 5, 6);
            iface = interface[0];
            line = iface + 0xCCC;
            EGSDisplayBuildLineF(line, 0xB4645A, 0x61FF99, 0x61FF99);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
            line = iface + 0xCE4;
            EGSDisplayBuildLineF(line, 0xB4645A, 0x58FF99, 0x61FF99);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
        } else {
            EGSDisplayDeletePoly(gTextCamera, line);
            line = iface + 0xCE4;
            EGSDisplayDeletePoly(gTextCamera, line);
        }
    } else {
        *(int32_t *)(iface + 0xCDC) = ((-103 - (-(step * 116) / 12)) & 0xFFFF) | 0x610000;
    }
    InterfaceAnimateBorder(step, 14, D_80157650, D_80157FB0);
    InterfaceAnimateGrid(step, 16, 18, D_80158910);
    return 1;
}

// SYM titleMode_8015741C=0x8015741C
// SYM TitleCallee_80150EB0=0x80150EB0
// SYM TitleCallee_80151098=0x80151098
extern int32_t titleMode_8015741C;
extern uint8_t TitleCallee_80150EB0(uint8_t value, int32_t step);
extern uint8_t TitleCallee_80151098(uint8_t value, int32_t step);

uint8_t TitleFunction_00944(uint8_t value, int32_t step)
{
    switch (titleMode_8015741C) {
    case 9:
        return TitleCallee_80151098(value, step);
    default:
        return TitleCallee_80150EB0(value, step);
    }
}

/* iSetSelection (TITLE +0x984, 220 bytes): moved here unchanged from src/recovered/title_i_set_selection.c so the group's .text is the whole retail allocation. */
void iSetSelection(int32_t index, int32_t x, int32_t y, int32_t w, int32_t h)
{
    typedef struct { int16_t x, y, w, h; } SfRect16;
    extern SfRect16 mTitleSelection[6];
    SfRect16 *current = &mTitleSelection[index];
    SfRect16 *target = &mTitleSelection[index + 2];
    SfRect16 *step = &mTitleSelection[index + 4];
    ((int32_t *)target)[0] = ((x << 6) & 0xFFFF) | (y << 22);
    ((int32_t *)target)[1] = ((w << 6) & 0xFFFF) | (h << 22);
    step->x = (target->x - current->x) / 8;
    step->y = (target->y - current->y) / 8;
    step->w = (target->w - current->w) / 8;
    step->h = (target->h - current->h) / 8;
}

/* SF3 unit: title_i_run_selection | iRunSelection */
/* SF3 TITLE +0xA60: ported from SF2 src/recovered/overlay_sweep_round9.c (iRunSelection) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* iRunSelection: Steps each selection-rectangle edge towards its target and writes the four corner coordinates. */
void iRunSelection(int32_t index)
{
    typedef struct SfTitleSelRect {
        int16_t c[4];
    } SfTitleSelRect;
    typedef struct SfTitleSelCorners {
        uint8_t unknown_00[16];
        int32_t xy[4];
    } SfTitleSelCorners;
    typedef struct SfTitleSelection {
        SfTitleSelRect current[2];
        SfTitleSelRect target[2];
        SfTitleSelRect step[2];
    } SfTitleSelection;
    extern SfTitleSelection mTitleSelection;
    extern SfTitleSelCorners mTitleSelectionCorners[];
#define SF_ABS(v) ((v) < 0 ? -(v) : (v))
    SfTitleSelRect *current = &mTitleSelection.current[index];
    SfTitleSelRect *target = &mTitleSelection.target[index];
    SfTitleSelRect *step = &mTitleSelection.step[index];
    SfTitleSelCorners *corners;
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;

    if (SF_ABS(step->c[0]) > SF_ABS(current->c[0] - target->c[0])) {
        current->c[0] = target->c[0];
        step->c[0] = 0;
    } else {
        current->c[0] += step->c[0];
    }
    if (SF_ABS(step->c[1]) > SF_ABS(current->c[1] - target->c[1])) {
        current->c[1] = target->c[1];
        step->c[1] = 0;
    } else {
        current->c[1] += step->c[1];
    }
    if (SF_ABS(step->c[2]) > SF_ABS(current->c[2] - target->c[2])) {
        current->c[2] = target->c[2];
        step->c[2] = 0;
    } else {
        current->c[2] += step->c[2];
    }
    if (SF_ABS(step->c[3]) > SF_ABS(current->c[3] - target->c[3])) {
        current->c[3] = target->c[3];
        step->c[3] = 0;
    } else {
        current->c[3] += step->c[3];
    }
    x = current->c[0] >> 6;
    y = current->c[1] >> 6;
    w = current->c[2] >> 6;
    h = current->c[3] >> 6;
    corners = &mTitleSelectionCorners[index];
    corners->xy[0] = (x & 0xffff) | (y << 16);
    corners->xy[1] = ((x + w) & 0xffff) | (y << 16);
    corners->xy[2] = (x & 0xffff) | ((y + h) << 16);
    corners->xy[3] = ((x + w) & 0xffff) | ((y + h) << 16);
#undef SF_ABS
}

/* SF3 unit: title_i_kill_cursor | iKillCursor */
/* SF3 TITLE +0xCB0: ported from SF2 src/recovered/title_overlay_sf3_title2.c (iKillCursor) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* iKillCursor: SYPHON.MAP name; it sits 0x32C after iSetSelection in both the prototype
 * (0x801513B4) and retail (TITLE.OVL +0x16B8). Clears selection rectangle `index`, retargets it
 * with iSetSelection and steps it once with iRunSelection (prototype 0x80151164, same delta).
 * Ported from the SF3 decomp's TITLE2 source. */
void iKillCursor(int32_t index)
{
    typedef struct SfTitleSelRect {
        int16_t c[4];
    } SfTitleSelRect;
    typedef struct SfTitleSelection {
        SfTitleSelRect current[2];
        SfTitleSelRect target[2];
        SfTitleSelRect step[2];
    } SfTitleSelection;
    extern SfTitleSelection mTitleSelection;
    extern void iSetSelection(int32_t index, int32_t x, int32_t y, int32_t w, int32_t h);
    extern void iRunSelection(int32_t index);

    int32_t *xy = (int32_t *)&mTitleSelection;
    int32_t *b = &xy[index * 2];
    int32_t *wh = xy + 1;
    int32_t *a = &wh[index * 2];

    *a = 0;
    *b = 0;
    iSetSelection(index, 0, 0, 0, 0);
    iRunSelection(index);
}

/* SF3 unit: title_function_00d10 | TitleFunction_00D10 */
/* SF3 retail BIN/TITLE.OVL +0xD10: TitleFunction_00D10 (776 bytes). Exact at its own bytes; the standalone .text adds 8 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_claude_co2.c (title_01718). TitleFunction_00D10 (offset placeholder): title query windows - removes the two query windows, then builds the window set for title modes 4/7, 8 and 13. Renamed labels: D_8014BD20->D_80150B60, D_8015868C->D_8015E724, D_80158690->D_8015E728, D_80158698->D_8015E730. */
/* TitleFunction_00D10: Title query windows: removes the two title query windows, then for title modes 4/7, 8 and 13 creates the matching window set (colour, justification) from the rectangle table and adds the prompt strings. */
void TitleFunction_00D10(void)
{
    struct Rect { int32_t x; int32_t y; int32_t w; int32_t h; };
    extern uint8_t *mData;
    extern uint32_t mTitleMode;
    extern struct Rect D_80150B60[];
    extern char *D_8015E730;
    extern char *D_8015E728;
    extern char *D_8015E724;

    extern int32_t TextAddString(int32_t window, char *text, int32_t a, int32_t b);
    int32_t i;
    int32_t *rect;
    int32_t w1;
    int32_t w2;
    int32_t w4;
    int32_t w5;

    for (i = 0; i < 2; i++) {
        if (*(int32_t *)(mData + 0x9a90 + i * 4) != -1) {
            TextRemoveWindowNow(*(int32_t *)(mData + 0x9a90 + i * 4));
            *(int32_t *)(mData + 0x9a90 + i * 4) = -1;
        }
    }
    switch (mTitleMode) {
    case 4:
    case 7:
        w1 = TextAddWindow(D_80150B60[0].x, D_80150B60[0].y, D_80150B60[0].w, D_80150B60[0].h);
        TextSetWindowColor(w1, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w1, 1);
        *(int32_t *)(mData + 0x9a90) = w1;
        TextAddString(w1, D_8015E730, -1, 0);
        TextAddString(*(int32_t *)(mData + 0x9a90), D_8015E728, -1, 0);
        break;
    case 8:
        rect = &D_80150B60[1].x;
        w2 = TextAddWindow(rect[0], rect[1], rect[2], rect[3]);
        TextSetWindowColor(w2, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w2, 1);
        *(int32_t *)(mData + 0x9a90) = w2;
        TextAddString(w2, D_8015E730, -1, 0);
        rect += 4;
        w4 = TextAddWindow(rect[0], rect[1], rect[2], rect[3]);
        TextSetWindowColor(w4, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w4, -1);
        *(int32_t *)(mData + 0x9a94) = w4;
        TextAddString(w4, D_8015E724, -1, 0);
        TextAddString(*(int32_t *)(mData + 0x9a94), D_8015E728, -1, 0);
        break;
    case 13:
        w5 = TextAddWindow(D_80150B60[3].x, D_80150B60[3].y, D_80150B60[3].w, D_80150B60[3].h);
        TextSetWindowColor(w5, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w5, -1);
        *(int32_t *)(mData + 0x9a90) = w5;
        TextAddString(w5, D_8015E728, -1, 0);
        break;
    }
}

/* SF3 unit: title_i_title_set_mode | iTitleSetMode */
/* SF3 retail BIN/TITLE.OVL +0x10B8: iTitleSetMode, a 236-byte .text.
 * No SF1/SF2 source; written from the retail disassembly in the form of the
 * matched TITLE2 iTitleSetMode (title2_i_title_set_mode.c), without the TITLE2
 * multiplayer branch. The name is the one the existing TITLE rows
 * (iTitlePushMode, iTitlePopMode) already link at 0x80151A08. */
#include "sf2/recovered.h"

typedef struct SfTitleModeDesc {
    uint8_t unknown_00[16];
    void (*leave)(void);
    uint8_t unknown_14[12];
} SfTitleModeDesc;

extern SfTitleModeDesc mTitleModeTable[];
extern int32_t mTitleMode;
extern int32_t mNewMenu;
extern int32_t mCurItem;
extern int32_t D_80158F00[4];
extern int32_t D_80158F20[4];
extern int32_t mTitleSelection[12];
extern void iRemoveWindows(void);

void iTitleSetMode(int32_t mode)
{
    int32_t i;

    if (mTitleModeTable[mTitleMode].leave != 0)
        mTitleModeTable[mTitleMode].leave();
    mTitleMode = mode;
    if (mode != 8) {
        mNewMenu = 1;
        mCurItem = 0;
    }
    if (mode == 0) {
        D_80158F00[3] = 0;
        D_80158F00[2] = 0;
        D_80158F00[1] = 0;
        D_80158F00[0] = 0;
        D_80158F20[3] = 0;
        D_80158F20[2] = 0;
        D_80158F20[1] = 0;
        D_80158F20[0] = 0;
        for (i = 0; i < 6; i++) {
            mTitleSelection[i * 2] = mTitleSelection[i * 2 + 1] = 0;
        }
    }
    iRemoveWindows();
}

/* SF3 unit: title_push_mode | iTitlePushMode */
#include "sf3/recovered.h"

// SYM mTitleMode=0x8015741C
// SYM mTitleModeDepth=0x80157420
// SYM mCurItem=0x80157424
// SYM mTitleModeStack=0x8015E590
// SYM iTitleSetMode=0x80151A08
typedef struct TitleModeStackEntry { int16_t item; int16_t mode; } TitleModeStackEntry;
extern int32_t mTitleMode;
extern int32_t mTitleModeDepth;
extern int32_t mCurItem;
extern TitleModeStackEntry mTitleModeStack[];
extern void iTitleSetMode(int32_t mode);

void iTitlePushMode(int32_t mode)
{
    if (mTitleMode != 3) {
        mTitleModeStack[mTitleModeDepth].mode = mTitleMode;
        mTitleModeStack[mTitleModeDepth++].item = mCurItem;
    }
    iTitleSetMode(mode);
}

/* SF3 unit: title_pop_mode | iTitlePopMode */
#include "sf3/recovered.h"

// SYM mTitleMode=0x8015741C
// SYM mTitleModeDepth=0x80157420
// SYM mCurItem=0x80157424
// SYM mTitleModeStack=0x8015E590
// SYM iTitleSetMode=0x80151A08
// SYM TitleCallee_801522D0=0x801522D0
typedef struct TitleModeStackEntry { int16_t item; int16_t mode; } TitleModeStackEntry;
extern int32_t mTitleMode;
extern int32_t mTitleModeDepth;
extern int32_t mCurItem;
extern TitleModeStackEntry mTitleModeStack[];
extern void iTitleSetMode(int32_t mode);
extern void TitleCallee_801522D0(void);

void iTitlePopMode(void)
{
    if (mTitleModeDepth < 2)
        return;
    if (mTitleMode != 1 && mTitleMode != 5 && mTitleMode != 7)
        TitleCallee_801522D0();
    mTitleModeDepth--;
    while (mTitleModeStack[mTitleModeDepth].mode == 5)
        mTitleModeDepth--;
    iTitleSetMode(mTitleModeStack[mTitleModeDepth].mode);
    mCurItem = mTitleModeStack[mTitleModeDepth].item;
}

/* SF3 unit: title_i_title_start | iSetupTextPointers iTitleStart */
/* SF3 retail BIN/TITLE.OVL +0x139C..+0x175C: iSetupTextPointers (148 bytes) and iTitleStart (812 bytes), linked as one 960-byte .text that is exactly the retail allocation. iSetupTextPointers is unchanged from src/recovered/title_setup_text_pointers.c (SF2 title_overlay_round39.c, MIT); that file is kept for the regional ledgers. */
#include "sf2/recovered.h"

/* iTitleStart: allocates and initialises the title work area (mData), picks the six mode keys for the current language, opens the title HOG into mData+0x9CE0 and loads its text block, builds the title text window, the two selection-corner polygons and the selection rectangles, initialises both sprite fonts, clears the three frame packet buffers and sets up the title plasma. Written for SF3 from the retail disassembly. The 8-byte HOG object type follows EGSHogOpen_Common, which allocates HOG objects with EGSMemMalloc(8) and stores the header address in the first word; only the header word is set here. */
void iSetupTextPointers(int count, char **dest, char *text)
{
    while (count-- > 0) {
        *dest = text;
        switch (*text) {
        case 0:
            count = 0;
            break;
        case '*':
            *text = 0;
            text += 3;
            break;
        default:
            while (text[2] != '*')
                text++;
            *text = 0;
            text += 5;
            break;
        }
        dest++;
    }
}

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
    char *text;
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
    extern int32_t mTitleModeDepth;
    extern SfTitleModeKey D_80156E5C[];
    extern uint8_t D_80150A48[6][2];
    extern int8_t titleByte_80122358;
    extern char D_80150BA0[];
    extern char D_80150BB0[];
    extern char *D_8015E708[];
    extern SfTitleCorner mTitleSelectionCorners[];
    extern int32_t mTitleSelection[];
    extern int32_t D_80157650[];
    extern int32_t D_80157FB0[];
    extern int32_t D_80158910[];
    extern uint8_t D_80150B40[];
    extern void *EGSDisplayPacketAreaMalloc(int32_t size);
    extern void iTitleInit(SfTitleData *data);
    extern uint32_t EGSHogGetBlockByName(SfTitleHog *hog, const char *name, uint32_t *output);
    extern void TitleCallee_80148240(void);
    extern void PlasmaInitPalette(int32_t count, uint8_t *keys);
    extern void PlasmaInit(SfTitlePlasma *plasma, int32_t width, int32_t height, int32_t type);
    SfTitleHog hog;
    SfAddress file;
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
    mTitleModeDepth = 0;
    mData = EGSDisplayPacketAreaMalloc(0x1D524);
    iTitleInit(mData);
    for (i = 0; i < sizeof(D_80150A48) / sizeof(D_80150A48[0]); i++)
        D_80156E5C[i].key = D_80150A48[i][titleByte_80122358];
    buffer = mData->hogBuffer;
    EGSFileOpen(D_80150BA0, &file);
    EGSHogOpen_Common(file, 0, 0, buffer, 0xE000);
    hog.header = (SfAddress)buffer;
    EGSHogGetBlockByName(&hog, D_80150BB0, (uint32_t *)mData);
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
    EGSMiscMemset((uint32_t *)D_80157650, 0, 2400);
    EGSMiscMemset((uint32_t *)D_80157FB0, 0, 2400);
    EGSMiscMemset((uint32_t *)D_80158910, 0, 1200);
    PlasmaInitPalette(4, D_80150B40);
    PlasmaInit(plasma, 16, 64, 26);
    data->plasma.b4 = 8;
    data->plasma.b6 = 4;
    data->plasma.b5 = 32;
    data->plasma.b7 = 32;
    plasma->mode |= 2;
    data->plasma.speed = 4075;
}

/* SF3 unit: title_stop | iTitleStop */
#include "sf3/recovered.h"

void iTitleStop(void)
{
    extern void MemCardStop(void);
    extern uint8_t mCursorPoly[2][32];
    extern uint8_t *mData;
    extern void iRemoveWindows(void);
    extern uint8_t titleStopFlag_GUESS;

    MemCardStop();
    EGSDisplayDeletePoly(gTextCamera, mCursorPoly[0]);
    EGSDisplayDeletePoly(gTextCamera, mCursorPoly[1]);
    EGSFileClose((SfAddress *)(mData + 0x18CEC));
    InterfaceForceOff(0, 1);
    iRemoveWindows();
    EGSDisplayPacketAreaFree();
    titleStopFlag_GUESS = 0;
    EGSDisplayTextOverMovies((uint8_t *)gTextCamera, 0);
}

/* SF3 unit: title_save_really_complete | iSaveReallyComplete */
#include "sf3/recovered.h"

void iSaveReallyComplete(void)
{
    extern int32_t mContinueToNextLevel;
    extern int32_t mStartLevel;
    extern int32_t mTitleMode;
    extern int16_t titleLevelIndex[];
    extern int32_t titleLevelStartState;
    extern uint8_t *mData;
    extern void iSetSelection(int, int, int, int, int);
    extern void iTitlePushMode(int);
    extern void iTitlePopMode(void);
    extern void iKillCursor(int);

    if (mContinueToNextLevel) {
        mStartLevel = titleLevelIndex[0];
        iSetSelection(0, 0, 0, 0, 0);
        titleLevelStartState = 0;
        iTitlePushMode(11);
    } else {
        *(int32_t *)(mData + 0x9A7C) = 6;
        if (mTitleMode != 8)
            iTitlePopMode();
        iKillCursor(0);
        iKillCursor(1);
    }
}

/* SF3 unit: title_card_do_retry | iCardDoRetry */
#include "sf3/recovered.h"

// SYM mData=0x8015E5F0
// SYM TitleCallee_80101E50=0x80101E50
// SYM TitleCallee_801522D0=0x801522D0
// SYM TitleCallee_8015236C=0x8015236C
// SYM iQuery=0x80152408
// SYM mQueryData=0x80156DE8
extern uint8_t *mData;
extern uint8_t *mQueryData;
extern int32_t TitleCallee_80101E50(uint8_t *a, uint8_t *b, int32_t c);
extern void TitleCallee_801522D0(void);
extern void TitleCallee_8015236C(void);
extern void iQuery(SfAddress window, int32_t a, int32_t b, int32_t c);

int32_t iCardDoRetry(void)
{
    void (*callback)(int32_t);

    if (!TitleCallee_80101E50(mData + 4, mData + 0x4004, *(int32_t *)(mData + 0x9A84)))
        return 1;
    TitleCallee_801522D0();
    if (++*(int32_t *)(mData + 0x9A80) < 10) {
        callback = *(void (**)(int32_t))(mData + 0x9A8C);
        if (callback) {
            callback(1);
            return 0;
        }
    }
    TitleCallee_8015236C();
    iQuery(*(SfAddress *)(mQueryData + 8), 1, 0, 0);
    return 0;
}

/* SF3 unit: title_open_window_a | iTitleOpenWindowA */
#include "sf3/recovered.h"

extern SfAddress titleWindow_8015E91C;
extern void TitleCallee_80152408(SfAddress window, int32_t a, int32_t b, int32_t c);

void iTitleOpenWindowA(void)
{
    TitleCallee_80152408(titleWindow_8015E91C, 1, 0, 0);
}

/* SF3 unit: title_open_window_b | iTitleOpenWindowB */
#include "sf3/recovered.h"

extern SfAddress titleWindow_8015E920;
extern void TitleCallee_80152408(SfAddress window, int32_t a, int32_t b, int32_t c);

void iTitleOpenWindowB(void)
{
    TitleCallee_80152408(titleWindow_8015E920, 1, 0, 0);
}

/* SF3 unit: title_function_01d94 | iSaveComplete */
#include "sf3/recovered.h"

// SYM TitleCallee_80151AF4=0x80151AF4
// SYM TitleCallee_801525B8=0x801525B8
// SYM TitleCallee_80152408=0x80152408
// SYM titleWindow_8015E8E8=0x8015E8E8
// SYM titleData_80152144=0x80152144
extern void TitleCallee_80151AF4(int32_t value);
extern int32_t TitleCallee_801525B8(void);
extern void TitleCallee_80152408(SfAddress window, int32_t a, int32_t b, void *c);
extern SfAddress titleWindow_8015E8E8;
extern uint8_t titleData_80152144[];

void iSaveComplete(void)
{
    TitleCallee_80151AF4(5);
    if (TitleCallee_801525B8())
        TitleCallee_80152408(titleWindow_8015E8E8, 1, 1, titleData_80152144);
}

/* SF3 unit: title_i_save_cheats | iSaveCheats */
/* SF3 retail BIN/TITLE.OVL +0x1DDC..+0x20D0: iSaveCheats (756 bytes); the assembler pads its .text to 768 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iSaveCheats (SF2 twin name): memory-card cheat save. Renamed labels: D_80157370->D_80158DC0, D_8015880C->D_8015E910, iSaveComplete->iSaveComplete, iTitleQueryString107->iTitleOpenWindowB. */
/* iSaveCheats: Memory card cheat save: when confirmed, either queues a cheat-only update of the existing settings file or (with space left) creates the settings file with default controller/option settings, copies the cheat bits into both save slots and queues the write; installs its own address as the retry callback and iSaveComplete as the success callback. */
void iSaveCheats(int32_t confirm)
{
    struct Settings {
        uint8_t joy[2][3];
        unsigned int f0 : 1;
        unsigned int f1 : 1;
        unsigned int f2 : 1;
        unsigned int f3 : 1;
        uint8_t vol0;
        uint8_t vol1;
        uint8_t vol2;
        uint8_t pad[50];
        uint8_t joyDefault[15];
    };
    extern uint8_t mSettingsExist;
    extern uint8_t *mData;
    extern int32_t titleCardFileTemplate[];
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    extern uint8_t gCheatInfo[];
    extern void iTitleOpenWindowB(void);
    extern void iSaveComplete(void);
    extern void (*mCardFailedCallback)(void);
    extern void (*mCardSuccessCallback)(void);
    extern uint8_t D_80158DC0;
    extern char *D_8015E910;

    extern void iOperationPush(int32_t op);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    struct Settings *s;
    int32_t i;
    int32_t *name;

    if (!confirm)
        return;
    if (mSettingsExist) {
        name = (int32_t *)(mData + 0x9a38);
        memcpy(name, titleCardFileTemplate, 21);
        {
            uint8_t *data = mData;

            *(int32_t *)(data + 0x9a84) = 0x80;
            *(int32_t *)(data + 0x9a88) = 0x280;
            *(void (**)(int32_t))(data + 0x9a8c) = iSaveCheats;
            EGSMiscMemcpy(data + 4, gCheatInfo, 1);
            EGSMiscMemcpy(data + 8, gCheatInfo, 1);
        }
        iOperationPush(3);
        iOperationPush(7);
        mCardFailedCallback = iTitleOpenWindowB;
    } else if (D_80158DC0 >= 15) {
        iQuery(D_8015E910, 1, 0, 0);
    } else {
        name = (int32_t *)(mData + 0x9a38);
        memcpy(name, titleCardFileTemplate, 21);
        *(int32_t *)(mData + 0x9a84) = 0x100;
        *(int32_t *)(mData + 0x9a88) = 0x200;
        *(void (**)(int32_t))(mData + 0x9a8c) = iSaveCheats;
        EGSMiscMemset((uint32_t *)(mData + 4), 0, 0x100);
        s = (struct Settings *)(mData + 4);
        for (i = 0; i < 2; i++) {
            s->joy[i][0] = 1;
            s->joy[i][1] = 1;
            s->joy[i][2] = 1;
        }
        s->f0 = 1;
        s->f1 = 0;
        s->f2 = 1;
        s->f3 = 1;
        s->vol0 = 0x7f;
        s->vol1 = 0x7f;
        s->vol2 = 0x78;
        EGSMiscMemcpy(s->joyDefault, s, 15);
        {
            uint8_t *data = mData;

            EGSMiscMemcpy(data + 0x84, gCheatInfo, 1);
            EGSMiscMemcpy(data + 0x88, gCheatInfo, 1);
        }
        iOperationPush(4);
    }
    mCardSuccessCallback = iSaveComplete;
}

/* SF3 unit: title_i_load_settings_complete | iLoadSettingsComplete */
/* SF3 retail BIN/TITLE.OVL +0x20D0..+0x2338: iLoadSettingsComplete (616 bytes); the assembler pads its .text to 624 (8 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iLoadSettingsComplete (SF2 twin): applies loaded settings when data and check copy agree; SF3 also restores the 10x5 controller settings. Renamed labels: D_8012A504->D_8012D6F8, mpOptionIndex_8012A544->mpOptionIndex_8012D738. */
/* iLoadSettingsComplete: Applies loaded settings when the data and its check copy agree (option flags, split screen, volumes, stereo, cheats); otherwise counts a retry and re-requests the load. */
void iLoadSettingsComplete(void)
{
    extern int bcmp();
    extern void SysSoundSetMasterVolume();
    extern void SysSoundSetStereoFlag();
    typedef struct {
        uint8_t pad[4];
        uint8_t o0, o1, o2, o3;
        unsigned int o4 : 8, o5 : 8, mp0 : 1, mp1 : 1, split : 1, stereo : 1, pad2 : 4, vol0 : 8;
        uint8_t vol1, vol2;
        uint8_t joy[10][5];
        uint8_t copy[0x44];
        uint8_t cheat[4];
        uint8_t cheatCopy[4];
    } Data;
    typedef struct { unsigned int pad : 9, a : 1, b : 1, c : 1, rest : 20; } Opt;
    typedef struct { unsigned char m0 : 1, m1 : 1, rest : 6; } MpOpt;
    extern uint8_t gCheatInfo[];
    extern Data *mData;
    #define GOPT (*(Opt *)&gGameOptionFlags)
    #define GOPT2 (*(Opt *)&D_8012D6F8)
    #define MPOPT (*(MpOpt *)&mpOptionIndex_8012D738)
    extern int32_t gGameOptionFlags;
    extern int32_t D_8012D6F8;
    extern uint8_t mpOptionIndex_8012D738;
    extern int8_t gSplitVertical;
    extern struct { uint8_t pad[8]; uint8_t joy[10][5]; } gControllerSettings;
    Data *d = mData;
    int32_t i, k;
    uint8_t *cheat = d->cheat;

    if (bcmp(&d->o0, d->copy, 60) == 0 && bcmp(cheat, d->cheatCopy, 4) == 0) {
        GOPT.a = d->o0;
        GOPT.b = d->o1;
        GOPT.c = d->o2;
        GOPT2.a = d->o3;
        GOPT2.b = d->o4;
        GOPT2.c = d->o5;
        MPOPT.m0 = d->mp0;
        MPOPT.m1 = d->mp1;
        gSplitVertical = d->split;
        SysSoundSetMasterVolume(0, d->vol0);
        SysSoundSetMasterVolume(1, d->vol1);
        SysSoundSetMasterVolume(2, d->vol2);
        SysSoundSetStereoFlag(d->stereo);
        {
            uint8_t *s, *q;
            i = 0;
            s = &d->o0;
            q = (uint8_t *)&gControllerSettings;
            for (; i < 10; i++) {
                uint8_t *p, *r;
                p = s + 10;
                r = q + 8;
                for (k = 0; k < 5; k++)
                    r[k] = p[k];
                s += 5;
                q += 5;
            }
        }
        EGSMiscMemcpy(gCheatInfo, cheat, 1);
        return;
    }
    if (++*(int32_t *)((uint8_t *)mData + 0x9A80) < 10) {
        (*(void (**)(int32_t))((uint8_t *)mData + 0x9A8C))(1);
    }
    #undef GOPT
    #undef GOPT2
    #undef MPOPT
}

/* SF3 unit: title_i_load_settings | iLoadSettings */
#include "sf3/recovered.h"

void iLoadSettings(int32_t start)
{
    extern uint8_t *mData;
    extern int32_t titleCardFileTemplate[];
    extern void (*mCardSuccessCallback)(void);
    extern void (*mCardFailedCallback)(void);
    extern void iOperationPush(int32_t operation);
    extern void iLoadSettingsComplete(void);
    extern void iTitleQueryString106(void);
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    if (start) {
        int32_t *name = (int32_t *)(mData + 0x9A38);
        memcpy(name, titleCardFileTemplate, 21);
        *(int32_t *)(mData + 0x9A84) = 256;
        *(int32_t *)(mData + 0x9A88) = 512;
        *(void (**)(int32_t))(mData + 0x9A8C) = iLoadSettings;
        iOperationPush(2);
        mCardSuccessCallback = iLoadSettingsComplete;
        mCardFailedCallback = iTitleQueryString106;
    }
}

/* SF3 unit: title_load_complete | iTitleLoadComplete */
#include "sf3/recovered.h"

// SYM mData=0x8015E5F0
// SYM TitleCallee_800B0B88=0x800B0B88
// SYM TitleCallee_800B0BE0=0x800B0BE0
// SYM titleLevel_80158DD0=0x80158DD0
// SYM mContinueToNextLevel=0x80157418
// SYM titleFlagA_80121B78=0x80121B78
// SYM titleFlagC_80121B7A=0x80121B7A
// SYM titleFlagB_80121B79=0x80121B79
// SYM iTitlePushMode=0x80151AF4
// SYM TitleCallee_80058EE4=0x80058EE4
// SYM iTitlePopMode=0x80151B64
// SYM iQuery=0x80152408
// SYM titleQueryWindow_8015E91C=0x8015E91C
// SYM titleQueryCallback_8015236C=0x8015236C
extern uint8_t *mData;
extern uint8_t TitleCallee_800B0B88(uint8_t *data);
extern int32_t TitleCallee_800B0BE0(uint8_t *data);
extern int32_t titleLevel_80158DD0;
extern int32_t mContinueToNextLevel;
extern uint8_t titleFlagA_80121B78;
extern uint8_t titleFlagC_80121B7A;
extern uint8_t titleFlagB_80121B79;
extern void iTitlePushMode(int32_t mode);
extern void TitleCallee_80058EE4(int32_t a, int32_t b);
extern void iTitlePopMode(void);
extern void iQuery(SfAddress window, int32_t a, int32_t b, void (*callback)(int32_t));
extern SfAddress titleQueryWindow_8015E91C;
extern void titleQueryCallback_8015236C(int32_t choice);

void iTitleLoadComplete(void)
{
    if (TitleCallee_800B0B88(mData + 4)) {
        int32_t level = TitleCallee_800B0BE0(mData + 4);
        titleLevel_80158DD0 = level;
        mContinueToNextLevel = 1;
        titleFlagA_80121B78 = 0;
        titleFlagC_80121B7A = 0;
        titleFlagB_80121B79 = 0;
        if (level < 19) {
            iTitlePushMode(11);
        } else {
            TitleCallee_80058EE4(0, 0);
            iTitlePopMode();
            iTitlePushMode(9);
        }
    } else {
        iQuery(titleQueryWindow_8015E91C, 1, 0, titleQueryCallback_8015236C);
    }
}

/* SF3 unit: title_i_load_game | iLoadGame */
#include "sf3/recovered.h"

void iLoadGame(int32_t start)
{
    extern uint8_t *mData;
    extern int32_t titleCardFileTemplate[];
    extern int32_t gSaveBufferSize;
    extern void (*mCardSuccessCallback)(void);
    extern void (*mCardFailedCallback)(void);
    extern void iOperationPush(int32_t operation);
    extern void iLoadGameComplete(void);
    extern void iTitleQueryString106(void);
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    if (start) {
        int32_t *name = (int32_t *)(mData + 0x9A38);
        memcpy(name, titleCardFileTemplate, 21);
        *(int32_t *)(mData + 0x9A84) = gSaveBufferSize;
        *(int32_t *)(mData + 0x9A88) = 512;
        *(void (**)(int32_t))(mData + 0x9A8C) = iLoadGame;
        iOperationPush(2);
        mCardSuccessCallback = iLoadGameComplete;
        mCardFailedCallback = iTitleQueryString106;
    }
}

/* SF3 unit: title_save_game_complete | iSaveGameComplete */
#include "sf3/recovered.h"

extern int32_t titleVerifyFileBuffers(void);
extern void titlePopMode(void);
extern void titleSaveCheats(int32_t enabled);

void iSaveGameComplete(void)
{
    if (titleVerifyFileBuffers()) {
        titlePopMode();
        titleSaveCheats(1);
    }
}

/* SF3 unit: title_i_save_game | iSaveGame */
#include "sf3/recovered.h"

void iSaveGame(int32_t start)
{
    extern uint8_t *mData;
    extern int32_t titleCardGameFileTemplate[];
    extern int32_t gSaveBufferSize;
    extern void (*mCardSuccessCallback)(void);
    extern void SavePrepareMemoryCardSave(uint8_t *save);
    extern void iOperationPush(int32_t operation);
    extern void iSaveGameComplete(void);
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    if (start) {
        int32_t *name = (int32_t *)(mData + 0x9A38);
        memcpy(name, titleCardGameFileTemplate, 13);
        *(int32_t *)(mData + 0x9A84) = gSaveBufferSize;
        *(int32_t *)(mData + 0x9A88) = 512;
        *(void (**)(int32_t))(mData + 0x9A8C) = iSaveGame;
        SavePrepareMemoryCardSave(mData + 4);
        iOperationPush(4);
        mCardSuccessCallback = iSaveGameComplete;
    }
}

/* SF3 unit: title_function_026e4 | TitleFunction_026E4 */
/* SF3 retail BIN/TITLE.OVL +0x26E4..+0x27F0: TitleFunction_026E4 (268 bytes); the assembler pads its .text to 272 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* TitleFunction_026E4 (SF2 twin title_0342C): converts an ASCII card title to Shift-JIS (full-width letters, digits and punctuation); returns failure for unknown characters. */
/* TitleFunction_026E4: Converts an ASCII card title to Shift-JIS (byte-swapped halfwords): letters and digits to full-width, space and % : ( ) - to their full-width forms, anything else to a space with a failure result; terminates the output. */
int32_t TitleFunction_026E4(char *s, uint16_t *out)
{
    extern int32_t strlen(const char *s);
    int32_t ok;
    int32_t i, n;
    int32_t w;

    ok = 1;
    n = strlen(s);
    for (i = 0; i < n; i++) {
        switch (s[i]) {
        case 'a' ... 'z':
            w = s[i] - 0x7DE0;
            break;
        case '0' ... '9':
        case 'A' ... 'Z':
            w = s[i] + 0x821F;
            break;
        default:
            ok = 0;
        case ' ':
            w = 0x8140;
            break;
        case '%':
            w = 0x8193;
            break;
        case ':':
            w = 0x8146;
            break;
        case '(':
            w = 0x8169;
            break;
        case ')':
            w = 0x816A;
            break;
        case '-':
            w = 0x817C;
            break;
        }
        out[i] = (w << 8) | ((uint16_t)w >> 8);
    }
    out[i] = 0;
    return ok;
}

/* SF3 unit: title_card_format | iCardFormat */
#include "sf3/recovered.h"

void iCardFormat(int proceed)
{
    extern uint8_t *mData;
    extern void iCardDo(int);
    extern int MemCardFormat(int);
    extern int iCardCheckError(int);
    extern void iTitleRestart(void);
    extern uint8_t *mQueryData;
    extern void iQuery(void *, int, int, int);

    if (proceed) {
        iCardWaitForCompletion();
        iCardDo(0);
        if ((uint8_t)iCardWaitForCompletion()) {
            if (iCardCheckError(MemCardFormat(0))) {
                *(int32_t *)(mData + 0x9A7C) = 6;
                iCardDo(1);
            }
        } else if (*(int32_t *)(mData + 0x9A7C) == 6) {
            iTitleRestart();
            iQuery(*(void **)(mQueryData + 12), 1, 0, 0);
        }
    }
}

/* SF3 unit: title_function_02954 | TitleFunction_02954 */
/* SF3 retail BIN/TITLE.OVL +0x2954..+0x2B08: TitleFunction_02954 (436 bytes); the assembler pads its .text to 448 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* TitleFunction_02954 (SF2 twin title_0369C, size differs): memory-card save of the game or settings file; restarts the title for an empty game-file name. Renamed labels: D_8014BF04->D_80150D54, D_801566F8->D_80156F38, D_801568F8->D_80157138, D_801587DC->D_8015E8E0, D_80158870->D_8015E974, func_801447C4->func_80148FC4, func_80144DA8->func_801495A8, func_8014ED7C->TitleFunction_026E4, iTitleQueryString107->iTitleOpenWindowB. */
/* TitleFunction_02954: Memory-card save: builds the card file title (game file or settings file icon), converts it with TitleFunction_026E4 (SF2 title_0342C), creates the card file and, on success, queries, writes the icon block and queues the card operations (failure callback iTitleOpenWindowB); otherwise flushes the operation queue. */
void TitleFunction_02954(int32_t go)
{
    struct CardIcon { int32_t f0; uint16_t title[1]; };
    extern uint8_t *mData;
    extern char titleCardFileTemplate[];
    extern char D_80150D54[];
    extern char *D_8015E974;
    extern char *D_8015E8E0;
    extern struct CardIcon D_80156F38;
    extern struct CardIcon D_80157138;
    extern void (*mCardFailedCallback)(void);
    extern int32_t strcmp(const char *a, const char *b);
    extern int32_t TitleFunction_026E4(char *s, uint16_t *out);
    extern uint8_t iCardWaitForCompletion(void);
    extern int32_t func_801495A8(int32_t a, uint8_t *name, int32_t blocks);
    extern int32_t iCardCheckError(int32_t err);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    extern void func_80148FC4(int32_t a, uint8_t *name, struct CardIcon *icon, int32_t b, int32_t size);
    extern void iOperationPush(int32_t op);
    extern void iOperationFlush(void);
    extern void iTitleRestart(void);
    extern void iTitleOpenWindowB(void);
    char buf[40];
    struct CardIcon *icon;
    int32_t blocks;
    int32_t err;

    if (go) {
        if (strcmp((char *)(mData + 0x9A38), titleCardFileTemplate) != 0) {
            if (strlen((char *)(mData + 0x9A44)) == 0) {
                iTitleRestart();
                return;
            }
            sprintf(buf, D_80150D54, mData + 0x9A44);
            icon = &D_80156F38;
            blocks = 2;
        } else {
            strcpy(buf, D_8015E974);
            icon = &D_80157138;
            blocks = 1;
        }
        TitleFunction_026E4(buf, icon->title);
        if (iCardWaitForCompletion()) {
            err = func_801495A8(0, mData + 0x9A38, blocks);
            if (err == 0 || iCardCheckError(err)) {
                *(int32_t *)(mData + 0x9A7C) = 0;
                iQuery(D_8015E8E0, 4, 0, 0);
                func_80148FC4(0, mData + 0x9A38, icon, 0, 0x200);
                iOperationPush(3);
                iOperationPush(7);
                mCardFailedCallback = iTitleOpenWindowB;
                *(int32_t *)(mData + 0x9A7C) = 6;
                iOperationPush(0);
            }
        }
    } else {
        iOperationFlush();
    }
}

/* SF3 unit: title_i_card_check_error | iCardCheckError */
/* SF3 retail BIN/TITLE.OVL +0x2B08..+0x2D98: iCardCheckError (656 bytes); its .text is exactly the retail allocation. */
#include "sf3/recovered.h"

/* iCardCheckError: memory-card error dispatcher; returns 1 when the error is 0 (operation done), else records the card state and shows the error's query (or runs the pending failure callback) and returns 0. */
int32_t iCardCheckError(int32_t err)
{
    extern uint8_t *mData;
    extern char **mQueryData;
    extern void (*mCardSuccessCallback)(void);
    extern void (*mCardFailedCallback)(void);
    extern uint8_t mSettingsExist;
    extern uint8_t D_80158DC0;
    extern void iOperationFlush(void);
    extern void iOperationPush(int32_t op);
    extern void iTitleRestart(void);
    extern void iQuery(char *text, int32_t a, int32_t b, void (*cb)(int32_t));
    extern void iCardWriteFile(int32_t go);
    extern void TitleFunction_02954(int32_t go);
    extern void iCardFormat(int32_t go);
    void (*cb)(void);

    if (err == 0) {
        if (*(int16_t *)(mData + 0x9A50) >= *(int16_t *)(mData + 0x9A52)) {
            cb = mCardSuccessCallback;
            mCardFailedCallback = 0;
            if (cb) {
                mCardSuccessCallback = 0;
                cb();
            }
        }
        return 1;
    }
    switch (err) {
    case 3:
        *(int32_t *)(mData + 0x9A7C) = 6;
        break;
    case 1:
        mSettingsExist = 0;
        D_80158DC0 = 0;
        *(int32_t *)(mData + 0x9A7C) = 1;
        break;
    case 2:
        mSettingsExist = 0;
        D_80158DC0 = 0;
        *(int32_t *)(mData + 0x9A7C) = 2;
        break;
    case 7:
        *(int32_t *)(mData + 0x9A7C) = 5;
        break;
    case 4:
        mSettingsExist = 0;
        D_80158DC0 = 0;
        *(int32_t *)(mData + 0x9A7C) = 4;
        break;
    case 5:
    case 6:
        break;
    default:
        *(int32_t *)(mData + 0x9A7C) = 2;
        break;
    }
    cb = mCardFailedCallback;
    if (cb) {
        mCardFailedCallback = 0;
        cb();
        return 0;
    }
    switch (err) {
    case 3:
        iOperationFlush();
        iOperationPush(1);
        break;
    case 6:
        iQuery(mQueryData[err], 2, 0, iCardWriteFile);
        break;
    case 1:
    case 2:
    case 7:
        iTitleRestart();
        iQuery(mQueryData[err], 1, 0, 0);
        break;
    case 5:
        iQuery(mQueryData[err], 2, 0, TitleFunction_02954);
        break;
    case 4:
        iQuery(mQueryData[err], 2, 0, iCardFormat);
        break;
    default:
        *(int32_t *)(mData + 0x9A7C) = 2;
        break;
    }
    return 0;
}

/* SF3 unit: title_function_02d98 | TitleFunction_02D98 */
/* SF3 retail BIN/TITLE.OVL +0x2D98..+0x2F18: TitleFunction_02D98 (384 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* TitleFunction_02D98 (SF2 twin title_03AB0): card operation dispatcher - runs card operation 0-7 and shows the operation's query text; operation 8 does nothing. Renamed labels: D_801587D4->D_8015E8D8, D_801587D8->D_8015E8DC, D_801587DC->D_8015E8E0, func_80143AF0->func_801482F0, func_80143E74->func_80148674, func_8014456C->func_80148D6C, func_801447C4->func_80148FC4, func_8014EFEC->func_801532A4. */
/* TitleFunction_02D98: Card operation dispatcher: runs card operation 0-7 (format, read directory, read/write game or settings file, save, push mode 4) and shows the operation's query text; operation 8 does nothing. */
void TitleFunction_02D98(uint32_t op)
{
    extern uint8_t *mData;
    extern char *D_8015E8D8;
    extern char *D_8015E8DC;
    extern char *D_8015E8E0;
    extern void func_801482F0(int32_t a);
    extern void func_80148674(int32_t a);
    extern void func_80148D6C(int32_t a, uint8_t *name, uint8_t *data, int32_t b, int32_t size);
    extern void func_80148FC4(int32_t a, uint8_t *name, uint8_t *data, int32_t b, int32_t size);
    extern void func_801532A4(int32_t go);
    extern void iTitlePushMode(int32_t mode);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    char *msg;
    int32_t size;

    msg = 0;
    if (op == 8)
        return;
    switch (op) {
    case 0:
        func_801482F0(0);
        break;
    case 1:
        msg = D_8015E8D8;
        func_80148674(0);
        break;
    case 2:
        size = *(int32_t *)(mData + 0x9A84);
        if (size > 0x400)
            msg = D_8015E8DC;
        func_80148D6C(0, mData + 0x9A38, mData + 4, *(int32_t *)(mData + 0x9A88), size);
        break;
    case 4:
        func_801532A4(1);
        break;
    case 3:
        msg = D_8015E8E0;
        func_80148FC4(0, mData + 0x9A38, mData + 4, *(int32_t *)(mData + 0x9A88), *(int32_t *)(mData + 0x9A84));
        break;
    case 5:
        break;
    case 6:
        iTitlePushMode(4);
        break;
    case 7:
        func_80148D6C(0, mData + 0x9A38, mData + 0x4004, *(int32_t *)(mData + 0x9A88), *(int32_t *)(mData + 0x9A84));
        break;
    }
    if (msg)
        iQuery(msg, 4, 0, 0);
}

/* SF3 unit: title_card_file_exist | iCardFileExist */
#include "sf3/recovered.h"

int32_t iCardFileExist(void)
{
    extern int32_t iCardWaitForCompletion(void);
    extern uint8_t *mData;
    extern int32_t MemCardGetDirentry(int32_t port, uint8_t *name,
                                     void *entries, int32_t *count,
                                     int32_t flags, int32_t limit);
    uint8_t entries[40];
    int32_t count;

    if (!(uint8_t)iCardWaitForCompletion())
        return 0;
    if (!MemCardGetDirentry(0, mData + 0x9A38, entries, &count, 0, 1))
        return 0;
    return count != 0;
}

/* SF3 unit: title_sf_func_8014f5ec | sf_func_8014F5EC */
/* SF3 TITLE +0x2F84: ported from SF2 src/recovered/overlay_sweep_round6.c (sf_func_8014F5EC) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8014BF80->D_80150DD0, D_80157118->D_80158F30, D_80157370->D_80158DC0, D_80157372->D_80158DC2, D_80157378->D_80158DC8. */
#include "sf2/recovered.h"

void sf_func_8014F5EC(void) {
    extern uint8_t D_80158DC0;
    extern uint8_t mNumSyphonFiles;
    extern int16_t D_80158DC2;
    extern uint8_t mSettingsExist;
    extern uint32_t D_80158DC8;
    extern uint8_t *mData;
    extern char D_80150DD0[];
    extern char titleCardGameFileTemplate[];
    extern char titleCardFileTemplate[];
    extern struct { char name[0xC]; char title[0xC]; int32_t size; uint8_t pad[0xC]; } D_80158F30[];
    extern char *strstr(const char *, const char *);
    extern int32_t MemCardGetDirentry(int32_t, char *, void *, uint32_t *, int32_t, int32_t);
    extern uint8_t iCardWaitForCompletion(void);
    extern int32_t iCardCheckError(int32_t);
#define BFS(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] |= mask_; \
    })
    uint32_t i;
    int32_t n;

    D_80158DC0 = 0;
    mNumSyphonFiles = 0;
    D_80158DC2 = 0;
    mSettingsExist = 0;
    if (!iCardWaitForCompletion()) {
        return;
    }
    if (!iCardCheckError(MemCardGetDirentry(0, D_80150DD0, D_80158F30, &D_80158DC8, 0, 0xF))) {
        return;
    }
    for (i = 0; i < D_80158DC8; i++) {
        if (strstr(D_80158F30[i].name, titleCardGameFileTemplate) == D_80158F30[i].name) {
            if (!strcmp(D_80158F30[i].name, titleCardFileTemplate)) {
                mSettingsExist = 1;
            } else {
                strcpy(D_80158F30[i].name, D_80158F30[i].title);
                BFS(&D_80158DC2, i);
                mNumSyphonFiles++;
            }
        }
        n = (D_80158F30[i].size + 0x1FFF) / 0x2000;
        D_80158F30[i].size = n;
        D_80158DC0 += n;
    }
    *(int32_t *)(mData + 0x9A7C) = 0;
}

/* SF3 unit: title_function_0316c | TitleFunction_0316C */
/* SF3 retail BIN/TITLE.OVL +0x316C..+0x3480: TitleFunction_0316C (788 bytes); the assembler pads its .text to 800 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* TitleFunction_0316C (SF2 twin title_03E84): memory-card completion handler - polls MemCardSync, pops back on errors, and per card command handles the directory read, file read (reloading the file list and settings), write and the rest through iCardCheckError. Renamed labels: func_801430A8->func_801478A8, func_8014F5EC->sf_func_8014F5EC, title_03AB0->TitleFunction_02D98. */
/* TitleFunction_0316C: Memory-card completion handler: polls MemCardSync; on an error result pops back (TitleFunction_02D98) depending on the title mode and operation depth; on completion pops the title mode for a finished query, then per card command handles the directory read (state 6 / restart / error), the file read (reloading the file list and settings), the write (failure callback) and the remaining commands through iCardCheckError. */
void TitleFunction_0316C(void)
{
    extern uint8_t *mData;
    extern int32_t mTitleMode;
    extern int32_t mQueryType;
    extern uint8_t mSettingsExist;
    extern void (*mCardFailedCallback)(void);
    extern int32_t MemCardSync(int32_t mode, uint32_t *cmd, int32_t *result);
    extern uint32_t iOperationPop(void);
    extern void TitleFunction_02D98(uint32_t op);
    extern void iTitleRestart(void);
    extern int32_t iCardCheckError(int32_t err);
    extern void iTitlePopMode(void);
    extern void sf_func_8014F5EC(void);
    extern void iLoadSettings(int32_t a);
    extern void func_801478A8(void);
    extern void iOperationFlush(void);
    uint32_t cmd;
    int32_t result;
    int32_t state;

    switch (MemCardSync(1, &cmd, &result)) {
    case 0:
        break;
    case -1:
        if (mTitleMode == 1 && mQueryType != 4)
            break;
        if (mTitleMode != 4 && mTitleMode != 7
            && *(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52)) {
            *(int32_t *)(mData + 0x9A80) = 0;
            TitleFunction_02D98(iOperationPop());
        } else
            TitleFunction_02D98(0);
        break;
    case 1:
        if (mTitleMode == 1 && mQueryType == 4
            && !(*(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52)))
            iTitlePopMode();
        switch (cmd) {
        case 1:
            if (result == 3) {
                *(int32_t *)(mData + 0x9A7C) = 6;
                TitleFunction_02D98(1);
            } else if (result == 1) {
                if (*(int32_t *)(mData + 0x9A7C) != 1) {
                    *(int32_t *)(mData + 0x9A7C) = 1;
                    iTitleRestart();
                }
            } else {
                state = *(int32_t *)(mData + 0x9A7C);
                if (state == 0)
                    iCardCheckError(result);
                else if (state == 6)
                    TitleFunction_02D98(1);
            }
            break;
        case 2:
            if (result == 3 || iCardCheckError(result)) {
                if (*(int32_t *)(mData + 0x9A7C) == 6) {
                    sf_func_8014F5EC();
                    if (mSettingsExist && mTitleMode == 0)
                        iLoadSettings(1);
                    func_801478A8();
                }
            }
            break;
        case 3:
            if (*(int32_t *)(mData + 0x9A7C) == 6)
                mCardFailedCallback = iOperationFlush;
        case 4:
            iCardCheckError(result);
            break;
        }
        break;
    }
}

/* SF3 unit: title_i_load_title_sprites | iLoadTitleSprites */
/* SF3 retail BIN/TITLE.OVL +0x3480: iLoadTitleSprites (656 bytes); its .text is exactly the retail allocation. The six-entry TIM name table it copies to the stack is checked at its retail .rdata address 0x80150E20. */
#include "sf2/recovered.h"

/* iLoadTitleSprites: loads NEW/LOAD/SEARCH/ONEPLAY/TWOPLAY/MINIGAME.TIM from the title HOG, creates and loads each texture, creates its sprite in the title menu entry at the screen position offset by POSITION, sets the entry colour to black and marks it semi-transparent. Written for SF3 from the retail disassembly (SF2 TITLE +0x4198 has the same shape, 0.933). The positions are GNU constructor expressions (one stack temporary each, as in retail). The TIM names and the 4-byte black initialiser are referenced by their retail .rdata labels (D_80150DD4..D_80150E10): with -G8 this cc1 would place such <= 8-byte literals in .sdata. */
typedef struct SfTitleTexture { uint32_t word[11]; } SfTitleTexture;
typedef struct SfTitleColor { uint8_t r, g, b, cd; } SfTitleColor;
typedef struct SfTitleXY { uint8_t x, y; } SfTitleXY;
typedef struct SfTitleEntry { uint8_t sprite[20]; SfTitleColor color; uint8_t unknown18[20]; } SfTitleEntry;
typedef struct SfTitleHog { SfAddress header; uint32_t unknown4; } SfTitleHog;
typedef struct SfTitleData {
    uint8_t unknown0000[0x9BD8];
    SfTitleEntry entries[6];
    uint8_t hogBuffer[0xE000];
} SfTitleData;

extern int16_t POSITION[];

#define iTitleXY(px, py) ((SfTitleXY){ POSITION[0] + (px), POSITION[1] + (py) })

void iLoadTitleSprites(void)
{
    extern SfTitleData *mData;
    extern const SfTitleColor D_80150DD4;
    extern char D_80150DD8[], D_80150DE0[], D_80150DEC[], D_80150DF8[], D_80150E04[], D_80150E10[];
    extern uint32_t EGSHogGetBlockByName(SfTitleHog *hog, const char *name, uint32_t *output);
    extern uint32_t EGSTextureCreate(SfTitleTexture *texture);
    extern void EGSTextureLoad(SfTitleTexture *texture);
    extern void EGSTextureCreateSprite(SfTitleTexture *texture, SfTitleEntry *sprite, int32_t x, int32_t y, int32_t a, int32_t b);
    extern void EGSTextureSetSpriteTransparency(SfTitleEntry *sprite, int32_t on);
    SfTitleTexture texture;
    SfTitleColor color = D_80150DD4;
    char *names[6] = { D_80150DD8, D_80150DE0, D_80150DEC, D_80150DF8, D_80150E04, D_80150E10 };
    SfTitleXY pos[6] = { iTitleXY(106, 50), iTitleXY(41, 50), iTitleXY(43, 59), iTitleXY(106, 50), iTitleXY(-46, 50), iTitleXY(50, 50) };
    int32_t i;
    uint8_t r, g, b;

    {
        SfTitleHog hog;
        SfTitleEntry *entry;

        hog.header = (SfAddress)mData->hogBuffer;
        for (i = 0; i < 6; i++) {
            EGSHogGetBlockByName(&hog, names[i], (uint32_t *)&texture);
            EGSTextureCreate(&texture);
            EGSTextureLoad(&texture);
            entry = &mData->entries[i];
            EGSTextureCreateSprite(&texture, entry, pos[i].x, pos[i].y, 0, 0);
            r = color.r;
            g = color.g;
            b = color.b;
            entry->color.r = r;
            entry->color.g = g;
            entry->color.b = b;
            EGSTextureSetSpriteTransparency(entry, 1);
        }
    }
}

/* SF3 unit: title_screen_done | TitleScreenDone */
#include "sf3/recovered.h"

void TitleScreenDone(void)
{
    extern uint8_t *mData;
    int32_t index;
    int32_t offset;

    SysStopMovie();
    for (index = 0, offset = 0x9BD8; index < 6; index++, offset += 44) {
        uint8_t *row = mData + offset;
        uint32_t sprite = *(uint32_t *)(row + 0x28);
        *(uint32_t *)(row + 0x14) = 0;
        if (sprite)
            EGSDisplayDeleteSprite((uint8_t *)gTextCamera, row);
    }
}

/* SF3 unit: title_set_text_rect | iSetTextRect */
#include "sf3/recovered.h"

void iSetTextRect(int selection, SfAddress *table, int index)
{
    extern uint16_t *titleGetTextRectangle(SfAddress, int);
    extern int32_t mNewMenu;
    extern void SysPlaySong(int, int, int, int);
    extern void iSetSelection(int, int, int, int, int);
    uint16_t *rect = titleGetTextRectangle(table[index], 0);

    rect[0] -= 3;
    rect[1] -= 2;
    rect[2] += 6;
    rect[3] += 4;
    if (!mNewMenu)
        SysPlaySong(5, 2, 0, 0);
    iSetSelection(selection, (int16_t)rect[0], (int16_t)rect[1],
                  (int16_t)rect[2], (int16_t)rect[3]);
}

/* SF3 unit: title_start_first_level | iStartFirstLevel */
#include "sf3/recovered.h"

extern int32_t titleLevelStartState;
extern void titleBeginLevel(int32_t level);

void iStartFirstLevel(int32_t should_start)
{
    if (should_start != 0) {
        titleLevelStartState = 0;
        titleBeginLevel(11);
    }
}

/* SF3 unit: title_execute_save_menu | iTitleExecuteSaveMenu */
#include "sf3/recovered.h"

// SYM mData=0x8015E5F0
// SYM SysPlaySong=0x8008FA58
// SYM mCurItem=0x80157424
// SYM iTitlePushMode=0x80151AF4
// SYM TitleCallee_80154060=0x80154060
// SYM TitleCallee_800A86B4=0x800A86B4
// SYM TitleCallee_800A8700=0x800A8700
// SYM TitleCallee_800A8B48=0x800A8B48
// SYM TitleCallee_800A8A40=0x800A8A40
// SYM TitleCallee_801521EC=0x801521EC
// SYM TitleCallee_80152E3C=0x80152E3C
// SYM TitleCallee_80062D10=0x80062D10
extern uint8_t *mData;
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern int32_t mCurItem;
extern void iTitlePushMode(int32_t mode);
extern void TitleCallee_80154060(void);
extern void TitleCallee_800A86B4(uint8_t *data, int32_t value);
extern SfAddress TitleCallee_800A8700(int32_t x, int32_t y, int32_t w, int32_t h);
extern void TitleCallee_800A8B48(SfAddress window, int32_t a, int32_t b, int32_t c);
extern void TitleCallee_800A8A40(SfAddress window, int32_t a);
extern void TitleCallee_801521EC(int32_t value);
extern void TitleCallee_80152E3C(int32_t value);
extern void TitleCallee_80062D10(int32_t a, int32_t b);

void iTitleExecuteSaveMenu(void)
{
    SfAddress window;

    if (*(int32_t *)(mData + 0x9A7C) == 6) {
        SysPlaySong(5, 0, 0, 0);
        return;
    }
    SysPlaySong(5, 1, 0, 0);
    switch (mCurItem) {
    case 0:
        iTitlePushMode(10);
        break;
    case 1:
        TitleCallee_80154060();
        TitleCallee_800A86B4(mData + 0x8098, 410);
        window = TitleCallee_800A8700(-114, -38, 220, 99);
        TitleCallee_800A8B48(window, 110, 130, 200);
        TitleCallee_800A8A40(window, 0);
        *(SfAddress *)(mData + 0x8004) = window;
        TitleCallee_801521EC(6);
        TitleCallee_80152E3C(1);
        iTitlePushMode(5);
        TitleCallee_80062D10(0, 10);
        break;
    }
}

/* SF3 unit: title_execute_query | iExecuteQuery */
#include "sf3/recovered.h"

void iExecuteQuery(void)
{
    extern int32_t mQueryType;
    extern int32_t mCurItem;
    extern void (*mQueryCallback)(int32_t choice);
    extern void SysPlaySong(int32_t song, int32_t enabled, int32_t arg2,
                            int32_t arg3);
    extern void iTitlePopMode(void);
    int32_t choice;
    void (*callback)(int32_t);

    if (mQueryType != 4) {
        SysPlaySong(5, 1, 0, 0);
        choice = mCurItem;
        iTitlePopMode();
        callback = mQueryCallback;
        mQueryType = 0;
        if (callback) {
            mQueryCallback = 0;
            callback(choice);
        }
    }
}

/* SF3 unit: title_function_03a30 | TitleFunction_03A30 */
/* SF3 retail BIN/TITLE.OVL +0x3A30..+0x3BBC: TitleFunction_03A30 (396 bytes); the assembler pads its .text to 400 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* TitleFunction_03A30 (SF2 twin title_04714): save menu confirm - reports a pending card error (states 1, 2, 4) or, below level 19, asks the card-space query or queues the save; other entries close the save menu. Renamed labels: D_80156BE4->mCurItem, D_80157370->D_80158DC0, D_80158804->D_8015E908, D_80158808->D_8015E90C. */
/* TitleFunction_03A30: Save menu confirm: plays the select sound, then for the save entry reports a pending card error (states 1, 2, 4) or, below level 21, asks the card-space query or queues the save; other entries close the save menu. */
void TitleFunction_03A30(void)
{
    extern uint8_t *mData;
    extern int32_t mCurItem;
    extern int16_t gSysInfo;
    extern uint8_t mSettingsExist;
    extern uint8_t mNumSyphonFiles;
    extern uint8_t D_80158DC0;
    extern char *D_8015E908;
    extern char *D_8015E90C;
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iKillCursor(int32_t a);
    extern void iSaveReallyComplete(int32_t a);
    extern void iTitlePushMode(int32_t mode);
    extern int32_t iCardCheckError(int32_t err);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    extern void iOperationPush(int32_t op);
    extern void iSaveGame(int32_t a);
    int32_t k;

    SysPlaySong(5, 1, 0, 0);
    switch (mCurItem) {
    case 0:
    default:
        iKillCursor(0);
        iSaveReallyComplete(0);
        break;
    case 1:
        switch (*(uint32_t *)(mData + 0x9A7C)) {
        case 1:
            iTitlePushMode(5);
            iCardCheckError(1);
            break;
        case 4:
            iTitlePushMode(5);
            iCardCheckError(4);
            break;
        case 2:
            iTitlePushMode(5);
            iCardCheckError(2);
            break;
        case 0:
        default:
            if (gSysInfo < 19) {
                k = 2;
                if (!mSettingsExist)
                    k = 3;
                if (D_80158DC0 > 15 - k && !mNumSyphonFiles) {
                    iQuery(mSettingsExist ? D_8015E90C : D_8015E908, 1, 0, 0);
                } else {
                    iOperationPush(6);
                    iSaveGame(1);
                }
            }
            break;
        }
        break;
    }
}

/* SF3 unit: title_function_03bbc | TitleFunction_03BBC */
/* SF3 retail BIN/TITLE.OVL +0x3BBC..+0x3D0C: TitleFunction_03BBC (336 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* TitleFunction_03BBC (SF2 twin title_048A0): startup movie advance - once the interrupt time has passed and the movie ended, stops it, resumes terrain streaming and plays the next existing startup movie, or pushes title mode 0 after the last one. Renamed labels: D_80156BE4->mCurItem. */
/* TitleFunction_03BBC: Startup movie advance: once the interrupt time has passed and the movie has ended (or the item is past the third entry), stops the movie, resumes terrain streaming, steps to the next startup movie that exists (0xFF = missing) and plays it with a new 40-tick interrupt time, or pushes title mode 0 after the last one. */
void TitleFunction_03BBC(void)
{
    extern uint32_t mMovieInterruptTime;
    extern uint32_t mCurItem[];
    extern uint8_t movieOpenFlag;
    extern uint8_t *mStartupMovies[];
    extern void SysStopMovie(void);
    extern void UnpauseTerrainStream(void);
    extern void SysPlayMovie(uint8_t *movie);
    extern void iTitlePushMode(int32_t mode);

    if (gSystemTick[0] >= mMovieInterruptTime) {
        if ((int32_t)mCurItem[0] > 0 || !movieOpenFlag) {
            SysStopMovie();
            UnpauseTerrainStream();
            while (*mStartupMovies[++mCurItem[0]] == 0xFF && mCurItem[0] < 2)
                ;
            if (mCurItem[0] < 2) {
                SysPlayMovie(mStartupMovies[mCurItem[0]]);
                mMovieInterruptTime = gSystemTick[0] + 40;
            } else {
                iTitlePushMode(0);
            }
        }
    }
}

/* SF3 unit: title_set_mode_if_true | iTitleSetModeIfTrue */
#include "sf3/recovered.h"

extern void TitleCallee_80151AF4(int32_t value);

void iTitleSetModeIfTrue(int32_t enabled)
{
    if (enabled)
        TitleCallee_80151AF4(7);
}

/* SF3 unit: title_function_03d30 | TitleFunction_03D30 */
/* SF3 retail BIN/TITLE.OVL +0x3D30..+0x3EA0: TitleFunction_03D30 (368 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* TitleFunction_03D30 (SF2 twin title_04A18): load/save entry select - formats the card file name for a file entry, copies the game-file template and queries for the new-file entry, restarts the title for the last entry. Renamed labels: D_8014BFD4->D_80150E38, D_80156BE4->mCurItem, D_80156C74->D_801574B4, D_80158868->D_8015E96C, D_8015886C->D_8015E970, iTitlePushModeIfSet->iTitleSetModeIfTrue, D_80156B6C->titleSaveEntries_801573AC. */
/* TitleFunction_03D30: Title load/save entry select: for a file entry formats its card file name into the work area and pushes title mode 5; for the new-file entry copies the card game-file template and asks the overwrite/settings query; the last entry restarts the title. */
void TitleFunction_03D30(void)
{
    struct TitleItem { int32_t f0; char **name; int32_t *text; };
    extern uint8_t *mData;
    extern int32_t mCurItem[];
    extern int32_t D_801574B4;
    extern struct TitleItem titleSaveEntries_801573AC[];
    extern uint8_t mNumSyphonFiles;
    extern uint8_t mSettingsExist;
    extern char D_80150E38[];
    extern int32_t titleCardGameFileTemplate[];
    extern char *D_8015E96C;
    extern char *D_8015E970;
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iTitlePushMode(int32_t mode);
    extern void iTitleSetModeIfTrue(void);
    extern void iTitleRestart(void);
    extern void iQuery(char *text, int32_t a, int32_t b, void (*cb)(void));
    int32_t idx;
    int32_t *name;

    idx = mCurItem[0] - 1;
    if (idx < D_801574B4 - 2) {
        SysPlaySong(5, 1, 0, 0);
        if (idx < mNumSyphonFiles) {
            sprintf((char *)(mData + 0x9A38), D_80150E38, *titleSaveEntries_801573AC[mCurItem[0]].name);
            iTitlePushMode(5);
        } else {
            name = (int32_t *)(mData + 0x9A38);
            memcpy(name, titleCardGameFileTemplate, 13);
            iQuery(mSettingsExist ? D_8015E96C : D_8015E970, 2, 0, iTitleSetModeIfTrue);
        }
    } else {
        SysPlaySong(5, 0, 0, 0);
        iTitleRestart();
    }
}

/* SF3 unit: title_pop_wrapper_3ea0 | TitlePopModeWrapper_3EA0 */
#include "sf3/recovered.h"

extern void titlePopMode(void);

void TitlePopModeWrapper_3EA0(void)
{
    titlePopMode();
}

/* SF3 unit: title_i_execute_new_game | iExecuteNewGame */
/* SF3 retail BIN/TITLE.OVL +0x4028..+0x425C: iExecuteNewGame (564 bytes); the assembler pads its .text to 576 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iExecuteNewGame (SF2 twin name): title menu New Game handler. Renamed labels: D_80157370->D_80158DC0, TitleCallee_801520AC->iTitleStop. */
/* iExecuteNewGame: Starts a new game from the title menu: clears save data, drains pending memory-card operations, then either asks about overwriting/creating save data or starts the first level; item 1 switches to multiplayer. */
void iExecuteNewGame(void)
{
    extern int32_t mCurItem;
    extern int32_t mStartLevel;
    extern uint8_t *mData;
    extern uint8_t D_80158DC0;
    extern uint8_t mNumSyphonFiles;
    extern uint8_t mSettingsExist;
    extern uint8_t gDifficultyHard;
    extern SfAddress mStrings;
    extern void SysPlaySong(int32_t, int32_t, int32_t, int32_t);
    extern void TitleScreenDone(void);
    extern void SaveClearData(void);
    extern uint8_t iCardWaitForCompletion(void);
    extern int32_t iOperationPop(void);
    extern void iCardDo(int32_t);
    extern void iTitlePushMode(int32_t);
    extern void iQuery(void *, int32_t, int32_t, void *);
    extern void iStartFirstLevel(int32_t);
    extern void iTitleStop(void);
    extern int32_t mTitleMode;
    auto inline int32_t pending(void)
    {
        uint8_t *state = mData;
        int16_t *current = (int16_t *)(state + 0x9A50);
        return *current < *(int16_t *)(state + 0x9A52);
    }
    int32_t cur = mCurItem;
    int32_t n;
    void *msg;

    SysPlaySong(5, 1, 0, 0);
    TitleScreenDone();
    TextSpriteInitialize(mData + 0x8098, 410);
    EGSDisplayTextOverMovies((uint8_t *)gTextCamera, 0);
    switch (cur) {
    case 1:
        iTitleStop();
        mTitleMode = 20;
        break;
    case 2:
        iTitleStop();
        mTitleMode = 21;
        break;
    case 0:
        SaveClearData();
        gMultiPlayerFlag = 0;
        mStartLevel = 0;
        if (gDifficultyHard)
            SysPlaySong(5, 6, 0, 0);
        while (pending()) {
            iCardWaitForCompletion();
            iCardDo(iOperationPop());
        }
        iCardWaitForCompletion();
        n = 2;
        if (!mSettingsExist)
            n = 3;
        if (*(int32_t *)(mData + 0x9A7C) == 0 && 15 - n < D_80158DC0) {
            if (!mNumSyphonFiles) {
                if (mSettingsExist)
                    msg = (void *)(uintptr_t)(&mStrings)[99];
                else
                    msg = (void *)(uintptr_t)(&mStrings)[98];
            } else
                msg = (void *)(uintptr_t)(&mStrings)[100];
            iTitlePushMode(5);
            iQuery(msg, 2, 1, iStartFirstLevel);
        } else {
            iStartFirstLevel(1);
        }
        break;
    }
}

/* SF3 unit: title_change_title | iChangeTitle */
#include "sf3/recovered.h"

void iChangeTitle(int item)
{
    typedef struct TitleDataView {
        uint8_t unused[0x9A7C];
        int32_t state;
    } TitleDataView;
    typedef struct TitleModeEntry {
        int32_t flags;
        uint8_t unused[28];
    } TitleModeEntry;
    extern TitleDataView *mData;
    extern uint8_t mNumSyphonFiles;
    extern int32_t mCurItem;
    extern TitleModeEntry mModes[15];
    extern int32_t mNewMenu;
    extern void SysPlaySong(int, int, int, int);

    if (item == 1) {
        if (mData->state || !mNumSyphonFiles)
            item = item - mCurItem + 1;
    }
    if (item < mModes[0].flags && item >= 0) {
        if (!mNewMenu)
            SysPlaySong(5, 2, 0, 0);
        mCurItem = item;
    }
}

/* SF3 unit: title_highlight_item | iTitleHighlightItem */
#include "sf3/recovered.h"

// SYM mTitleMode=0x8015741C
// SYM titleWord_80157374=0x80157374
// SYM mModes=0x80157434
// SYM mCurItem=0x80157424
// SYM TitleCallee_800AAC44=0x800AAC44
// SYM TitleCallee_801540FC=0x801540FC
typedef struct TitleMenuView { uint8_t unknown0[20]; SfAddress *sprites; } TitleMenuView;
typedef struct TitleModeEntry { int32_t count; TitleMenuView *menu; uint8_t unknown8[24]; } TitleModeEntry;
extern int32_t mTitleMode;
extern int32_t titleWord_80157374;
extern TitleModeEntry mModes[];
extern int32_t mCurItem[];
extern void TitleCallee_800AAC44(SfAddress sprite, int32_t r, int32_t g, int32_t b);
extern void TitleCallee_801540FC(int32_t a, SfAddress *sprites, int32_t item);

void iTitleHighlightItem(int32_t item)
{
    SfAddress *sprites;

    if (mTitleMode == 1 && titleWord_80157374 != 2)
        return;
    sprites = mModes[mTitleMode].menu->sprites;
    if (item < mModes[mTitleMode].count && item >= 0) {
        TitleCallee_800AAC44(sprites[mCurItem[0]], 110, 130, 200);
        {
            int32_t *current = mCurItem;
            *current = item;
            TitleCallee_800AAC44(sprites[mCurItem[0]], 180, 180, 240);
            TitleCallee_801540FC(0, sprites, *current);
        }
    }
}

/* SF3 unit: title_i_change_chooser | iChangeChooser */
/* SF3 retail BIN/TITLE.OVL +0x4408..+0x4508: iChangeChooser (256 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iChangeChooser: chooser item change (TITLE). */
/* iChangeChooser: Chooser item change: wraps the requested item (0 or below -> last, past the end -> 1), resets the header item to full intensity, dims the old current item, makes the requested item current and highlights it, then places the text rectangle on it. */
void iChangeChooser(int32_t item)
{
    struct TitleItem { int32_t f0; int32_t f4; int32_t *text; };
    extern int32_t D_801574B4;
    extern struct TitleItem titleSaveEntries_801573AC[];
    extern int32_t mCurItem[];
    extern void TextSetStringIntensity(int32_t text, int32_t r, int32_t g, int32_t b);
    extern void iSetTextRect(int32_t a, int32_t *text, int32_t b);
    struct TitleItem *p;

    if (D_801574B4 > 0) {
        if (item <= 0)
            item = D_801574B4 - 1;
        else if (item >= D_801574B4)
            item = 1;
        p = titleSaveEntries_801573AC;
        TextSetStringIntensity(*p->text, 180, 180, 240);
        p = &titleSaveEntries_801573AC[mCurItem[0]];
        TextSetStringIntensity(*p->text, 110, 130, 200);
        mCurItem[0] = item;
        p = &titleSaveEntries_801573AC[item];
        TextSetStringIntensity(*p->text, 180, 180, 240);
        iSetTextRect(0, p->text, 0);
    }
}

/* SF3 unit: title_i_change_namer | iChangeNamer iTitleWrapItem */
/* SF3 retail BIN/TITLE.OVL +0x4508..+0x4818: iTitleWrapItem (244 bytes) and iChangeNamer (540 bytes), linked as one 784-byte .text that is exactly the retail allocation (iTitleWrapItem's former 12-byte alignment pad is gone). */
#include "sf2/recovered.h"

// SYM mTitleMode=0x8015741C
// SYM mModes=0x80157434
// SYM mCurItem=0x80157424
// SYM TitleCallee_800AAC44=0x800AAC44
// SYM TitleCallee_801540FC=0x801540FC
typedef struct TitleRow { int32_t unknown0; int32_t unknown4; SfAddress *sprite; } TitleRow;
typedef struct TitleModeEntry { int32_t count; TitleRow *rows; uint8_t unknown8[24]; } TitleModeEntry;
extern int32_t mTitleMode;
extern TitleModeEntry mModes[];
extern int32_t mCurItem[];
extern void TitleCallee_800AAC44(SfAddress sprite, int32_t r, int32_t g, int32_t b);
extern void TitleCallee_801540FC(int32_t a, SfAddress *sprite, int32_t c);

void iTitleWrapItem(int32_t item)
{
    TitleModeEntry *mode = &mModes[mTitleMode];
    TitleRow *row;

    if (item < 0)
        item = mode->count - 1;
    else if (item >= mode->count)
        item = 0;
    row = &mode->rows[mCurItem[0]];
    TitleCallee_800AAC44(*row->sprite, 110, 130, 200);
    mCurItem[0] = item;
    row = &mode->rows[item];
    TitleCallee_800AAC44(*row->sprite, 180, 180, 240);
    TitleCallee_801540FC(0, row->sprite, 0);
}

/* iChangeNamer (SF2 twin title_052D8): namer letter change - with up/down steps the current filename letter through the 37-character set and replaces its text, otherwise wraps the item to 0..7 and makes it current; then re-places the text rectangle. Renamed labels: D_8014BFE4->mNamerLetters, D_80156B68->mNamerSprites, D_80156BE4->mCurItem. */
/* iChangeNamer: Namer letter change: reads pad 0; with the up/down buttons (bits 14/12) steps the current filename letter through the 37-character set by the requested distance (wrapping) and replaces its text, otherwise wraps the requested item to 0..7 and makes it current; then re-places the text rectangle on the current item. */
void iChangeNamer(int32_t item)
{
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bitarray[word] & mask;
    }
    struct Pad { uint8_t pad[4]; uint16_t buttons; };
    extern int32_t mCurItem[];
    extern int32_t *mNamerSprites;
    extern char mFilenameLetters[][4];
    extern char mNamerLetters[];
    extern void EGSDeviceControllerRead(struct Pad **pad, int32_t port);
    extern int32_t TextReplaceString(int32_t text, char *s);
    extern void iSetTextRect(int32_t a, int32_t *text, int32_t b);
    struct Pad *pad;
    uint32_t pressed;
    int32_t delta, i, c;

    EGSDeviceControllerRead(&pad, 0);
    pressed = pad->buttons;
    if (BitArrayTest(&pressed, 14) || BitArrayTest(&pressed, 12)) {
        delta = item - mCurItem[0];
        c = mFilenameLetters[mCurItem[0]][1];
        for (i = 0; i < 37; i++) {
            if (c == mNamerLetters[i]) {
                c = i;
                break;
            }
        }
        if (i >= 37)
            c = 37;
        c -= delta;
        while (c < 0)
            c += 37;
        while (c >= 37)
            c -= 37;
        mFilenameLetters[mCurItem[0]][1] = mNamerLetters[c];
        mNamerSprites[mCurItem[0]] = TextReplaceString(mNamerSprites[mCurItem[0]], mFilenameLetters[mCurItem[0]]);
    } else {
        while (item >= 8)
            item -= 8;
        while (item < 0)
            item += 8;
        mCurItem[0] = item;
    }
    iSetTextRect(0, mNamerSprites, mCurItem[0]);
}

/* SF3 unit: title_select_item | iTitleSelectItem */
#include "sf3/recovered.h"

// SYM titleItemCount_80157574=0x80157574
// SYM mNewMenu=0x8015E580
// SYM SysPlaySong=0x8008FA58
// SYM mCurItem=0x80157424
extern int32_t titleItemCount_80157574;
extern int32_t mNewMenu;
extern int32_t mCurItem;
extern void SysPlaySong(int32_t song, int32_t a, int32_t b, int32_t c);

void iTitleSelectItem(int32_t item)
{
    if (item < titleItemCount_80157574 && item >= 0) {
        if (!mNewMenu)
            SysPlaySong(5, 2, 0, 0);
        mCurItem = item;
    }
}

/* SF3 unit: title_i_setup_chooser | iSetupChooser */
/* SF3 retail BIN/TITLE.OVL +0x4880..+0x4AE0: iSetupChooser (608 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iSetupChooser (SF2 twin title_0555C): chooser setup - rereads the card directory when needed and, for operations 2..4, builds the load/save item list (header, one item per used file slot, a new-file item when saving with enough free blocks, exit); otherwise clears the count and pops the title mode. Renamed labels: D_801566BC->D_80156EFC, D_80156B6C->titleSaveEntries_801573AC, D_80157370->D_80158DC0, D_80157372->D_80158DC2, D_80157378->D_80158DC8, D_80158684->D_8015E71C, D_801587EC->D_8015E8F0, D_801587F0->D_8015E8F4, D_801587F4->D_8015E8F8, func_8014F5EC->sf_func_8014F5EC. */
/* iSetupChooser: Chooser setup: unless the card state or file count is set, rereads the card directory; for operations 2..4 builds the title item list - the header text (load vs save), one item per used file slot (bit array) with its name and text slot, a 'new file' item when saving and enough blocks are free, and the exit item - and stores the item count; otherwise clears the count and pops the title mode. */
void iSetupChooser(void)
{
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bitarray[word] & mask;
    }
    struct TitleItem { int32_t type; char **str; int32_t *text; };
    extern uint8_t *mData;
    extern uint32_t D_80158DC8;
    extern uint8_t D_80158DC2;
    extern uint8_t mSettingsExist;
    extern uint8_t D_80158DC0;
    struct TitleMenu { struct TitleItem item[22]; int32_t count; };
    extern struct TitleMenu titleSaveEntries_801573AC;
    extern char *D_8015E8F0[];
    extern char *D_8015E8F4[];
    extern char *D_8015E8F8[];
    extern char *D_8015E71C[];
    extern char *D_80156EFC[];
    extern void sf_func_8014F5EC(void);
    extern uint32_t iOperationNext(void);
    extern void iTitlePopMode(void);
    uint32_t op;
    uint32_t i;
    int32_t n;
    int32_t reserve;

    if (*(int32_t *)(mData + 0x9A7C) == 0 && D_80158DC8 == 0)
        sf_func_8014F5EC();
    op = iOperationNext();
    switch (op) {
    case 2:
    case 3:
    case 4:
        if (op == 2)
            titleSaveEntries_801573AC.item[0].str = D_8015E8F0;
        else
            titleSaveEntries_801573AC.item[0].str = D_8015E8F4;
        n = 1;
        for (i = 0; i < D_80158DC8; i++) {
            if (BitArrayTest((uint32_t *)&D_80158DC2, i)) {
                titleSaveEntries_801573AC.item[n].type = 0;
                titleSaveEntries_801573AC.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
                titleSaveEntries_801573AC.item[n].str = &D_80156EFC[i];
                n++;
            }
        }
        reserve = 2;
        if (!mSettingsExist)
            reserve = 3;
        if (op != 2 && D_80158DC0 <= 15 - reserve) {
            titleSaveEntries_801573AC.item[n].str = D_8015E8F8;
            titleSaveEntries_801573AC.item[n].type = 0;
            titleSaveEntries_801573AC.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
            n++;
        }
        titleSaveEntries_801573AC.item[n].str = D_8015E71C;
        titleSaveEntries_801573AC.item[n].type = 0;
        titleSaveEntries_801573AC.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
        titleSaveEntries_801573AC.count = n + 1;
        break;
    default:
        titleSaveEntries_801573AC.count = 0;
        iTitlePopMode();
        break;
    }
}

/* SF3 unit: title_i_setup_level | iInitializeTitle iSetupLevel */
/* SF3 retail BIN/TITLE.OVL +0x4B28..+0x4D28: iSetupLevel (212 bytes) and iInitializeTitle (300), linked as one 512-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* SF3 TITLE +0x4B28: ported from SF2 src/recovered/overlay_sweep_round11.c (iSetupLevel) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 builds a 19-entry table and selects interface mode 10 (SF2: 21 and 9).
 * Renamed SF2-address labels: D_801582F8->D_80158E00, MenuSource_801385D4->MenuSource_8013C3B8. */

/* iSetupLevel: Builds the 19-entry level-select menu table, creates and styles its text window and switches the interface to level-select mode. */
void iSetupLevel(void)
{
    extern uint8_t *mData;
    extern int32_t MenuSource_8013C3B8[];
    extern struct E { int32_t a; int32_t *b; uint8_t *c; } D_80158E00[];
    int32_t win;
    int32_t i;
    struct E *t = D_80158E00;

    for (i = 0; i < 19; i++) {
        t->a = 0;
        t->b = &MenuSource_8013C3B8[i];
        t->c = mData + 0x8020 + i * 4;
        t++;
    }
    win = TextAddWindow(-70, -88, 170, 179);
    TextSetWindowColor(win, 110, 130, 200);
    TextSetWindowJustification(win, -1);
    *(int32_t *)(mData + 0x8004) = win;
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 10);
}

/* SF3 port of SF2 src/recovered/overlay_sweep_round11.c (iInitializeTitle). SF3 clears three more state bytes and adds six title sprites (SF2 five). Renamed labels: sf_func_8014FAE8->sf_func_80153DD0. */
/* iInitializeTitle: Resets the title cursors and selection, adds the title sprites and starts the title-screen movie, clearing hard mode and super ammo. */
void iInitializeTitle(void)
{
    extern void iKillCursor(int32_t);
    extern void SysPlayMovie(int32_t);
    extern void sf_func_80153DD0(void);
    extern int32_t mTitleSelection[];
    extern uint8_t *mData;
    extern uint8_t *gTextCamera_l[] __asm__("gTextCamera");
    extern uint8_t gMovieOpenFlag[];
    extern int32_t mTitleScreenMovie[];
    extern uint8_t gDifficultyHard_l[] __asm__("gDifficultyHard");
    extern uint8_t gSuperAmmo_l[] __asm__("gSuperAmmo");
    extern uint8_t D_8012D6B4, D_8012D6F8, D_8012D734;
    int32_t i;

    iKillCursor(0);
    iKillCursor(1);
    InterfaceForceOff(0, 0);
    {
        int32_t *p = mTitleSelection;
        p[1] = 0;
        p[0] = 0;
        mTitleSelection[3] = 0;
        mTitleSelection[2] = 0;
        *(int16_t *)p = 1;
        *(int16_t *)&mTitleSelection[2] = 1;
    }
    D_8012D6B4 = 0;
    D_8012D6F8 = 0;
    D_8012D734 = 0;
    if (*(int32_t *)(mData + 0x9C00) == 0) {
        for (i = 0; i < 6; i++)
            EGSDisplayAddSprite(gTextCamera_l[0], mData + 0x9BD8 + i * 44);
    }
    if (!gMovieOpenFlag[0]) {
        SysPlayMovie(mTitleScreenMovie[0]);
        EGSDisplayTextOverMovies(gTextCamera_l[0], 1);
        sf_func_80153DD0();
        gDifficultyHard_l[0] = 0;
        gSuperAmmo_l[0] = 0;
    }
}

/* SF3 unit: title_setup_yes_no | iTitleSetupYesNo */
#include "sf3/recovered.h"

// SYM mTitleMode=0x8015741C
// SYM mModes=0x80157434
// SYM mCurItem=0x80157424
// SYM mData=0x8015E5F0
// SYM TitleCallee_80062D10=0x80062D10
// SYM TitleCallee_800A8700=0x800A8700
// SYM TitleCallee_800A8B48=0x800A8B48
// SYM TitleCallee_800A8A40=0x800A8A40
// SYM TitleCallee_800AAC44=0x800AAC44
typedef struct TitleRow { int32_t kind; int32_t unknown4; SfAddress *sprite; } TitleRow;
typedef struct TitleModeEntry { int32_t count; TitleRow *rows; uint8_t unknown8[24]; } TitleModeEntry;
extern int32_t mTitleMode;
extern TitleModeEntry mModes[];
extern int32_t mCurItem;
extern uint8_t *mData;
extern void TitleCallee_80062D10(int32_t a, int32_t b);
extern SfAddress TitleCallee_800A8700(int32_t x, int32_t y, int32_t w, int32_t h);
extern void TitleCallee_800A8B48(SfAddress window, int32_t a, int32_t b, int32_t c);
extern void TitleCallee_800A8A40(SfAddress window, int32_t a);
extern void TitleCallee_800AAC44(SfAddress sprite, int32_t r, int32_t g, int32_t b);

void iTitleSetupYesNo(void)
{
    TitleModeEntry *mode = &mModes[mTitleMode];
    TitleRow *row = mode->rows;
    SfAddress window;
    int32_t i;

    TitleCallee_80062D10(0, 10);
    window = TitleCallee_800A8700(-114, -38, 220, 99);
    TitleCallee_800A8B48(window, 110, 130, 200);
    TitleCallee_800A8A40(window, 0);
    *(SfAddress *)(mData + 0x8004) = window;
    TitleCallee_800AAC44(*row->sprite, 180, 180, 240);
    if (mode->count >= 2) {
        row++;
        if (row->kind == 1) {
            for (i = 0; i < 2; i++) {
                if (i == mCurItem)
                    TitleCallee_800AAC44(row->sprite[i], 180, 180, 240);
                else
                    TitleCallee_800AAC44(row->sprite[i], 110, 130, 200);
            }
        }
    }
}

/* SF3 unit: title_initialize_intro | iInitializeIntro */
#include "sf3/recovered.h"

void iInitializeIntro(void)
{
    struct TitleMovieDescriptor;
    extern int32_t mCurItem;
    extern struct TitleMovieDescriptor *mStartupMovies[];
    extern uint32_t mMovieInterruptTime;
    extern void UnpauseTerrainStream(void);
    extern void SysPlayMovie(struct TitleMovieDescriptor *movie);
    extern void iExecuteIntro(void);

    if (mCurItem == 0) {
        UnpauseTerrainStream();
        SysPlayMovie(mStartupMovies[mCurItem]);
        mMovieInterruptTime = gSystemTick[0] + 40;
    } else {
        iExecuteIntro();
    }
}

/* SF3 unit: title_initialize_chooser | iInitializeChooser */
#include "sf3/recovered.h"

extern int32_t titleModeWord;

void iInitializeChooser(void)
{
    titleModeWord = 1;
}

/* SF3 unit: title_i_initialize_video | iInitializeVideo */
/* TITLE +0x4F20: mode 6 initialize callback, table pointer at +0x6BB8.
 * SF2 SYPHON.MAP iInitializeVideo and committed title_overlay_round12.c
 * identify the same empty callback role. This is a complete eight-byte
 * native function; its standalone assembler alignment is unowned. */
void iInitializeVideo(void)
{
}

/* SF3 unit: title_setup_name_letters | iTitleSetupNameLetters */
#include "sf3/recovered.h"

// SYM mData=0x8015E5F0
// SYM titleLetters_80158DE0=0x80158DE0
// SYM titleLetterSprites_801573A8=0x801573A8
// SYM TitleCallee_800AAC9C=0x800AAC9C
typedef struct TitleLetter { uint8_t unknown0; uint8_t ch; uint8_t unknown2[2]; } TitleLetter;
extern uint8_t *mData;
extern TitleLetter titleLetters_80158DE0[];
extern SfAddress *titleLetterSprites_801573A8;
extern SfAddress TitleCallee_800AAC9C(SfAddress sprite, TitleLetter *letter);

void iTitleSetupNameLetters(void)
{
    int32_t i;
    for (i = 0; i < 8; i++) {
        uint8_t ch = mData[i + 0x9A44];
        if (!ch)
            break;
        if (ch == ' ')
            titleLetters_80158DE0[i].ch = '_';
        else
            titleLetters_80158DE0[i].ch = ch;
        titleLetterSprites_801573A8[i] = TitleCallee_800AAC9C(titleLetterSprites_801573A8[i], &titleLetters_80158DE0[i]);
    }
}

/* SF3 unit: title_create_window | iTitleCreateWindow */
#include "sf3/recovered.h"

// SYM TitleCallee_800A8700=0x800A8700
// SYM TitleCallee_800A8B48=0x800A8B48
// SYM TitleCallee_800A8A40=0x800A8A40
// SYM TitleCallee_800A6E9C=0x800A6E9C
// SYM titleWindow_8011747C=0x8011747C
extern SfAddress TitleCallee_800A8700(int32_t x, int32_t y, int32_t w, int32_t h);
extern void TitleCallee_800A8B48(SfAddress window, int32_t a, int32_t b, int32_t c);
extern void TitleCallee_800A8A40(SfAddress window, int32_t a);
extern void TitleCallee_800A6E9C(int32_t a, int32_t b);
extern SfAddress titleWindow_8011747C;

void iTitleCreateWindow(void)
{
    SfAddress window = TitleCallee_800A8700(-50, -38, 100, 99);
    TitleCallee_800A8B48(window, 110, 130, 200);
    TitleCallee_800A8A40(window, 0);
    titleWindow_8011747C = window;
    TitleCallee_800A6E9C(0, 0);
}

/* SF3 unit: title_initialize_demo | iInitializeDemo */
#include "sf3/recovered.h"

void iInitializeDemo(void)
{
    typedef struct TitleMovieDescriptor {
        uint16_t control_low;
        uint16_t control_high;
        uint16_t width;
        uint16_t height;
        uint16_t offset_x;
        uint16_t offset_y;
        uint32_t reserved[3];
    } TitleMovieDescriptor;
    extern uint32_t titleDemoMovieIndex;
    extern TitleMovieDescriptor *mTitleDemoMovies;
    extern void SysPlayMovie(TitleMovieDescriptor *descriptor);

    titleDemoMovieIndex++;
    if (titleDemoMovieIndex >= 2)
        titleDemoMovieIndex = 0;
    SysPlayMovie(mTitleDemoMovies + titleDemoMovieIndex);
}

/* SF3 unit: title_i_update_title | iUpdateTitle */
/* SF3 retail BIN/TITLE.OVL +0x50C0: iUpdateTitle (604 bytes), the title-menu update callback (mode 0 of the TITLE mode table at 0x80157434). Written for SF3 from the retail disassembly; the assembler pads its .text to 608 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iUpdateTitle: drops the cursor off item 1 while the card state is set, then (while the title movie is open) fades the six menu entries: disabled entries (item 0 in card state 6, item 1 with a card state or no Syphon Filter files, item 2 outside state 6, items 3-5, and every entry after movie frame 629) dim by 10 to 0; the current item brightens to 200, the others settle at 70. The fade writes the grey level back in each branch (gcc cross-jumps the identical tails). Without the movie it calls iTitleMovieDone. */
void iUpdateTitle(void)
{
    typedef struct { uint8_t r, g, b, cd; } SfTitleColor;
    typedef struct { uint8_t r, g, b; uint8_t unknown3[41]; } SfTitleMenuEntry;
    typedef struct { uint8_t unknown0[0x9A7C]; int32_t state; uint8_t unknown9A80[0x9BEC - 0x9A80]; SfTitleMenuEntry entries[6]; } SfTitleData;
    extern uint8_t gMovieOpenFlag;
    extern uint32_t gMovieFrameNumber;
    extern SfTitleData *mData;
    extern uint8_t mNumSyphonFiles;
    extern int32_t mCurItem[];
    extern void iTitleMovieDone(void);
    SfTitleColor color;
    int32_t i;

    if (mCurItem[0] == 1 && mData->state != 0)
        mCurItem[0] = 0;
    if (gMovieOpenFlag) {
        for (i = 0; i < 6; i++) {
            color.r = ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].r;
            color.g = ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].g;
            color.b = ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].b;
            if ((i == 0 && mData->state == 6) || (i == 1 && (mData->state != 0 || !mNumSyphonFiles)) ||
                (i == 2 && mData->state != 6) || i >= 3 || gMovieFrameNumber >= 0x275) {
                if (color.r == 0)
                    continue;
                if (color.r > 10)
                    color.r -= 10;
                else
                    color.r = 0;
                color.g = color.b = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].r = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].g = color.g;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].b = color.b;
            } else {
                if (i == mCurItem[0]) {
                    if (color.r == 200)
                        continue;
                    if (color.r >= 190)
                        color.r = 200;
                    else
                        color.r += 10;
                } else {
                    if (color.r == 70)
                        continue;
                    if (color.r > 80)
                        color.r -= 10;
                    else if (color.r < 60)
                        color.r += 10;
                    else
                        color.r = 70;
                }
                color.g = color.b = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].r = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].g = color.g;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].b = color.b;
            }
        }
    } else {
        iTitleMovieDone();
    }
}

/* SF3 unit: title_update_intro | iUpdateIntro */
#include "sf3/recovered.h"

extern uint8_t movieOpenFlag;
extern void titleExecuteIntro(void);

void iUpdateIntro(void)
{
    if (movieOpenFlag == 0)
        titleExecuteIntro();
}

/* SF3 unit: title_i_update_video | iUpdateVideo */
/* TITLE +0x5348: mode 6 update callback, table pointer at +0x6BBC.
 * SF2 SYPHON.MAP iUpdateVideo and title_overlay_round12.c identify the
 * same empty callback. The dispatcher ignores its return value. */
void iUpdateVideo(void)
{
}

/* SF3 unit: title_i_update_new_game | iUpdateNewGame */
/* SF3 retail BIN/TITLE.OVL +0x5350: iUpdateNewGame. Exact at its own bytes; the standalone .text adds 4 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/title_overlay_newgame.c (iUpdateNewGame, SF2 637040a). SF3 walks six entries (SF2 five). */
void iUpdateNewGame(void)
{
    typedef struct { uint8_t r, g, b, cd; } SfTitleColor;
    typedef struct { uint8_t r, g, b; uint8_t unknown3[41]; } SfTitleNewGameEntry;
    typedef struct { uint8_t unknown0[0x9BEC]; SfTitleNewGameEntry entries[5]; } SfTitleData;
    extern uint8_t gMovieOpenFlag;
    extern uint32_t gMovieFrameNumber;
    extern uint8_t *mData;
    extern int32_t mCurItem;
    extern void iTitleMovieDone(void);
    SfTitleColor color;
    int32_t i;

    if (gMovieOpenFlag) {
        for (i = 0; i < 6; i++) {
            color.r = ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].r;
            color.g = ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].g;
            color.b = ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].b;
            if (i < 3 || gMovieFrameNumber >= 0x275) {
                if (color.r == 0)
                    continue;
                if (color.r < 11)
                    color.r = 0;
                else
                    color.r -= 10;
            } else if (i == mCurItem + 3) {
                if (color.r == 200)
                    continue;
                if (color.r >= 190)
                    color.r = 200;
                else
                    color.r += 10;
            } else {
                if (color.r == 70)
                    continue;
                if (color.r > 80)
                    color.r -= 10;
                else if (color.r < 60)
                    color.r += 10;
                else
                    color.r = 70;
            }
            color.g = color.b = color.r;
            ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].r = color.r;
            ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].g = color.g;
            ((SfTitleData *)(i * sizeof(SfTitleNewGameEntry) + mData))->entries[0].b = color.b;
        }
    } else {
        iTitleMovieDone();
    }
}

/* SF3 unit: title_finish_save | iTitleFinishSave */
#include "sf3/recovered.h"

// SYM titleByte_80122358=0x80122358
// SYM mContinueToNextLevel=0x80157418
// SYM mTitleMode=0x8015741C
// SYM TitleCallee_801520AC=0x801520AC
// SYM TitleCallee_80062D10=0x80062D10
// SYM TitleCallee_800A6C8C=0x800A6C8C
extern int8_t titleByte_80122358;
extern int32_t mContinueToNextLevel;
extern int32_t mTitleMode;
extern void TitleCallee_801520AC(void);
extern void TitleCallee_80062D10(int32_t a, int32_t b);
extern void TitleCallee_800A6C8C(void);

void iTitleFinishSave(void)
{
    if (titleByte_80122358 == 0) {
        TitleCallee_801520AC();
        if (mContinueToNextLevel)
            mTitleMode = 19;
        else
            mTitleMode = 17;
    } else {
        TitleCallee_80062D10(0, 10);
        TitleCallee_800A6C8C();
    }
}

/* SF3 unit: title_update_demo | iUpdateDemo */
#include "sf3/recovered.h"

extern uint8_t movieOpenFlag;
extern void titlePopMode(void);

void iUpdateDemo(void)
{
    if (movieOpenFlag == 0)
        titlePopMode();
}

/* SF3 unit: title_function_05598 | TitleFunction_05598 */
#include "sf3/recovered.h"

// SYM mData=0x8015E5F0
// SYM TitleCallee_80151B64=0x80151B64
extern uint8_t *mData;
extern void TitleCallee_80151B64(void);

void TitleFunction_05598(void)
{
    if (!(*(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52)))
        TitleCallee_80151B64();
}

/* SF3 unit: title_function_056ac | TitleFunction_056AC */
/* SF3 retail BIN/TITLE.OVL +0x56AC..+0x59D8: TitleFunction_056AC (812 bytes); the assembler pads its .text to 816 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* TitleFunction_056AC (offset placeholder; single-player copy of Title2Function_08104 / SF2 title_071D8): adds a list of title strings to a text window. Renamed labels: D_8015873C->D_8015E840, D_80158758->D_8015E85C, D_80158780->D_8015E884, D_801587AC->D_8015E8B0, Title_iCreateMultiString->iCreateMultiString, D_80158670->D_8015E708, D_8014C070->D_80150E7C. */
void TitleFunction_056AC(int32_t window, int32_t count, struct TitleEntry { int32_t type; char **text; int32_t *strings; } *entry)
{
    struct SF2Font16 { uint32_t word[4]; };
    extern uint8_t *mData;
    extern uint32_t mTitleMode;
    extern char *D_8015E708[4];
    extern char D_80150E7C[];
    extern char *D_8015E840;
    extern char *D_8015E85C;
    extern char *D_8015E884;
    extern char *D_8015E8B0[2];
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, struct SF2Font16 *font);
    extern int32_t TextAddStringMulti(int32_t window, int32_t count, char **texts, int32_t flags, struct SF2Font16 *font, int32_t *tickets);
    extern void TextStringMakeNoise(int32_t ticket, int32_t noise);
    extern int32_t TextStringLength(int32_t ticket, int32_t all);
    char buffer[24];
    char *strs[3];
    int32_t *cursor = (int32_t *)-1;
    struct SF2Font16 *font = (struct SF2Font16 *)-1;
    int32_t i;
    int32_t n;

    if (mTitleMode != 8) {
        cursor = (int32_t *)(mData + 0x8020);
        font = (struct SF2Font16 *)(mData + 0x8098);
    }
    for (i = 0; i < count; i++, entry++) {
        strs[0] = *entry->text;
        n = 0;
        switch (entry->type) {
        case 0:
        case 7:
        default:
            if (entry->text != 0)
                n = 1;
            break;
        case 1:
            if (entry->text != 0) {
                n = 3;
                iCreateMultiString(2, buffer, &strs[1], D_8015E708[1], D_8015E708[0]);
            } else {
                n = 2;
                iCreateMultiString(2, buffer, &strs[0], D_8015E708[1], D_8015E708[0]);
            }
            break;
        case 2:
            if (entry->text != 0) {
                n = 3;
                iCreateMultiString(2, buffer, &strs[1], D_8015E708[3], D_8015E708[2]);
            } else {
                n = 2;
                iCreateMultiString(2, buffer, &strs[0], D_8015E708[3], D_8015E708[2]);
            }
            break;
        case 8:
            sprintf(buffer, D_80150E7C, D_8015E840);
            n = 2;
            strs[1] = buffer;
            break;
        case 5:
            strs[0] = 0;
            n = 8;
            break;
        case 3:
            sprintf(buffer, D_80150E7C, D_8015E85C);
            n = 2;
            strs[1] = buffer;
            break;
        case 6:
            n = 2;
            strs[1] = D_8015E884;
            break;
        case 4:
            n = 3;
            strs[1] = D_8015E8B0[0];
            strs[2] = D_8015E8B0[1];
            break;
        }
        if (n != 0) {
            if (mTitleMode != 8) {
                entry->strings = cursor;
                cursor += n;
            }
            if (n == 1)
                *entry->strings = TextAddString(window, strs[0], -1, font);
            else if (n >= 4)
                TextAddStringMulti(window, n, entry->text, -1, font, entry->strings);
            else
                TextAddStringMulti(window, n, strs, -1, font, entry->strings);
            if (*entry->strings == -1)
                return;
            TextStringMakeNoise(*entry->strings, 1);
            font += TextStringLength(*entry->strings, 1);
        } else if (mTitleMode != 8) {
            entry->strings = 0;
        }
    }
}

/* SF3 unit: title_function_059d8 | TitleFunction_059D8 */
/* SF3 retail BIN/TITLE.OVL +0x59D8..+0x5B64: TitleFunction_059D8 (396 bytes); the assembler pads its .text to 400 (4 unowned alignment bytes, flagged on the row). */
#include "sf3/recovered.h"

/* TitleFunction_059D8: rebuilds the current title menu. */
void TitleFunction_059D8(int32_t which)
{
    struct TitleMode {
        SfAddress entries;
        int32_t count;
        int32_t f08;
        void (*select)(int32_t item);
        void (*leave)(void);
        void (*enter)(void);
        int32_t f18;
        int32_t f1C;
    };
    extern struct TitleMode mModes[];
    extern int32_t mTitleMode;
    extern int32_t mNewMenu;
    extern int32_t mCurItem;
    extern uint8_t *mData;
    extern void iSetSelection(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    extern void TitleFunction_056AC(int32_t a, SfAddress entries, int32_t count);
    extern void TitleFunction_00D10(void);
    struct TitleMode *m;
    int32_t i;

    for (i = 0; i < 7; i++) {
        if ((which >> i) & 1) {
            which = i;
            mNewMenu &= ~(1 << i);
            break;
        }
    }
    m = &mModes[mTitleMode];
    iSetSelection(0, 0, 0, 0, 0);
    iSetSelection(1, 0, 0, 0, 0);
    for (i = 0; i < 30; i++)
        ((int32_t *)(mData + 0x8020))[i] = -1;
    if (m->leave)
        m->leave();
    if (((int32_t *)(mData + 0x8004))[which] != -1 && m->count)
        TitleFunction_056AC(((int32_t *)(mData + 0x8004))[which], m->entries, m->count);
    if (m->enter)
        m->enter();
    if (m->select)
        m->select(mCurItem);
    TitleFunction_00D10();
}

/* SF3 unit: title_cheat | iTitleCheat */
#include "sf3/recovered.h"

extern uint8_t gDifficultyHard;
extern volatile uint8_t gCheatAvailableFlag;
extern uint32_t gCheatModeFlags;
extern void EGSMenuSetItem(int32_t menu, int32_t item, int32_t a, int32_t b);
extern void iPrepareCheat(void);
extern void iTitleSetMode(int32_t mode);

void iTitleCheat(int32_t mode)
{
    switch (mode) {
    case 0:
        gDifficultyHard = 1;
        EGSMenuSetItem(5, 6, 0, 0);
        break;
    case 1:
        if (gCheatAvailableFlag) {
            gCheatModeFlags |= 0x06;
            iPrepareCheat();
            iTitleSetMode(9);
        }
        break;
    default:
        break;
    }
}

/* SF3 unit: title_i_title_joystick | iTitleJoystick */
/* SF3 retail BIN/TITLE.OVL +0x5BF8: iTitleJoystick (1112 bytes). Written for SF3 from the retail disassembly; the assembler pads its .text to 1120 (8 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iTitleJoystick: title-screen pad handler for the current title mode. For each of the two pads it stops on an unplugged pad, checks the two cheat key entries (mode, item, buttons; a new press calls iTitleCheat), runs the key-repeat counter (10 frames, then every 3), edge-detects new presses and dispatches them: the mode select callback on X (pad 0, or the allowed items of modes 0, 10 and 13), the mode change callback on up/down, and SysPlaySong + iTitlePopMode on triangle in the modes flagged in the D_80150B54 bit array. Bit tests use the game's unaligned bit-array idiom (as in MENU iMenuJoystickHandle). */
#define BIT_ARRAY_TEST(ptr, idx) ({ \
    uint32_t *p_ = (uint32_t *)(ptr); \
    uint32_t *b_ = p_; \
    uint32_t t_ = (uint32_t)p_ & 3; \
    int32_t i_ = (idx); \
    int32_t w_; \
    uint32_t m_; \
    if (t_) { \
        i_ += t_ << 3; \
        b_ = (uint32_t *)((uint32_t)p_ & ~3u); \
    } \
    w_ = i_ >> 5; \
    m_ = 1 << (i_ & 0x1f); \
    (b_[w_] & m_); \
})

typedef struct SfTitlePad { uint8_t status; uint8_t pad1[3]; uint16_t buttons; } SfTitlePad;
typedef struct SfTitleMode { int32_t flags; int32_t unk4; void (*select)(void); void (*change)(int32_t item); uint8_t unk10[16]; } SfTitleMode;
typedef struct SfTitleCheatKey { uint8_t mode; uint8_t item; uint16_t buttons; } SfTitleCheatKey;

void iTitleJoystick(int32_t mode)
{
    extern SfTitleMode mModes[];
    extern SfTitleCheatKey D_80157634[];
    extern uint32_t D_80157640[];
    extern int32_t D_80157648[];
    extern uint8_t D_80150B54[];
    extern int32_t mCurItem[];
    extern void EGSDeviceControllerRead(SfTitlePad **pad, int32_t port);
    extern void iTitleCheat(uint32_t index);
    extern void iTitlePopMode(void);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    SfTitleMode *m = &mModes[mode];
    SfTitlePad *pad;
    SfTitleCheatKey *cheat;
    uint32_t pressed;
    uint32_t buttons;
    uint32_t j;
    int32_t i;

    for (i = 0; i < 2; i++) {
        EGSDeviceControllerRead(&pad, i ? 4 : 0);
        if (pad->status == 0xff)
            return;
        buttons = pad->buttons;
        for (j = 0; j < 2; j++) {
            cheat = &D_80157634[j];
            if (mode == cheat->mode && mCurItem[0] == cheat->item && buttons == cheat->buttons &&
                D_80157640[i] != buttons) {
                D_80157640[i] = buttons;
                iTitleCheat(j);
                break;
            }
        }
        if (j < 2)
            return;
        if (buttons == D_80157640[i]) {
            if (--D_80157648[i] == 0) {
                D_80157648[i] = 3;
                D_80157640[i] = 0;
            }
        } else
            D_80157648[i] = 10;
        pressed = buttons & ~D_80157640[i];
        D_80157640[i] = buttons;
        if (pressed == 0)
            continue;
        if (mode == 8)
            continue;
        if (m->select && BIT_ARRAY_TEST(&pressed, 6)) {
            if (i == 0 || (mode == 0 && mCurItem[0] == 0) || (mode == 10 && mCurItem[0] == 1) || mode == 13) {
                m->select();
                return;
            }
        }
        if (m->change) {
            if (BIT_ARRAY_TEST(&pressed, 14) || BIT_ARRAY_TEST(&pressed, 13))
                m->change(mCurItem[0] + 1);
            if (BIT_ARRAY_TEST(&pressed, 12) || BIT_ARRAY_TEST(&pressed, 15))
                m->change(mCurItem[0] - 1);
        }
        if (BIT_ARRAY_TEST(D_80150B54, mode) && BIT_ARRAY_TEST(&pressed, 4)) {
            SysPlaySong(5, 0, 0, 0);
            iTitlePopMode();
        }
    }
}

/* SF3 unit: title_leave | iTitleLeave */
#include "sf3/recovered.h"

// SYM mData=0x8015E5F0
// SYM gTextCamera=0x80122720
// SYM EGSDisplayDeleteSprite=0x80012918
// SYM TitleCallee_8002C728=0x8002C728
// SYM mTitleMode=0x8015741C
// SYM titleLevel_80158DD0=0x80158DD0
// SYM titleByte_80122374=0x80122374
// SYM titleFlagA_80121B78=0x80121B78
// SYM titleFlagB_80121B79=0x80121B79
// SYM titleWord_80122020=0x80122020
// SYM titleWord_8012236C=0x8012236C
// SYM titleTime_801223B8=0x801223B8
// SYM titleHalf_80121B76=0x80121B76
// SYM TitleCallee_8002ACBC=0x8002ACBC
// SYM TitleCallee_8002C888=0x8002C888
typedef struct TitleSprite44 { uint8_t unknown0[40]; uint8_t sprite[4]; } TitleSprite44;
extern uint8_t *mData;
extern void TitleCallee_8002C728(void);
extern int32_t mTitleMode;
extern int32_t titleLevel_80158DD0;
extern uint8_t titleByte_80122374;
extern uint8_t titleFlagA_80121B78;
extern uint8_t titleFlagB_80121B79;
extern int32_t titleWord_80122020;
extern int32_t titleWord_8012236C;
extern int32_t titleTime_801223B8;
extern int16_t titleHalf_80121B76;
extern void TitleCallee_8002ACBC(int32_t level, int32_t a, int32_t b);
extern void TitleCallee_8002C888(int32_t a);

void iTitleLeave(void)
{
    int32_t i;
    int32_t offset;

    for (i = 0, offset = 0x9BD8; i < 6; i++, offset += 44) {
        TitleSprite44 *row = (TitleSprite44 *)(mData + offset);
        if (row->sprite)
            EGSDisplayDeleteSprite((uint8_t *)gTextCamera, (uint8_t *)row);
    }
    TitleCallee_8002C728();
    switch (mTitleMode) {
    case 17:
        titleFlagA_80121B78 = 0;
        titleFlagB_80121B79 = 0;
        titleWord_80122020 = 0;
        TitleCallee_8002ACBC(titleLevel_80158DD0, 1, !titleByte_80122374);
        break;
    case 19:
        TitleCallee_8002ACBC(titleLevel_80158DD0, !titleWord_8012236C, !titleWord_8012236C);
        break;
    case 20:
        titleFlagA_80121B78 = 1;
        titleFlagB_80121B79 = 0;
        titleTime_801223B8 = 0;
        titleByte_80122374 = 1;
        titleHalf_80121B76 = 0;
        TitleCallee_8002C888(5);
        break;
    case 21:
        titleFlagA_80121B78 = 1;
        titleFlagB_80121B79 = 0;
        titleTime_801223B8 = 0;
        titleByte_80122374 = 0;
        titleHalf_80121B76 = 1;
        TitleCallee_8002C888(5);
        break;
    }
}

/* SF3 unit: title_function_061d4 | TitleFunction_061D4 */
/* SF3 retail BIN/TITLE.OVL +0x61D4: TitleFunction_061D4 (596 bytes), the per-frame title update. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round6.c (sf_func_80153E24). TitleFunction_061D4 (offset placeholder): per-frame title update - interface/text update, query windows, mode dispatch and plasma. Renamed labels: D_8014BD18->D_80150B58, D_80156C0C->D_8015744C, D_80158558->D_8015E5E0, D_8015855C->D_8015E5E4, D_80158560->D_8015E5E8, D_80158564->D_8015E5EC, func_800C26D4->func_800C54EC, func_8014CDB8->iRunSelection, func_8014F7D4->func_80153ABC, func_80152EC0->func_80156328, func_801538C4->func_80156548, func_80153D30->iTitleLeave. */
void TitleFunction_061D4(void) {
    extern int32_t D_8015E5E0;
    extern int32_t D_8015E5E4;
    extern int32_t D_8015E5E8;
    extern int32_t D_8015E5EC;
    extern int32_t mData;
    extern int32_t mNewMenu;
    extern uint32_t mTitleMode;
    extern void (*D_8015744C[][8])(void);
    extern void InterfaceAnimate(int32_t);
    extern void TextUpdate(void);
    extern void iRunSelection(int32_t);
    extern void iTitleLeave(void);
    extern void iTitleStart(void);
    extern void iTitlePushMode(int32_t);
    extern void func_80156328(int32_t);
    extern void func_80156548(uint32_t);
    extern void func_800C54EC(int32_t);
    extern void func_80153ABC(void);
    extern uint32_t D_80150B58[];
#define BFT(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; \
    })
    extern uint32_t sysTick __asm__("gSystemTick");
    extern uint8_t titleFlagB_80121B79;
    uint32_t mode;

    mode = mTitleMode;
    InterfaceAnimate(0);
    TextUpdate();
    if (D_8015E5E0 != 0 || D_8015E5E4 != 0) {
        iRunSelection(0);
    }
    if (D_8015E5E8 != 0 || D_8015E5EC != 0) {
        iRunSelection(1);
    }
    if (mode >= 0x11) {
        iTitleLeave();
        return;
    }
    if (mode == 0x10) {
        if (sysTick < 0x28) {
            iTitleStart();
            if (titleFlagB_80121B79 == 0)
                iTitlePushMode(3);
            else
                iTitlePushMode(0);
            return;
        }
        if (gMultiPlayerFlag == 0) {
            TitleSaveScreen(0);
            return;
        }
        iTitleStart();
        iTitlePushMode(0);
        if (gMultiPlayerFlag != 0) {
            iTitlePushMode(8);
            iTitlePushMode(0xD);
        }
        return;
    }
    if (mNewMenu != 0) {
        func_80156328(mNewMenu);
    } else {
        if (D_8015744C[mode][0] != 0) {
            D_8015744C[mode][0]();
        }
        if (mode == mTitleMode) {
            func_80156548(mode);
        }
        if (BFT(D_80150B58, mode)) {
            func_800C54EC(mData + 0x17CE0);
        }
    }
    if (mTitleMode != 3 && mTitleMode < 0x10) {
        func_80153ABC();
    }
}

/* SF3 unit: title_save_screen | TitleSaveScreen */
#include "sf3/recovered.h"

extern int32_t mTitleMode;
extern int32_t mContinueToNextLevel;
extern void iTitleStart(void);
extern void iTitlePushMode(int);

void TitleSaveScreen(uint32_t nextLevel)
{
    mContinueToNextLevel = nextLevel;
    if (mTitleMode == 16) {
        iTitleStart();
        iTitlePushMode(0);
    }
    iTitlePushMode(2);
    iTitlePushMode(5);
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 10);
}

