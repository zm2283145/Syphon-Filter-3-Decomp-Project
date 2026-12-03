/* SF3 retail BIN/TITLE2.OVL +0x5980. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int16_t *Title2Native_800AA4AC(int32_t window);
extern void iSetSelection(int32_t cursor, int32_t x, int32_t y, int32_t width, int32_t height);

void Title2SelectWindow_5980(int32_t index)
{
    int16_t *rect = Title2Native_800AA4AC(*(int32_t *)(mData + index * 4 + 0x8004));
    rect[1] += 2;
    rect[3] -= 4;
    iSetSelection(0, rect[0], rect[1], rect[2], rect[3]);
}
