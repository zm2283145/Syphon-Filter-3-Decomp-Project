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
