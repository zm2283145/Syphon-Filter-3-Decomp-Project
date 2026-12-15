/* PAL adaptation of src/recovered/title2_window_animate_01064.c. Each extra text sprite moves subsequent fields by 16 bytes. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf2/recovered.h"

/* SF3 retail BIN/TITLE2.OVL +0x1064 (940 bytes): Title2Function_01064. Placeholder offset name. Title mode 13
 * window animator: on start builds the frame/line styles and the grid lines, then the four highlight lines; on
 * close deletes them; every step animates the border and grid and sizes the highlight box. Called from
 * Title2Function_0160C (title2_window_reveal_160c.c). */
uint8_t Title2Function_01064(uint8_t start, int32_t step)
{
    extern uint8_t *Title2InterfaceBuffer;
    extern uint8_t *mData;
    extern uint8_t D_80150D00[];
    extern uint8_t D_80150D60[];
    extern uint32_t D_8015D228[];
    extern uint32_t D_8015D738[];
    extern uint8_t D_8015DC48[];
    extern void Title2Native_80064664(int32_t kind, void *style, uint32_t *frame, uint32_t *line, uint8_t *packets);
    extern void InterfaceAnimateBorder(int32_t step, int32_t total, uint32_t *frame, uint32_t *line);
    extern void InterfaceAnimateGrid(int32_t step, int32_t cols, int32_t rows, uint8_t *line);
    uint8_t *line = Title2InterfaceBuffer + (0xCCC + PAL_HUD_SHIFT);
    uint8_t *frame;
    uint8_t *q;
    uint8_t *packets;
    int32_t i;
    int16_t x;
    int32_t y;
    int32_t w;
    int32_t a;
    int32_t b;
    int32_t c;

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            frame = (uint8_t *)D_8015D228;
            packets = mData + 0x17CE0;
            line = (uint8_t *)D_8015D738;
            Title2Native_80064664(11, D_80150D00, (uint32_t *)frame, (uint32_t *)line, packets);
            D_8015D738[88] = 0xFFA60058;
            D_8015D738[125] = 0xFFA6FFA8;
            frame += 0x210;
            line += 0x210;
            Title2Native_80064664(9, D_80150D60, (uint32_t *)frame, (uint32_t *)line, packets);
            D_8015D228[140] = 0xFFA6FFAC;
            D_8015D228[136] = 0xFFB0FFAC;
            D_8015D228[236] = 0xFFA60054;
            D_8015D228[238] = 0xFFB00054;
            line = D_8015DC48;
            for (x = -163, i = 0; i < 28; i++, x += 12) {
                if (i < 8)
                    y = -81;
                else if (i < 20)
                    y = -100;
                else
                    y = -81;
                EGSDisplayBuildLineF(line, 0, (x & 0xFFFF) | (y << 16), (x & 0xFFFF) | 0x5F0000);
                *(int16_t *)(line + 4) = 5;
                line += 0x18;
            }
            for (x = -94, i = 0; i < 19; i++, x += 10) {
                y = i < 2 ? -76 : -168;
                w = i < 2 ? 76 : 168;
                EGSDisplayBuildLineF(line, 0, (y & 0xFFFF) | (x << 16), w | (x << 16));
                *(int16_t *)(line + 4) = 5;
                line += 0x18;
            }
            line = Title2InterfaceBuffer + (0xCCC + PAL_HUD_SHIFT);
            q = line;
            for (i = 0; i < 4; i++) {
                EGSDisplayBuildLineF(q, 0xB4645A, 0x4000400, 0x4000400);
                EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, q);
                q += 0x18;
            }
        } else {
            for (i = 0, q = line; i < 4; i++) {
                if (*(uint32_t *)q != 0)
                    EGSDisplayDeletePoly(gTextCamera, q);
                q += 0x18;
            }
        }
    }
    InterfaceAnimateBorder(step, 20, D_8015D228, D_8015D738);
    InterfaceAnimateGrid(step, 28, 19, D_8015DC48);
    b = step * 10 / 12;
    a = step * 40 / 12;
    c = step * 42 / 12;
    *(uint32_t *)(line + 0x10) = ((-120 - a) & 0xFFFF) | 0xC0000;
    *(uint32_t *)(line + 0x14) = ((a - 120) & 0xFFFF) | 0xC0000;
    *(uint32_t *)(line + 0x28) = ((12 - b) << 16) | 0xFF88;
    *(uint32_t *)(line + 0x2C) = ((c + 12) << 16) | 0xFF88;
    *(uint32_t *)(line + 0x40) = ((120 - a) & 0xFFFF) | 0xC0000;
    *(uint32_t *)(line + 0x44) = ((a + 120) & 0xFFFF) | 0xC0000;
    *(uint32_t *)(line + 0x58) = ((12 - b) << 16) | 0x78;
    *(uint32_t *)(line + 0x5C) = ((c + 12) << 16) | 0x78;
    return 1;
}
