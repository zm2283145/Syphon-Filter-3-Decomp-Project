/* SF3 retail BIN/TITLE2.OVL +0x160C..0x195C: the title window reveal
 * animator, its title-mode dispatcher and iSetSelection, linked as one
 * 848-byte .text. */
#include "sf2/recovered.h"

extern uint8_t *Title2InterfaceBuffer;
extern uint8_t *mData;
extern int32_t mTitleMode;
extern uint8_t D_80150AE8[];
extern uint32_t D_8015D228[];
extern uint32_t D_8015D738[];
extern uint32_t D_8015DC48[];
extern void Title2Native_80064664(int32_t kind, void *style, uint32_t *frame, uint32_t *line, uint8_t *packets);
extern void Title2Native_80064858(uint32_t *line, int32_t cols, int32_t rows, int32_t x, int32_t y,
                                  int32_t dx, int32_t dy, int32_t w, int32_t h);
extern void InterfaceAnimateBorder(int32_t step, int32_t total, uint32_t *frame, uint32_t *line);
extern void InterfaceAnimateGrid(int32_t step, int32_t cols, int32_t rows, uint32_t *line);
extern uint8_t Title2Function_009B8(uint8_t start, int32_t step);
extern uint8_t Title2Function_00C9C(uint8_t start, int32_t step);
extern uint8_t Title2Function_01064(uint8_t start, int32_t step);
extern uint8_t Title2Function_01410(uint8_t start, int32_t step);

uint8_t Title2Function_0160C(uint8_t start, int32_t step)
{
    uint8_t *iface = Title2InterfaceBuffer;
    uint8_t *line = iface + 3276;

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            Title2Native_80064664(13, D_80150AE8, D_8015D228, D_8015D738, mData + 0x17CE0);
            Title2Native_80064858(D_8015DC48, 20, 10, -124, 120, -42, 58, 5, 6);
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
    InterfaceAnimateBorder(step, 13, D_8015D228, D_8015D738);
    InterfaceAnimateGrid(step, 20, 10, D_8015DC48);
    return 1;
}

uint8_t Title2Function_017F4(uint8_t start, int32_t step)
{
    if (mTitleMode == 8)
        return Title2Function_00C9C(start, step);
    if (mTitleMode == 9)
        return Title2Function_01410(start, step);
    if (mTitleMode == 13)
        return Title2Function_01064(start, step);
    if (mTitleMode == 15)
        return Title2Function_009B8(start, step);
    return Title2Function_0160C(start, step);
}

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
