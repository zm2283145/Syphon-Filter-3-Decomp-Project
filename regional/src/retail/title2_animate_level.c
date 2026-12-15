/* PAL adaptation of src/recovered/title2_animate_level.c. Each extra text sprite moves subsequent fields by 16 bytes. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* SF3 retail BIN/TITLE2.OVL +0x1410: AnimateLevel. Exact at its own bytes; the standalone .text adds 4 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round9.c (AnimateLevel, SF2 637040a). SF3 interface lines at gInterface+(0xCCC + PAL_HUD_SHIFT)/+(0xCE4 + PAL_HUD_SHIFT) (SF2 +0xCC8/+0xCE0) and frame packets at mData+0x17CE0 (SF2 +0x19CB4); same C as TITLE AnimateLevel. Renamed SF2-address labels: D_8014BC88->D_80150DB0, D_80157388->D_8015D228, D_801578F8->D_8015D738, D_80157E68->D_8015DC48, TitleCallee_800621C4->TitleCallee_80064664, TitleCallee_800623B8->TitleCallee_80064858. */
/* AnimateLevel: Title level-select panel animation: builds or deletes the two frame lines and animates the border and grid. */
uint8_t AnimateLevel(uint8_t start, int32_t step)
{
    extern int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *object);
    /* gInterface read as a one-element array (retail keeps its address in a saved register). */
    extern uint8_t *interface[] __asm__("gInterface");
    extern uint8_t *mData;
    extern uint8_t D_80150DB0[];
    extern uint32_t D_8015D228[];
    extern uint32_t D_8015D738[];
    extern uint32_t D_8015DC48[];
    extern void TitleCallee_80064664(int32_t kind, void *style, uint32_t *frame, uint32_t *line,
                                     uint8_t *packets);
    extern void TitleCallee_80064858(uint32_t *line, int32_t cols, int32_t rows, int32_t x,
                                     int32_t y, int32_t dx, int32_t dy, int32_t w, int32_t h);
    extern void InterfaceAnimateBorder(int32_t step, int32_t total, uint32_t *frame,
                                       uint32_t *line);
    extern void InterfaceAnimateGrid(int32_t step, int32_t cols, int32_t rows, uint32_t *line);
    uint8_t *line = interface[0] + (0xCCC + PAL_HUD_SHIFT);
    uint8_t *iface = line - (0xCCC + PAL_HUD_SHIFT);

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            TitleCallee_80064664(14, D_80150DB0, D_8015D228, D_8015D738, mData + 0x17CE0);
            TitleCallee_80064858(D_8015DC48, 16, 18, -90, 102, -95, 88, 5, 6);
            iface = interface[0];
            line = iface + (0xCCC + PAL_HUD_SHIFT);
            EGSDisplayBuildLineF(line, 0xB4645A, 0x61FF99, 0x61FF99);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
            line = iface + (0xCE4 + PAL_HUD_SHIFT);
            EGSDisplayBuildLineF(line, 0xB4645A, 0x58FF99, 0x61FF99);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
        } else {
            EGSDisplayDeletePoly(gTextCamera, line);
            line = iface + (0xCE4 + PAL_HUD_SHIFT);
            EGSDisplayDeletePoly(gTextCamera, line);
        }
    } else {
        *(int32_t *)(iface + (0xCDC + PAL_HUD_SHIFT)) = ((-103 - (-(step * 116) / 12)) & 0xFFFF) | 0x610000;
    }
    InterfaceAnimateBorder(step, 14, D_8015D228, D_8015D738);
    InterfaceAnimateGrid(step, 16, 18, D_8015DC48);
    return 1;
}
