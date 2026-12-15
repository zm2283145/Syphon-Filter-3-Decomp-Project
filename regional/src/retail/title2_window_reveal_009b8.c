/* PAL adaptation of src/recovered/title2_window_reveal_009b8.c. Each extra text sprite moves subsequent fields by 16 bytes. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* SF3 USA retail TITLE2 +0x9B8..+0xC9C: complete mode-15 window reveal.
 * The dispatcher at +0x17F4 calls this entry separately from +0xC9C.
 * On its first step it builds 21 border pieces and a 28-by-19 line grid,
 * or removes the three interface polygons when closing. Subsequent work
 * uses the existing interface animation APIs and observed cursor stores.
 * The line cursor is shared between the border and grid build phases,
 * as in retail; it is not replaced with the initial interface pointer.
 * Original name unknown. No prototype C or independent data credit.
 */
#include <stdint.h>

extern uint8_t *Title2InterfaceBuffer;
extern uint8_t *mData;
extern uint32_t D_8015D228[], D_8015D738[], D_8015DC48[];
extern uint8_t D_80150B58[], D_80150B90[], D_80150C08[];
extern void *gTextCamera;
extern void Title2Native_80064664(int32_t, void *, void *, void *, uint8_t *);
extern void EGSDisplayBuildLineF(uint8_t *, int32_t, uint32_t, uint32_t);
extern void EGSDisplayDeletePoly(void *, uint8_t *);
extern void EGSDisplayAddPoly(void *, uint8_t *);
extern void InterfaceAnimateBorder(int32_t, int32_t, uint32_t *, uint32_t *);
extern void InterfaceAnimateGrid(int32_t, int32_t, int32_t, uint32_t *);

uint8_t Title2Function_009B8(uint8_t start, int32_t step)
{
    uint8_t *line = Title2InterfaceBuffer + (0xCCC + PAL_HUD_SHIFT);
    uint8_t *frame, *packets;
    int32_t i, coordinate, left, right;

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            frame = (uint8_t *)D_8015D228;
            packets = mData + 0x17CE0;
            line = (uint8_t *)D_8015D738;
            Title2Native_80064664(6, D_80150B58, frame, line, packets);
            frame += 0x120;
            line += 0x120;
            Title2Native_80064664(14, D_80150B90, frame, line, packets);
            Title2Native_80064664(1, D_80150C08, frame + 0x2A0, line + 0x2A0, packets);
            line = (uint8_t *)D_8015DC48;
            coordinate = -163;
            for (i = 0; i < 28; i++) {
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
            }
            coordinate = -94;
            for (i = 0; i < 19; i++) {
                left = i < 3 ? -82 : -168;
                if (i == 0)
                    right = 62;
                else {
                    right = 168;
                    if (i < 3)
                        right = 72;
                }
                EGSDisplayBuildLineF(line, 0, (left & 0xFFFF) | ((uint32_t)coordinate << 16),
                                     right | ((uint32_t)coordinate << 16));
                *(int16_t *)(line + 4) = 5;
                line += 24;
                coordinate += 10;
            }
        } else {
            uint8_t *entry;
            for (i = 0, entry = line; i < 3; i++, entry += 24) {
                if (*(int32_t *)entry)
                    EGSDisplayDeletePoly(gTextCamera, entry);
            }
        }
    }
    InterfaceAnimateBorder(step, 21, D_8015D228, D_8015D738);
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
