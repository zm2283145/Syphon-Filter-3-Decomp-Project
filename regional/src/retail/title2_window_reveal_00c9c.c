/* PAL adaptation of src/recovered/title2_window_reveal_00c9c.c. Each extra text sprite moves subsequent fields by 16 bytes. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include <stdint.h>

extern uint8_t *Title2InterfaceBuffer;
extern uint8_t *mData;
extern uint32_t D_8015D228[], D_8015D738[], D_8015DC48[];
extern uint32_t D_8015D974, D_8015D970, D_8015D8B4, D_8015D8B0;
extern uint32_t D_8015D478, D_8015D480, D_8015D728, D_8015D730;
extern uint8_t D_80150C18[], D_80150C80[];
extern void *gTextCamera;
extern void Title2Native_80064664(int32_t, void *, void *, void *, uint8_t *);
extern void EGSDisplayBuildLineF(uint8_t *, int32_t, uint32_t, uint32_t);
extern void EGSDisplayDeletePoly(void *, uint8_t *);
extern void EGSDisplayAddPoly(void *, uint8_t *);
extern void InterfaceAnimateBorder(int32_t, int32_t, uint32_t *, uint32_t *);
extern void InterfaceAnimateGrid(int32_t, int32_t, int32_t, uint32_t *);

uint8_t Title2Function_00C9C(uint8_t start, int32_t step)
{
    uint8_t *line = Title2InterfaceBuffer + (0xCCC + PAL_HUD_SHIFT);
    uint8_t *frame, *packets, *interface;
    int32_t i, coordinate, left, right;

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            frame = (uint8_t *)D_8015D228;
            packets = mData + 0x17CE0;
            line = (uint8_t *)D_8015D738;
            Title2Native_80064664(12, D_80150C18, frame, line, packets);
            frame += 0x240;
            line += 0x240;
            D_8015D8B0 = D_8015D8B4 = D_8015D970 = D_8015D974 = 0x04000400;
            Title2Native_80064664(15, D_80150C80, frame, line, packets);
            D_8015D478 = 0xFFBCFF98;
            D_8015D480 = 0xFFB0FF9E;
            D_8015D728 = 0xFFBC005B;
            D_8015D730 = 0xFFB0004D;
            line = (uint8_t *)D_8015DC48;
            coordinate = -163;
            i = 0;
            do {
                int32_t top;
                if (i < 7)
                    top = -68;
                else if (i < 19)
                    top = -100;
                else if (i == 19)
                    top = -90;
                else
                    top = -68;
                EGSDisplayBuildLineF(line, 0, (coordinate & 0xFFFF) | ((uint32_t)top << 16),
                                     (coordinate & 0xFFFF) | 0x5F0000);
                *(int16_t *)(line + 4) = 5;
                line += 24;
                coordinate += 12;
            } while (++i < 28);
            coordinate = -94;
            for (i = 0; i < 19; i++) {
                left = i < 3 ? -82 : -168;
                if (i == 0)
                    right = 62;
                else
                    right = i < 3 ? 72 : 168;
                EGSDisplayBuildLineF(line, 0, (left & 0xFFFF) | ((uint32_t)coordinate << 16),
                                     right | ((uint32_t)coordinate << 16));
                *(int16_t *)(line + 4) = 5;
                line += 24;
                coordinate += 10;
            }
            interface = Title2InterfaceBuffer;
            line = interface + (0xCCC + PAL_HUD_SHIFT);
            if (*(uint32_t *)line == 0) {
                EGSDisplayBuildLineF(line, 0xB4645A, 0x190004, 0x1D0000);
                EGSDisplayAddPoly(gTextCamera, line);
            }
            if (*(uint32_t *)(interface + (0xCE4 + PAL_HUD_SHIFT)) == 0) {
                uint8_t *middle = interface + (0xCE4 + PAL_HUD_SHIFT);
                EGSDisplayBuildLineF(middle, 0xB4645A, 0x1D0000, 0x1D0000);
                EGSDisplayAddPoly(gTextCamera, middle);
            }
            EGSDisplayBuildLineF(interface + (0xCFC + PAL_HUD_SHIFT), 0xB4645A, 0x510000, 0x55FFFC);
        } else {
            uint8_t *entry;
            for (i = 0, entry = line; i < 3; i++, entry += 24) {
                if (*(int32_t *)entry)
                    EGSDisplayDeletePoly(gTextCamera, entry);
            }
        }
    }
    InterfaceAnimateBorder(step, 27, D_8015D228, D_8015D738);
    InterfaceAnimateGrid(step, 28, 19, D_8015DC48);
    *(uint32_t *)(line + 0x2C) = (uint32_t)(step * 52 / 12 + 29) << 16;
    if (step >= 10) {
        if (*(int32_t *)(line + 0x30) == 0)
            EGSDisplayAddPoly(gTextCamera, line + 0x30);
    } else {
        if (*(int32_t *)(line + 0x30) != 0)
            EGSDisplayDeletePoly(gTextCamera, line + 0x30);
    }
    return 1;
}
