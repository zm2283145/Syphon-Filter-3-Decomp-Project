/* SF3 unit: title_modify_mp_bool | iModifyMpBool */
#include "sf3/recovered.h"

/* SF2's mapped callee is TextSetStringIntensity. The corresponding SF3
 * callee role is inferred; its original SF3 symbol is not available. */
extern void sf3_text_set_string_intensity_role(uint32_t string, uint32_t red,
                                                uint32_t green, uint32_t blue);

void iModifyMpBool(const uint32_t *objects, uint32_t enabled)
{
    if (enabled) {
        sf3_text_set_string_intensity_role(objects[0], 55, 65, 100);
        sf3_text_set_string_intensity_role(objects[1], 180, 180, 240);
    } else {
        sf3_text_set_string_intensity_role(objects[0], 180, 180, 240);
        sf3_text_set_string_intensity_role(objects[1], 55, 65, 100);
    }
}

/* SF3 unit: title2_i_reinit_mp_info | iReinitMpInfo */
/* SF3 retail BIN/TITLE2.OVL +0x978, 64 bytes.
 * iReinitMpInfo: counterpart name from the SF2 SYPHON.MAP, ported from the
 * SF2 reconstruction in src/recovered/title_overlay_ovla.c (MIT). SF3 only
 * relocates gMpGameInfo to 0x8012D6AC. */
#include "sf2/recovered.h"

void iReinitMpInfo(void)
{
    typedef struct { uint8_t unknown_00[40]; int32_t word[7]; } SfMpGameInfo68;
    extern SfMpGameInfo68 gMpGameInfo[];
    SfMpGameInfo68 *info;
    int32_t i;
    for (i = 0; i < 2; i++) {
        info = &gMpGameInfo[i];
        info->word[0] = 0;
        info->word[1] = 0;
        info->word[2] = 0;
        info->word[3] = 0;
        info->word[4] = 0;
        info->word[5] = 0;
        info->word[6] = 0;
    }
}

/* SF3 unit: title2_window_reveal_009b8 | Title2Function_009B8 */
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
    uint8_t *line = Title2InterfaceBuffer + 0xCCC;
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

/* SF3 unit: title2_window_reveal_00c9c | Title2Function_00C9C */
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
    uint8_t *line = Title2InterfaceBuffer + 0xCCC;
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
            line = interface + 0xCCC;
            if (*(uint32_t *)line == 0) {
                EGSDisplayBuildLineF(line, 0xB4645A, 0x190004, 0x1D0000);
                EGSDisplayAddPoly(gTextCamera, line);
            }
            if (*(uint32_t *)(interface + 0xCE4) == 0) {
                uint8_t *middle = interface + 0xCE4;
                EGSDisplayBuildLineF(middle, 0xB4645A, 0x1D0000, 0x1D0000);
                EGSDisplayAddPoly(gTextCamera, middle);
            }
            EGSDisplayBuildLineF(interface + 0xCFC, 0xB4645A, 0x510000, 0x55FFFC);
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

/* SF3 unit: title2_window_animate_01064 | Title2Function_01064 */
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
    uint8_t *line = Title2InterfaceBuffer + 0xCCC;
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
            line = Title2InterfaceBuffer + 0xCCC;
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

/* SF3 unit: title2_animate_level | AnimateLevel */
/* SF3 retail BIN/TITLE2.OVL +0x1410: AnimateLevel. Exact at its own bytes; the standalone .text adds 4 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round9.c (AnimateLevel, SF2 637040a). SF3 interface lines at gInterface+0xCCC/+0xCE4 (SF2 +0xCC8/+0xCE0) and frame packets at mData+0x17CE0 (SF2 +0x19CB4); same C as TITLE AnimateLevel. Renamed SF2-address labels: D_8014BC88->D_80150DB0, D_80157388->D_8015D228, D_801578F8->D_8015D738, D_80157E68->D_8015DC48, TitleCallee_800621C4->TitleCallee_80064664, TitleCallee_800623B8->TitleCallee_80064858. */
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
    uint8_t *line = interface[0] + 0xCCC;
    uint8_t *iface = line - 0xCCC;

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            TitleCallee_80064664(14, D_80150DB0, D_8015D228, D_8015D738, mData + 0x17CE0);
            TitleCallee_80064858(D_8015DC48, 16, 18, -90, 102, -95, 88, 5, 6);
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
    InterfaceAnimateBorder(step, 14, D_8015D228, D_8015D738);
    InterfaceAnimateGrid(step, 16, 18, D_8015DC48);
    return 1;
}

/* SF3 unit: title2_window_reveal_160c | Title2Function_0160C Title2Function_017F4 iSetSelection */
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

/* SF3 unit: title2_function_0195c | Title2Function_0195C iKillCursor */
/* SF3 retail BIN/TITLE2.OVL +0x195C and +0x1BAC, linked as one 688-byte .text.
 * Neither routine has an SF1/SF2 source; both are written from the retail
 * disassembly. Title2Function_0195C is named by file offset; iKillCursor
 * keeps the name the existing TITLE2 rows already link at 0x801524FC.
 * Title2Function_0195C steps selection rectangle `index` toward its target
 * (snapping once within one step) and writes the four packed corner words.
 * iKillCursor clears that rectangle, retargets it to zero with iSetSelection
 * and steps it once. */
#include "sf2/recovered.h"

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
extern void iSetSelection(int32_t index, int32_t x, int32_t y, int32_t w, int32_t h);

#define SF_ABS(v) ((v) < 0 ? -(v) : (v))

void Title2Function_0195C(int32_t index)
{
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
}

void iKillCursor(int32_t index)
{
    int32_t *xy = (int32_t *)&mTitleSelection;
    int32_t *b = &xy[index * 2];
    int32_t *wh = xy + 1;
    int32_t *a = &wh[index * 2];

    *a = 0;
    *b = 0;
    iSetSelection(index, 0, 0, 0, 0);
    Title2Function_0195C(index);
}

/* SF3 unit: title2_function_01c0c | Title2Function_01C0C */
/* SF3 retail BIN/TITLE2.OVL +0x1C0C..+0x1F7C: Title2Function_01C0C (880 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* Title2Function_01C0C (offset placeholder; TITLE2 copy of TitleFunction_00D10): title query windows for title modes 4/7, 8, 13 and 15. Renamed labels: D_80150B60->D_80150E48. */
/* Title2Function_01C0C: Title query windows: removes the two title query windows, then for title modes 4/7, 8 and 13 creates the matching window set (colour, justification) from the rectangle table and adds the prompt strings. */
void Title2Function_01C0C(void)
{
    struct Rect { int32_t x; int32_t y; int32_t w; int32_t h; };
    extern uint8_t *mData;
    extern uint32_t mTitleMode;
    extern struct Rect D_80150E48[];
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
        w1 = TextAddWindow(D_80150E48[0].x, D_80150E48[0].y, D_80150E48[0].w, D_80150E48[0].h);
        TextSetWindowColor(w1, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w1, 1);
        *(int32_t *)(mData + 0x9a90) = w1;
        TextAddString(w1, D_8015E730, -1, 0);
        TextAddString(*(int32_t *)(mData + 0x9a90), D_8015E728, -1, 0);
        break;
    case 8:
        rect = &D_80150E48[1].x;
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
        w5 = TextAddWindow(D_80150E48[3].x, D_80150E48[3].y, D_80150E48[3].w, D_80150E48[3].h);
        TextSetWindowColor(w5, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w5, -1);
        *(int32_t *)(mData + 0x9a90) = w5;
        TextAddString(w5, D_8015E728, -1, 0);
        break;
    case 15:
        w1 = TextAddWindow(-178, -103, 68, 50);
        TextSetWindowColor(w1, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w1, 1);
        *(int32_t *)(mData + 0x9a90) = w1;
        TextAddString(w1, D_8015E730, -1, 0);
        w4 = TextAddWindow(100, 77, 84, 20);
        TextSetWindowColor(w4, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w4, -1);
        *(int32_t *)(mData + 0x9a94) = w4;
        TextAddString(w4, D_8015E724, -1, 0);
        TextAddString(*(int32_t *)(mData + 0x9a94), D_8015E728, -1, 0);
        break;
    }
}

/* SF3 unit: title2_i_title_set_mode | iTitleSetMode */
/* SF3 retail BIN/TITLE2.OVL +0x201C: iTitleSetMode, a 432-byte .text.
 * No SF1/SF2 source; written from the retail disassembly. The name is the
 * one the existing TITLE2 rows already link at 0x8015296C. */
#include "sf2/recovered.h"
#include "sf3/mp_game_info.h"

typedef struct SfTitleModeDesc {
    void (*leave)(void);
    uint8_t unknown_04[28];
} SfTitleModeDesc;

extern SfTitleModeDesc mTitleModeTable[];
extern int32_t mTitleMode;
extern int32_t mNewMenu;
extern int32_t mCurItem[2];
extern uint32_t D_8015D110, D_8015D114, D_8015D118[5];
extern int32_t mMpPositions[2];
extern uint8_t gEOLMultiPlayerDone;
extern uint32_t D_8015C6BC[27];
typedef struct { uint8_t unknown[16]; int32_t xy[4]; } TitleCorner;
extern TitleCorner mTitleSelectionCorners[2];
extern int32_t mTitleSelection[12];
extern void iRemoveWindows(void);

void iTitleSetMode(int32_t mode)
{
    void (*leave)(void) = mTitleModeTable[mTitleMode].leave;
    int32_t i;

    if (leave)
        leave();
    mTitleMode = mode;
    if (mode == 15 || mode != 8) {
        mNewMenu = 1;
        mCurItem[0] = 0;
    } else {
        int32_t *item = mCurItem;
        SfMpPlayer *player = gMpGameInfo.player;

        D_8015D114 = 2;
        D_8015D110 = 0;
        D_8015D118[0] = 3;
        i = 0;
    next_player:
        player->flags8 = 0;
        if (!gEOLMultiPlayerDone) {
            player->flags0 = 0;
            strcpy((char *)player, (const char *)D_8015C6BC[0]);
        }
        *item++ = 0;
        mMpPositions[i] = 1;
        i++;
        player++;
        if (i < 2)
            goto next_player;
        mNewMenu = 7;
    }
    if (mode == 0) {
        int32_t j;

        mTitleSelectionCorners[0].xy[3] = 0;
        mTitleSelectionCorners[0].xy[2] = 0;
        mTitleSelectionCorners[0].xy[1] = 0;
        mTitleSelectionCorners[0].xy[0] = 0;
        mTitleSelectionCorners[1].xy[3] = 0;
        mTitleSelectionCorners[1].xy[2] = 0;
        mTitleSelectionCorners[1].xy[1] = 0;
        mTitleSelectionCorners[1].xy[0] = 0;
        for (j = 0; j < 6; j++) {
            mTitleSelection[j * 2] = mTitleSelection[j * 2 + 1] = 0;
        }
    }
    iRemoveWindows();
}

/* SF3 unit: title2_i_title_push_mode | iTitlePushMode */
/* SF3 retail BIN/TITLE2.OVL +0x21CC: iTitlePushMode (SF2 SYPHON.MAP name; SF3 callers
 * already bind this address as iTitlePushMode). */
#include "sf2/recovered.h"

typedef struct TitleModeStackEntry {
    int16_t item;
    int16_t mode;
} TitleModeStackEntry;

extern int32_t mTitleMode;
extern int32_t mTitleModeStackDepth;
extern int32_t mCurItem;
extern TitleModeStackEntry mTitleModeStack[];
extern void iTitleSetMode(int32_t mode);

void iTitlePushMode(int32_t mode)
{
    if (mTitleMode != 3) {
        mTitleModeStack[mTitleModeStackDepth].mode = mTitleMode;
        mTitleModeStack[mTitleModeStackDepth++].item = mCurItem;
    }
    iTitleSetMode(mode);
}

/* SF3 unit: title2_i_title_pop_mode | iTitlePopMode */
/* SF3 retail BIN/TITLE2.OVL +0x223C: iTitlePopMode (SF2 SYPHON.MAP name; SF3 callers
 * bind this address as iTitlePopMode). */
#include "sf2/recovered.h"

typedef struct TitleModeStackEntry {
    int16_t item;
    int16_t mode;
} TitleModeStackEntry;

extern int32_t mTitleMode;
extern int32_t mTitleModeStackDepth;
extern int32_t mCurItem;
extern TitleModeStackEntry mTitleModeStack[];
extern void iOperationFlush(void);
extern void iTitleSetMode(int32_t mode);

void iTitlePopMode(void)
{
    if (mTitleModeStackDepth >= 2) {
        if (mTitleMode != 1 && mTitleMode != 5 && mTitleMode != 7) {
            iOperationFlush();
        }
        mTitleModeStackDepth--;
        while (mTitleModeStack[mTitleModeStackDepth].mode == 5) {
            mTitleModeStackDepth--;
        }
        iTitleSetMode(mTitleModeStack[mTitleModeStackDepth].mode);
        mCurItem = mTitleModeStack[mTitleModeStackDepth].item;
    }
}

/* SF3 unit: title2_i_setup_text_pointers | iSetupTextPointers */
/* SF3 retail BIN/TITLE2.OVL +0x23C4: iSetupTextPointers. Ported from the SF2 recovered
 * src/recovered/title_overlay_round39.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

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

/* SF3 unit: title2_i_title_start | iTitleStart */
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

/* SF3 unit: title2_title2shutdown_2760 | Title2Shutdown_2760 */
/* SF3 retail BIN/TITLE2.OVL +0x2760. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t title2Pool_80122720;
extern uint8_t title2Entries_8015E2D8[];
extern void Title2Native_801482B0(void);
extern void Title2Native_800129C8(int32_t pool, uint8_t *entry);
extern void Title2Native_80026E94(uint8_t *data);
extern void Title2Callee_1F7C(void);
extern void Title2Native_80015D50(void);

void Title2Shutdown_2760(void)
{
    Title2Native_801482B0();
    Title2Native_800129C8(title2Pool_80122720, title2Entries_8015E2D8);
    Title2Native_800129C8(title2Pool_80122720, title2Entries_8015E2D8 + 32);
    Title2Native_80026E94(mData + 0x18CEC);
    InterfaceForceOff(0, 1);
    Title2Callee_1F7C();
    Title2Native_80015D50();
}


/* SF3 unit: title2_title2save_finished_27e0 | Title2SaveFinished_27E0 */
/* SF3 retail BIN/TITLE2.OVL +0x27E0. Name is a guess; body equals the save-finished branch
 * of SF2 iSaveReallyComplete (mData+0x9A7C = 6, pop mode unless mode 8, kill both cursors). */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t mTitleMode;
extern void iTitlePopMode(void);
extern void iKillCursor(int32_t cursor);

void Title2SaveFinished_27E0(void)
{
    *(int32_t *)(mData + 0x9A7C) = 6;
    if (mTitleMode != 8) {
        iTitlePopMode();
    }
    iKillCursor(0);
    iKillCursor(1);
}

/* SF3 unit: title2_title2card_check_2c08 | Title2CardCheck_2C08 */
/* SF3 retail BIN/TITLE2.OVL +0x2C08. Name is a guess: memory-card operation check; on
 * failure retries through the stored callback up to ten times, then restarts the title
 * and shows the card query. Returns 1 when the operation succeeded. */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern uint8_t *mQueryData;
extern int32_t Title2Native_80101E50(uint8_t *a, uint8_t *b, int32_t c);
extern void iOperationFlush(void);
extern void iTitleRestart(void);
extern void iQuery(void *text, int32_t a, int32_t b, int32_t c);

int32_t Title2CardCheck_2C08(void)
{
    void (*retry)(int32_t);
    if (!Title2Native_80101E50(mData + 4, mData + 0x4004, *(int32_t *)(mData + 0x9A84))) {
        return 1;
    }
    iOperationFlush();
    if (++*(int32_t *)(mData + 0x9A80) < 10) {
        retry = *(void (**)(int32_t))(mData + 0x9A8C);
        if (retry) {
            retry(1);
            return 0;
        }
    }
    iTitleRestart();
    iQuery(*(void **)(mQueryData + 8), 1, 0, 0);
    return 0;
}

/* SF3 unit: title2_title2show_query_2cd4 | Title2ShowQuery_2CD4 */
/* SF3 retail BIN/TITLE2.OVL +0x2CD4. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void *title2QueryText_8015E91C;
extern void iQuery(void *text, int32_t a, int32_t b, int32_t c);

void Title2ShowQuery_2CD4(void)
{
    iQuery(title2QueryText_8015E91C, 1, 0, 0);
}

/* SF3 unit: title2_title2show_query_2d04 | Title2ShowQuery_2D04 */
/* SF3 retail BIN/TITLE2.OVL +0x2D04. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void *title2QueryText_8015E920;
extern void iQuery(void *text, int32_t a, int32_t b, int32_t c);

void Title2ShowQuery_2D04(void)
{
    iQuery(title2QueryText_8015E920, 1, 0, 0);
}

/* SF3 unit: title2_title2push_mode_query_2d34 | Title2PushModeQuery_2D34 */
/* SF3 retail BIN/TITLE2.OVL +0x2D34. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void *title2QueryText_8015E8E8;
extern void iTitlePushMode(int32_t mode);
extern int32_t Title2Check_2C08(void);
extern void Title2QueryCallback_27E0(void);
extern void iQuery(void *text, int32_t a, int32_t b, void (*callback)(void));

void Title2PushModeQuery_2D34(void)
{
    iTitlePushMode(5);
    if (Title2Check_2C08()) {
        iQuery(title2QueryText_8015E8E8, 1, 1, Title2QueryCallback_27E0);
    }
}

/* SF3 unit: title2_load_settings_complete | Title2LoadSettingsComplete */
/* Adapted from SF2 src/recovered/overlay_sweep_round12.c and SF3 title_i_load_settings_complete.c.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf2/recovered.h"

/* TITLE2 +0x2D7C. Apply the two validated settings blocks or retry the
 * card operation. The menu can override the saved controller selection. */
#ifdef SF_PS1_MATCHING
#define SETTINGS_REG(reg) __asm__(reg)
#define SETTINGS_KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#else
#define SETTINGS_REG(reg)
#define SETTINGS_KEEP(x) ((void)0)
#endif
void Title2LoadSettingsComplete(void)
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
    typedef struct { uint8_t preset; uint8_t pad[7]; uint8_t joy[10][5]; } Controls;
    extern struct { uint8_t pad[0x44]; Controls ctrl; } gSettings;
    extern int16_t selectedController, selectedLayout, applyLayout;
    extern int32_t storedLayout, previousCheats;
    extern void Title2Function_06704(void);
#ifdef SF_PS1_MATCHING
    /* Eight bytes separate the outgoing argument area from saved s0. */
    volatile int32_t framePad[2];
#endif
    Data *d = mData;
    register uint8_t *settings SETTINGS_REG("$17") = &d->o0;
    int32_t i;
    uint8_t *cheat = d->cheat;

    if (bcmp(settings, d->copy, 60) == 0 && bcmp(cheat, d->cheatCopy, 4) == 0) {
        uint8_t *s;
        register uint8_t *q SETTINGS_REG("$8");
        register Controls *ctrl SETTINGS_REG("$12");
        register int preset SETTINGS_REG("$6");
        int column;
        register uint8_t *base SETTINGS_REG("$11");
        i = 0;
        s = settings;
        base = (uint8_t *)&gSettings;
        SETTINGS_KEEP(base);
        ctrl = (Controls *)(base + 0x44);
        SETTINGS_KEEP(ctrl);
        q = (uint8_t *)ctrl;
        SETTINGS_KEEP(q);
        column = *(uint8_t *)&D_8012D6F8;
        GOPT.a = d->o0;
        GOPT.b = d->o1;
        GOPT.c = d->o2;
        GOPT2.a = d->o3;
        GOPT2.b = d->o4;
        GOPT2.c = d->o5;
        MPOPT.m0 = d->mp0;
        preset = base[0x44];
        MPOPT.m1 = d->mp1;
        for (; i < 10; i++) {
            uint8_t *r = q + 8;
            uint8_t *p = s + 10;
            register uint8_t *end SETTINGS_REG("$5") = q + 13;
            SETTINGS_KEEP(end);
            do {
                *r++ = *p++;
            } while ((int32_t)(uintptr_t)r < (int32_t)(uintptr_t)end);
            s += 5;
            q += 5;
        }
        if (applyLayout) {
            storedLayout = selectedLayout;
            ctrl->joy[preset][selectedController] = storedLayout;
        } else {
            storedLayout = ctrl->joy[preset][column];
        }
        SETTINGS_KEEP(settings);
        gSplitVertical = (*(uint32_t *)(settings + 4) >> 18) & 1;
        SysSoundSetMasterVolume(0, settings[7]);
        SysSoundSetMasterVolume(1, settings[8]);
        SysSoundSetMasterVolume(2, settings[9]);
        SysSoundSetStereoFlag((*(uint32_t *)(settings + 4) >> 19) & 1);
        {
            register uint8_t *dst SETTINGS_REG("$4") = gCheatInfo;
            SETTINGS_KEEP(dst);
            EGSMiscMemcpy(dst, cheat, 1);
        }
        if (previousCheats != -1 && previousCheats != *(int32_t *)gCheatInfo)
            Title2Function_06704();
        return;
    }
    if (++*(int32_t *)((uint8_t *)mData + 0x9A80) < 10) {
        (*(void (**)(int32_t))((uint8_t *)mData + 0x9A8C))(1);
    }
    #undef GOPT
    #undef GOPT2
    #undef MPOPT
}

/* SF3 unit: title2_title2start_card_operation_3088 | Title2StartCardOperation_3088 */
/* SF3 retail BIN/TITLE2.OVL +0x3088. Name is a guess: prepares the memory-card file
 * operation (name template, size 256, block 512, retry callback = itself) and queues
 * operation 2 with its completion/failure handlers. */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t title2SaveName_80150ED4[];
extern void *title2OperationDone_8015CCDC;
extern void *title2OperationFail_8015CCE0;
extern void iOperationPush(int32_t operation);
extern void Title2LoadSettingsComplete(void);
extern void Title2ShowQuery_2CD4(void);
extern void *memcpy(void *destination, const void *source, uint32_t size);

void Title2StartCardOperation_3088(int32_t start)
{
    if (start) {
        int32_t *name = (int32_t *)(mData + 0x9A38);
        memcpy(name, title2SaveName_80150ED4, 21);
        *(int32_t *)(mData + 0x9A84) = 256;
        *(int32_t *)(mData + 0x9A88) = 512;
        *(void (**)(int32_t))(mData + 0x9A8C) = Title2StartCardOperation_3088;
        iOperationPush(2);
        title2OperationDone_8015CCDC = Title2LoadSettingsComplete;
        title2OperationFail_8015CCE0 = Title2ShowQuery_2CD4;
    }
}


/* SF3 unit: title2_save_settings_3178 | iSaveSettings */
/* SF3 retail BIN/TITLE2.OVL +0x3178: iSaveSettings, a 928-byte .text.
 * Name from the SF2 overlay manifest; no SF1/SF2 source, written from the
 * retail disassembly. */
#include "sf2/recovered.h"

typedef struct {
    uint8_t flags[6];
    uint32_t mp_option0 : 1;
    uint32_t mp_option1 : 1;
    uint32_t split_vertical : 1;
    uint32_t stereo : 1;
    uint8_t volume[3];
    uint8_t names[10][5];
} Title2SaveSettings;

typedef struct {
    uint8_t unknown0[4];
    uint8_t mp_option;
    uint8_t volume[3];
    uint8_t names[10][5];
} Title2MpSettings;

extern uint8_t *mData;
extern uint8_t D_8015E5F8;
extern uint8_t D_8015E5B8;
extern int32_t D_8015E910;
extern int32_t D_80150ED4[];
extern uint32_t gGameOptionFlags;
extern uint32_t D_8012D6F8;
extern Title2MpSettings D_8012D734;
typedef struct { uint8_t index; uint8_t volume[3]; } Title2MpOption;
extern Title2MpOption mpOptionIndex_8012D738;
extern uint8_t gSplitVertical;
extern uint8_t gMultiPlayerFlag;
extern int gCheatInfo;
extern void *mCardSuccessCallback;
extern void *mCardFailedCallback;
extern void *memcpy(void *destination, const void *source, uint32_t size);
extern void iQuery(int32_t query, int32_t type, int32_t unused,
                   void (*callback)(int32_t choice));
extern void iOperationPush(int32_t operation);
extern void Title2ShowQuery_2D04(void);
extern void Title2PushModeQuery_2D34(void);

void iSaveSettings(int32_t start)
{
    Title2SaveSettings *save;
    int32_t *name;
    uint8_t *data;
    int *cheat;
    int32_t exists;
    int32_t *size;
    Title2MpSettings *mp;
    int32_t i;
    uint32_t j;

    if (start) {
        if (D_8015E5F8 >= 15 && D_8015E5B8 == 0) {
            iQuery(D_8015E910, 1, 0, 0);
            return;
        }
        name = (int32_t *)(mData + 0x9A38);
        memcpy(name, D_80150ED4, 21);
        *(int32_t *)(mData + 0x9A84) = 128;
        *(int32_t *)(mData + 0x9A88) = 512;
        *(void (**)(int32_t))(mData + 0x9A8C) = iSaveSettings;
        EGSMiscMemset((uint32_t *)(mData + 4), 0, 256);
        save = (Title2SaveSettings *)(mData + 4);
        save->flags[0] = (gGameOptionFlags >> 9) & 1;
        save->flags[1] = (gGameOptionFlags >> 10) & 1;
        save->flags[2] = (gGameOptionFlags >> 11) & 1;
        save->flags[3] = (D_8012D6F8 >> 9) & 1;
        save->flags[4] = (D_8012D6F8 >> 10) & 1;
        save->flags[5] = (D_8012D6F8 >> 11) & 1;
        save->mp_option0 = mpOptionIndex_8012D738.index;
        save->mp_option1 = mpOptionIndex_8012D738.index >> 1;
        save->split_vertical = gSplitVertical;
        if (!gMultiPlayerFlag) {
            save->volume[0] = SysSoundGetMasterVolume(0);
            save->volume[1] = SysSoundGetMasterVolume(1);
            save->volume[2] = SysSoundGetMasterVolume(2);
        } else {
            save->volume[0] = D_8012D734.volume[0];
            save->volume[1] = D_8012D734.volume[1];
            save->volume[2] = D_8012D734.volume[2];
        }
        save->stereo = SysSoundGetStereoFlag();
        mp = &D_8012D734;
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 5; j++)
                save->names[i][j] = mp->names[i][j];
        }
        EGSMiscMemcpy(save + 1, save, 15);
        data = mData;
        cheat = &gCheatInfo;
        EGSMiscMemcpy(data + 132, cheat, 1);
        EGSMiscMemcpy(data + 136, cheat, 1);
        size = (int32_t *)(mData + 0x9A84);
        exists = D_8015E5B8;
        *size = 256;
        if (exists) {
            iOperationPush(3);
            iOperationPush(7);
            mCardFailedCallback = Title2ShowQuery_2D04;
        } else {
            iOperationPush(4);
        }
        mCardSuccessCallback = Title2PushModeQuery_2D34;
    }
}

/* SF3 unit: title2_title2continue_save_3518 | Title2ContinueSave_3518 */
/* SF3 retail BIN/TITLE2.OVL +0x3518. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t titleSelectedLevel;
extern int32_t title2Word_8015CCC8;
extern void *title2QueryText_8015E91C;
extern uint8_t Title2Native_800B0B88(uint8_t *save);
extern int32_t Title2Native_800B0BE0(uint8_t *save);
extern void iTitlePushMode(int32_t mode);
extern void iTitlePopMode(void);
extern void iTitleRestart(void);
extern void iQuery(void *text, int32_t a, int32_t b, void (*callback)(void));

void Title2ContinueSave_3518(void)
{
    if (Title2Native_800B0B88(mData + 4)) {
        int32_t level = Title2Native_800B0BE0(mData + 4);
        titleSelectedLevel = level;
        title2Word_8015CCC8 = 1;
        if (level < 19) {
            iTitlePushMode(11);
        } else {
            InterfaceForceOff(0, 0);
            iTitlePopMode();
            iTitlePushMode(9);
        }
    } else {
        iQuery(title2QueryText_8015E91C, 1, 0, iTitleRestart);
    }
}


/* SF3 unit: title2_title2start_card_load_35c4 | Title2StartCardLoad_35C4 */
/* SF3 retail BIN/TITLE2.OVL +0x35C4. Name is a guess: prepares the memory-card file
 * operation (name template, size from 0x80122024, block 512, retry callback = itself) and queues
 * operation 2 with its completion/failure handlers. */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t title2SaveName_80150ED4[];
extern void *title2OperationDone_8015CCDC;
extern void *title2OperationFail_8015CCE0;
extern void iOperationPush(int32_t operation);
extern void Title2ContinueSave_3518(void);
extern int32_t title2CardSize_80122024;
extern void Title2ShowQuery_2CD4(void);
extern void *memcpy(void *destination, const void *source, uint32_t size);

void Title2StartCardLoad_35C4(int32_t start)
{
    if (start) {
        int32_t *name = (int32_t *)(mData + 0x9A38);
        memcpy(name, title2SaveName_80150ED4, 21);
        *(int32_t *)(mData + 0x9A84) = title2CardSize_80122024;
        *(int32_t *)(mData + 0x9A88) = 512;
        *(void (**)(int32_t))(mData + 0x9A8C) = Title2StartCardLoad_35C4;
        iOperationPush(2);
        title2OperationDone_8015CCDC = Title2ContinueSave_3518;
        title2OperationFail_8015CCE0 = Title2ShowQuery_2CD4;
    }
}



/* SF3 unit: title2_function_036b8 | Title2Function_036B8 */
/* SF3 retail BIN/TITLE2.OVL +0x36B8..+0x37C4: Title2Function_036B8 (268 bytes); the assembler pads its .text to 272 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* Title2Function_036B8 (SF2 twin title_0342C): TITLE2 copy of the ASCII to Shift-JIS card title conversion. */
/* Title2Function_036B8: Converts an ASCII card title to Shift-JIS (byte-swapped halfwords): letters and digits to full-width, space and % : ( ) - to their full-width forms, anything else to a space with a failure result; terminates the output. */
int32_t Title2Function_036B8(char *s, uint16_t *out)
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

/* SF3 unit: title2_i_card_format | iCardFormat */
/* SF3 retail BIN/TITLE2.OVL +0x380C: iCardFormat. Ported from the SF2 recovered
 * src/recovered/title_overlay_round37.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iCardFormat(int proceed)
{
    extern uint8_t *mData;
    extern uint8_t iCardWaitForCompletion(void);
    extern void iCardDo(int);
    extern int MemCardFormat(int);
    extern int iCardCheckError(int);
    extern void iTitleRestart(void);
    extern uint8_t *mQueryData;
    extern void iQuery(void *, int, int, int);

    if (proceed) {
        iCardWaitForCompletion();
        iCardDo(0);
        if (iCardWaitForCompletion()) {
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

/* SF3 unit: title2_function_03928 | Title2Function_03928 */
/* SF3 retail BIN/TITLE2.OVL +0x3928..+0x3AAC: Title2Function_03928 (388 bytes); the assembler pads its .text to 400 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* Title2Function_03928 (SF2 twin title_0369C): memory-card save - builds and converts the card file title, creates the card file and on success queries, writes the icon block and queues the card operations; otherwise flushes the operation queue. Renamed labels: D_8014BF04->D_8015106C, D_801566F8->D_8015C7E8, D_801568F8->D_8015C9E8, D_801587DC->D_8015E8E0, D_80158870->D_8015E974, func_801447C4->func_80148FC4, func_80144DA8->func_801495A8, func_8014ED7C->Title2Function_036B8, iTitleQueryString107->Title2ShowQuery_2D04. */
/* Title2Function_03928: Memory-card save: builds the card file title (game file or settings file icon), converts it with Title2Function_036B8 (SF2 title_0342C), creates the card file and, on success, queries, writes the icon block and queues the card operations (failure callback Title2ShowQuery_2D04); otherwise flushes the operation queue. */
void Title2Function_03928(int32_t go)
{
    struct CardIcon { int32_t f0; uint16_t title[1]; };
    extern uint8_t *mData;
    extern char titleCardFileTemplate[];
    extern char D_8015106C[];
    extern char *D_8015E974;
    extern char *D_8015E8E0;
    extern struct CardIcon D_8015C7E8;
    extern struct CardIcon D_8015C9E8;
    extern void (*mCardFailedCallback)(void);
    extern int32_t strcmp(const char *a, const char *b);
    extern int32_t Title2Function_036B8(char *s, uint16_t *out);
    extern uint8_t iCardWaitForCompletion(void);
    extern int32_t func_801495A8(int32_t a, uint8_t *name, int32_t blocks);
    extern int32_t iCardCheckError(int32_t err);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    extern void func_80148FC4(int32_t a, uint8_t *name, struct CardIcon *icon, int32_t b, int32_t size);
    extern void iOperationPush(int32_t op);
    extern void iOperationFlush(void);
    extern void Title2ShowQuery_2D04(void);
    char buf[40];
    struct CardIcon *icon;
    int32_t blocks;
    int32_t err;

    if (go) {
        if (strcmp((char *)(mData + 0x9A38), titleCardFileTemplate) != 0) {
            sprintf(buf, D_8015106C, mData + 0x9A44);
            icon = &D_8015C7E8;
            blocks = 2;
        } else {
            strcpy(buf, D_8015E974);
            icon = &D_8015C9E8;
            blocks = 1;
        }
        Title2Function_036B8(buf, icon->title);
        if (iCardWaitForCompletion()) {
            err = func_801495A8(0, mData + 0x9A38, blocks);
            if (err == 0 || iCardCheckError(err)) {
                *(int32_t *)(mData + 0x9A7C) = 0;
                iQuery(D_8015E8E0, 4, 0, 0);
                func_80148FC4(0, mData + 0x9A38, icon, 0, 0x200);
                iOperationPush(3);
                iOperationPush(7);
                mCardFailedCallback = Title2ShowQuery_2D04;
                *(int32_t *)(mData + 0x9A7C) = 6;
                iOperationPush(0);
            }
        }
    } else {
        iOperationFlush();
    }
}

/* SF3 unit: title2_i_card_check_error | iCardCheckError */
/* SF3 retail BIN/TITLE2.OVL +0x3AAC..+0x3D3C: iCardCheckError (656 bytes); its .text is exactly the retail allocation. */
#include "sf3/recovered.h"

/* iCardCheckError (TITLE2 copy): memory-card error dispatcher. */
int32_t iCardCheckError(int32_t err)
{
    extern uint8_t *mData;
    extern char **mQueryData;
    extern void (*mCardSuccessCallback)(void);
    extern void (*mCardFailedCallback)(void);
    extern uint8_t mSettingsExist;
    extern uint8_t D_8015E5F8;
    extern void iOperationFlush(void);
    extern void iOperationPush(int32_t op);
    extern void iTitleRestart(void);
    extern void iQuery(char *text, int32_t a, int32_t b, void (*cb)(int32_t));
    extern void iCardWriteFile(int32_t go);
    extern void Title2Function_03928(int32_t go);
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
        D_8015E5F8 = 0;
        *(int32_t *)(mData + 0x9A7C) = 1;
        break;
    case 2:
        mSettingsExist = 0;
        D_8015E5F8 = 0;
        *(int32_t *)(mData + 0x9A7C) = 2;
        break;
    case 7:
        *(int32_t *)(mData + 0x9A7C) = 5;
        break;
    case 4:
        mSettingsExist = 0;
        D_8015E5F8 = 0;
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
        iQuery(mQueryData[err], 2, 0, Title2Function_03928);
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

/* SF3 unit: title2_function_03d3c | Title2Function_03D3C */
/* SF3 retail BIN/TITLE2.OVL +0x3D3C..+0x3ED0: Title2Function_03D3C (404 bytes); the assembler pads its .text to 416 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* Title2Function_03D3C (SF2 twin title_03AB0, size differs): TITLE2 card operation dispatcher; operation 1's query only in multiplayer. Renamed labels: D_801587D4->D_8015E8D8, D_801587D8->D_8015E8DC, D_801587DC->D_8015E8E0, func_80143AF0->func_801482F0, func_80143E74->func_80148674, func_8014456C->func_80148D6C, func_801447C4->func_80148FC4, func_8014EFEC->Title2Function_03928. */
/* Title2Function_03D3C: Card operation dispatcher: runs card operation 0-7 (format, read directory, read/write game or settings file, save, push mode 4) and shows the operation's query text; operation 8 does nothing. */
void Title2Function_03D3C(uint32_t op)
{
    extern uint8_t *mData;
    extern char *D_8015E8D8;
    extern uint8_t gMultiPlayerFlag;
    extern char *D_8015E8DC;
    extern char *D_8015E8E0;
    extern void func_801482F0(int32_t a);
    extern void func_80148674(int32_t a);
    extern void func_80148D6C(int32_t a, uint8_t *name, uint8_t *data, int32_t b, int32_t size);
    extern void func_80148FC4(int32_t a, uint8_t *name, uint8_t *data, int32_t b, int32_t size);
    extern void Title2Function_03928(int32_t go);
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
        if (gMultiPlayerFlag)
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
        Title2Function_03928(1);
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

/* SF3 unit: title2_i_card_file_exist | iCardFileExist */
/* SF3 retail BIN/TITLE2.OVL +0x3ED0: iCardFileExist. Ported from the SF2 recovered
 * src/recovered/title_overlay_round23.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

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

/* SF3 unit: title2_sf_func_8014f5ec | sf_func_8014F5EC */
/* SF3 TITLE2 +0x3F3C: ported from SF2 src/recovered/overlay_sweep_round6.c (sf_func_8014F5EC) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8014BF80->D_801510E8, D_80157118->D_8015E328, D_80157370->D_8015E5F8, D_80157372->D_8015E588, D_80157378->D_8015E320. */
#include "sf2/recovered.h"

void sf_func_8014F5EC(void) {
    extern uint8_t D_8015E5F8;
    extern uint8_t mNumSyphonFiles;
    extern int16_t D_8015E588;
    extern uint8_t mSettingsExist;
    extern uint32_t D_8015E320;
    extern uint8_t *mData;
    extern char D_801510E8[];
    extern char titleCardGameFileTemplate[];
    extern char titleCardFileTemplate[];
    extern struct { char name[0xC]; char title[0xC]; int32_t size; uint8_t pad[0xC]; } D_8015E328[];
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

    D_8015E5F8 = 0;
    mNumSyphonFiles = 0;
    D_8015E588 = 0;
    mSettingsExist = 0;
    if (!iCardWaitForCompletion()) {
        return;
    }
    if (!iCardCheckError(MemCardGetDirentry(0, D_801510E8, D_8015E328, &D_8015E320, 0, 0xF))) {
        return;
    }
    for (i = 0; i < D_8015E320; i++) {
        if (strstr(D_8015E328[i].name, titleCardGameFileTemplate) == D_8015E328[i].name) {
            if (!strcmp(D_8015E328[i].name, titleCardFileTemplate)) {
                mSettingsExist = 1;
            } else {
                strcpy(D_8015E328[i].name, D_8015E328[i].title);
                BFS(&D_8015E588, i);
                mNumSyphonFiles++;
            }
        }
        n = (D_8015E328[i].size + 0x1FFF) / 0x2000;
        D_8015E328[i].size = n;
        D_8015E5F8 += n;
    }
    *(int32_t *)(mData + 0x9A7C) = 0;
}

/* SF3 unit: title2_function_04124 | Title2Function_04124 */
/* SF3 retail BIN/TITLE2.OVL +0x4124..+0x44D0: Title2Function_04124 (940 bytes); the assembler pads its .text to 944 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* Title2Function_04124: TITLE2 memory-card completion handler (counterpart of TITLE TitleFunction_0316C). Renamed labels: Title2Function_03F3C->sf_func_8014F5EC, iLoadSettings->Title2StartCardOperation_3088. */
void Title2Function_04124(void)
{
    extern uint8_t *mData;
    extern int32_t mTitleMode;
    extern int32_t mQueryType;
    extern uint8_t mSettingsExist;
    extern void (*mCardFailedCallback)(void);
    extern int32_t MemCardSync(int32_t mode, uint32_t *cmd, int32_t *result);
    extern uint32_t iOperationPop(void);
    extern void Title2Function_03D3C(uint32_t op);
    extern void iTitleRestart(void);
    extern int32_t iCardCheckError(int32_t err);
    extern void iTitlePopMode(void);
    extern void sf_func_8014F5EC(void);
    extern void Title2StartCardOperation_3088(int32_t a);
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
            Title2Function_03D3C(iOperationPop());
        } else {
            if (mTitleMode == 5)
                (*(int32_t *)(mData + 0x9A80))++;
            Title2Function_03D3C(0);
        }
        break;
    case 1:
        if (mTitleMode == 1 && mQueryType == 4
            && !(*(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52)))
            iTitlePopMode();
        switch (cmd) {
        case 1:
            if (result == 3) {
                *(int32_t *)(mData + 0x9A7C) = 6;
                Title2Function_03D3C(1);
            } else if (result == 1) {
                if (*(int32_t *)(mData + 0x9A7C) != 1) {
                    *(int32_t *)(mData + 0x9A7C) = 1;
                    iTitleRestart();
                }
            } else {
                state = *(int32_t *)(mData + 0x9A7C);
                if (state == 0) {
                    iCardCheckError(result);
                    if (mTitleMode == 5
                        && !(*(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52)))
                        iTitlePopMode();
                } else if (state == 6)
                    Title2Function_03D3C(1);
            }
            break;
        case 2:
            if (result == 3 || iCardCheckError(result)) {
                if (*(int32_t *)(mData + 0x9A7C) == 6) {
                    sf_func_8014F5EC();
                    if (mSettingsExist && (mTitleMode == 0 || mTitleMode == 15))
                        Title2StartCardOperation_3088(1);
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

/* SF3 unit: title2_i_set_text_rect | iSetTextRect */
/* SF3 retail BIN/TITLE2.OVL +0x44D0: iSetTextRect. Ported from the SF2 recovered
 * src/recovered/title_overlay_round42.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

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

/* SF3 unit: title2_i_start_first_level | iStartFirstLevel */
/* SF3 retail BIN/TITLE2.OVL +0x4580: counterpart of SF2 SYPHON.MAP iStartFirstLevel
 * (same slot after iSetTextRect); the SF3 body has no argument test. */
#include "sf2/recovered.h"

extern void iTitlePushMode(int32_t mode);

void iStartFirstLevel(void)
{
    InterfaceForceOff(0, 0);
    iTitlePushMode(11);
}

/* SF3 unit: title2_i_execute_title | iExecuteTitle */
/* SF3 retail BIN/TITLE2.OVL +0x45AC: counterpart of SF2 SYPHON.MAP iExecuteTitle (same
 * slot between iStartFirstLevel and iExecuteQuery). */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t mCurItem;
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern void iTitlePushMode(int32_t mode);
extern void Title2Native_800A86B4(uint8_t *text, int32_t id);
extern void iOperationPush(int32_t operation);
extern void Title2Callee_35C4(int32_t value);
extern void Title2Native_80062D10(int32_t a, int32_t b);

void iExecuteTitle(void)
{
    if (*(int32_t *)(mData + 0x9A7C) != 6) {
        SysPlaySong(5, 1, 0, 0);
        switch (mCurItem) {
        case 0:
            iTitlePushMode(10);
            break;
        case 1: {
            int32_t window;
            Title2Native_800A86B4(mData + 0x8098, 410);
            window = TextAddWindow(-114, -38, 220, 99);
            TextSetWindowColor(window, 110, 130, 200);
            TextSetWindowJustification(window, 0);
            *(int32_t *)(mData + 0x8004) = window;
            iOperationPush(6);
            Title2Callee_35C4(1);
            iTitlePushMode(5);
            Title2Native_80062D10(0, 10);
            break;
        }
        }
    }
}

/* SF3 unit: title2_i_execute_query | iExecuteQuery */
/* SF3 retail BIN/TITLE2.OVL +0x46B4: iExecuteQuery. Ported from the SF2 recovered
 * src/recovered/title_overlay_round24.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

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

/* SF3 unit: title2_function_04730 | Title2Function_04730 */
/* SF3 retail BIN/TITLE2.OVL +0x4730..+0x4930: Title2Function_04730 (512 bytes); its .text is exactly the retail allocation. */
#include "sf3/recovered.h"

/* Title2Function_04730: TITLE2 save menu confirm. Renamed labels: iSaveReallyComplete->Title2SaveFinished_27E0, iSaveGame->iSaveSettings. */
void Title2Function_04730(void)
{
    extern uint8_t *mData;
    extern int32_t mCurItem;
    extern int32_t D_8015D1F8;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t mSettingsExist;
    extern uint8_t mNumSyphonFiles;
    extern uint8_t D_8015E5F8;
    extern char *D_8015E908;
    extern char *D_8015E90C;
    extern char *D_8015E968;
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iKillCursor(int32_t a);
    extern void Title2SaveFinished_27E0(int32_t a);
    extern void iTitlePushMode(int32_t mode);
    extern int32_t iCardCheckError(int32_t err);
    extern void iQuery(char *text, int32_t a, int32_t b, void (*cb)(int32_t));
    extern void iSaveSettings(int32_t a);
    int32_t k;
    uint32_t state;

    SysPlaySong(5, 1, 0, 0);
    switch (mCurItem) {
    case 0:
    default:
        iKillCursor(0);
        Title2SaveFinished_27E0(0);
        break;
    case 1:
        state = *(uint32_t *)(mData + 0x9A7C);
        D_8015D1F8 = 0;
        switch (state) {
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
            if (gMultiPlayerFlag)
                break;
            k = 2;
            if (!mSettingsExist)
                k = 3;
            if (D_8015E5F8 > 15 - k && !mNumSyphonFiles) {
                iQuery(mSettingsExist ? D_8015E90C : D_8015E908, 1, 0, 0);
                break;
            }
            switch (*(uint32_t *)(mData + 0x9A7C)) {
            case 1:
                iCardCheckError(1);
                break;
            case 2:
                iCardCheckError(2);
                break;
            case 0:
            default:
                if (!mSettingsExist)
                    iQuery(D_8015E968, 2, 0, iSaveSettings);
                else
                    iSaveSettings(1);
                break;
            }
            break;
        }
        break;
    }
}

/* SF3 unit: title2_title2push_mode_if_set_4930 | Title2PushModeIfSet_4930 */
/* SF3 retail BIN/TITLE2.OVL +0x4930. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void iTitlePushMode(int32_t mode);

void Title2PushModeIfSet_4930(int32_t enable)
{
    if (enable) {
        iTitlePushMode(7);
    }
}

/* SF3 unit: title2_function_04954 | Title2Function_04954 */
/* SF3 retail BIN/TITLE2.OVL +0x4954..+0x4AC4: Title2Function_04954 (368 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* Title2Function_04954 (SF2 twin title_04A18): TITLE2 copy of the load/save entry select. Renamed labels: D_8014BFD4->D_80151144, D_80156BE4->mCurItem, D_80156C74->D_8015CD64, D_80158868->D_8015E96C, D_8015886C->D_8015E970, iTitlePushModeIfSet->Title2PushModeIfSet_4930, D_80156B6C->title2SaveEntries_8015CC5C. */
/* Title2Function_04954: Title load/save entry select: for a file entry formats its card file name into the work area and pushes title mode 5; for the new-file entry copies the card game-file template and asks the overwrite/settings query; the last entry restarts the title. */
void Title2Function_04954(void)
{
    struct TitleItem { int32_t f0; char **name; int32_t *text; };
    extern uint8_t *mData;
    extern int32_t mCurItem[];
    extern int32_t D_8015CD64;
    extern struct TitleItem title2SaveEntries_8015CC5C[];
    extern uint8_t mNumSyphonFiles;
    extern uint8_t mSettingsExist;
    extern char D_80151144[];
    extern int32_t titleCardGameFileTemplate[];
    extern char *D_8015E96C;
    extern char *D_8015E970;
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iTitlePushMode(int32_t mode);
    extern void Title2PushModeIfSet_4930(void);
    extern void iTitleRestart(void);
    extern void iQuery(char *text, int32_t a, int32_t b, void (*cb)(void));
    int32_t idx;
    int32_t *name;

    idx = mCurItem[0] - 1;
    if (idx < D_8015CD64 - 2) {
        SysPlaySong(5, 1, 0, 0);
        if (idx < mNumSyphonFiles) {
            sprintf((char *)(mData + 0x9A38), D_80151144, *title2SaveEntries_8015CC5C[mCurItem[0]].name);
            iTitlePushMode(5);
        } else {
            name = (int32_t *)(mData + 0x9A38);
            memcpy(name, titleCardGameFileTemplate, 13);
            iQuery(mSettingsExist ? D_8015E96C : D_8015E970, 2, 0, Title2PushModeIfSet_4930);
        }
    } else {
        SysPlaySong(5, 0, 0, 0);
        iTitleRestart();
    }
}

/* SF3 unit: title2_pop_wrapper_4ac4 | Title2PopModeWrapper_4AC4 */
#include "sf3/recovered.h"

extern void titlePopMode(void);

void Title2PopModeWrapper_4AC4(void)
{
    titlePopMode();
}

/* SF3 unit: title2_title2execute_game_type_4c4c | Title2ExecuteGameType_4C4C */
/* SF3 retail BIN/TITLE2.OVL +0x4C4C. Name is a guess: confirms the single/multiplayer
 * choice (item 0 -> mode 15, item 1 -> clear MP stats and mode 8). */
#include "sf2/recovered.h"

extern int32_t mCurItem;
extern uint8_t *mData;
extern uint8_t title2Byte_80122388;
extern uint8_t title2Byte_80122374;
extern uint8_t title2Byte_80121B76;
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern void Title2Native_800A86B4(uint8_t *text, int32_t id);
extern void iTitlePushMode(int32_t mode);
extern void Title2ClearMpPlayerStats_0978(void);

void Title2ExecuteGameType_4C4C(void)
{
    int32_t item = mCurItem;
    SysPlaySong(5, 1, 0, 0);
    Title2Native_800A86B4(mData + 0x8098, 410);
    switch (item) {
    case 0:
        title2Byte_80122388 = 0;
        iTitlePushMode(15);
        title2Byte_80122374 = 0;
        title2Byte_80121B76 = 1;
        break;
    case 1:
        title2Byte_80122388 = 0;
        Title2ClearMpPlayerStats_0978();
        iTitlePushMode(8);
        title2Byte_80122374 = 1;
        title2Byte_80121B76 = 0;
        break;
    }
}

/* SF3 unit: title2_pop_wrapper_4d10 | Title2PopModeWrapper_4D10 */
#include "sf3/recovered.h"

extern void titlePopMode(void);

void Title2PopModeWrapper_4D10(void)
{
    titlePopMode();
}

/* SF3 unit: title2_i_change_title | iChangeTitle */
/* SF3 retail BIN/TITLE2.OVL +0x4D30: iChangeTitle. Ported from the SF2 recovered
 * src/recovered/title_overlay_round43.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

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

/* SF3 unit: title2_i_change_query | iChangeQuery */
/* SF3 TITLE2 +0x4DF0: ported from SF2 src/recovered/title_overlay_ovla_d.c (iChangeQuery) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

void iChangeQuery(int32_t item)
{
    typedef struct { uint8_t unknown0[20]; SfAddress *sprites; } SfTitleMenuView;
    typedef struct { int32_t count; SfTitleMenuView *menu; uint8_t unknown8[24]; } SfTitleModeEntry;
    extern int32_t mTitleMode;
    extern int32_t mQueryType;
    extern SfTitleModeEntry mModes[];
    extern int32_t mCurItem[];
    extern void TextSetStringIntensity(SfAddress text, int32_t r, int32_t g, int32_t b);
    extern void iSetTextRect(int32_t which, SfAddress *texts, int32_t item);
    SfAddress *sprites;

    if (mTitleMode == 1 && mQueryType != 2)
        return;
    sprites = mModes[mTitleMode].menu->sprites;
    if (item < mModes[mTitleMode].count && item >= 0) {
        TextSetStringIntensity(sprites[mCurItem[0]], 110, 130, 200);
        {
            int32_t *current = mCurItem;
            *current = item;
            TextSetStringIntensity(sprites[mCurItem[0]], 180, 180, 240);
            iSetTextRect(0, sprites, *current);
        }
    }
}

/* SF3 unit: title2_i_change_chooser | iChangeChooser */
/* SF3 retail BIN/TITLE2.OVL +0x4EDC..+0x4FDC: iChangeChooser (256 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iChangeChooser: chooser item change (TITLE2 copy). Renamed labels: Title2SetTextRect_4E20->iSetTextRect. */
/* iChangeChooser: Chooser item change: wraps the requested item (0 or below -> last, past the end -> 1), resets the header item to full intensity, dims the old current item, makes the requested item current and highlights it, then places the text rectangle on it. */
void iChangeChooser(int32_t item)
{
    struct TitleItem { int32_t f0; int32_t f4; int32_t *text; };
    extern int32_t D_8015CD64;
    extern struct TitleItem title2SaveEntries_8015CC5C[];
    extern int32_t mCurItem[];
    extern void TextSetStringIntensity(int32_t text, int32_t r, int32_t g, int32_t b);
    extern void iSetTextRect(int32_t a, int32_t *text, int32_t b);
    struct TitleItem *p;

    if (D_8015CD64 > 0) {
        if (item <= 0)
            item = D_8015CD64 - 1;
        else if (item >= D_8015CD64)
            item = 1;
        p = title2SaveEntries_8015CC5C;
        TextSetStringIntensity(*p->text, 180, 180, 240);
        p = &title2SaveEntries_8015CC5C[mCurItem[0]];
        TextSetStringIntensity(*p->text, 110, 130, 200);
        mCurItem[0] = item;
        p = &title2SaveEntries_8015CC5C[item];
        TextSetStringIntensity(*p->text, 180, 180, 240);
        iSetTextRect(0, p->text, 0);
    }
}

/* SF3 unit: title2_i_change_namer | iChangeNamer iTitleWrapItem */
/* SF3 retail BIN/TITLE2.OVL +0x4FDC..+0x52EC: iTitleWrapItem (244 bytes) and iChangeNamer (540 bytes), linked as one 784-byte .text that is exactly the retail allocation (iTitleWrapItem's former 12-byte alignment pad is gone). */
#include "sf2/recovered.h"

/* SF3 retail TITLE2.OVL +0x4FDC. Recovered from the TITLE counterpart.
 * iTitleWrapItem is a descriptive reconstruction name. */


typedef struct TitleRow { int32_t unknown0; int32_t unknown4; SfAddress *sprite; } TitleRow;
typedef struct TitleModeEntry { int32_t count; TitleRow *rows; uint8_t unknown8[24]; } TitleModeEntry;
extern int32_t mTitleMode;
extern TitleModeEntry mModes[];
extern int32_t mCurItem[];
extern void TextSetStringIntensity(SfAddress sprite, int32_t r, int32_t g, int32_t b);
extern void TitleCallee_80154E20(int32_t a, SfAddress *sprite, int32_t c);

void iTitleWrapItem(int32_t item)
{
    TitleModeEntry *mode = &mModes[mTitleMode];
    TitleRow *row;

    if (item < 0)
        item = mode->count - 1;
    else if (item >= mode->count)
        item = 0;
    row = &mode->rows[mCurItem[0]];
    TextSetStringIntensity(*row->sprite, 110, 130, 200);
    mCurItem[0] = item;
    row = &mode->rows[item];
    TextSetStringIntensity(*row->sprite, 180, 180, 240);
    TitleCallee_80154E20(0, row->sprite, 0);
}

/* iChangeNamer (TITLE2 copy; SF2 twin title_052D8): namer letter change. Renamed labels: D_8014BFE4->mNamerLetters, D_80156B68->mNamerSprites, D_80156BE4->mCurItem. */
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

/* SF3 unit: title2_title2select_item_52ec | Title2SelectItem_52EC */
/* SF3 retail BIN/TITLE2.OVL +0x52EC. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern int32_t title2ItemCount_8015CE24;
extern int32_t title2Silent_8015E580;
extern int32_t mCurItem;
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);

void Title2SelectItem_52EC(int32_t item)
{
    if (item < title2ItemCount_8015CE24 && item >= 0) {
        if (!title2Silent_8015E580) {
            SysPlaySong(5, 2, 0, 0);
        }
        mCurItem = item;
    }
}

/* SF3 unit: title2_i_setup_chooser | iSetupChooser */
/* SF3 retail BIN/TITLE2.OVL +0x5354..+0x55B4: iSetupChooser (608 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iSetupChooser (TITLE2 copy; SF2 twin title_0555C): chooser setup. Renamed labels: D_801566BC->D_8015C7AC, D_80156B6C->titleSaveEntries_8015CC5C, D_80157370->D_8015E5F8, D_80157372->D_8015E588, D_80157378->D_8015E320, D_80158684->D_8015E71C, D_801587EC->D_8015E8F0, D_801587F0->D_8015E8F4, D_801587F4->D_8015E8F8, func_8014F5EC->sf_func_8014F5EC. */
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
    extern uint32_t D_8015E320;
    extern uint8_t D_8015E588;
    extern uint8_t mSettingsExist;
    extern uint8_t D_8015E5F8;
    struct TitleMenu { struct TitleItem item[22]; int32_t count; };
    extern struct TitleMenu titleSaveEntries_8015CC5C;
    extern char *D_8015E8F0[];
    extern char *D_8015E8F4[];
    extern char *D_8015E8F8[];
    extern char *D_8015E71C[];
    extern char *D_8015C7AC[];
    extern void sf_func_8014F5EC(void);
    extern uint32_t iOperationNext(void);
    extern void iTitlePopMode(void);
    uint32_t op;
    uint32_t i;
    int32_t n;
    int32_t reserve;

    if (*(int32_t *)(mData + 0x9A7C) == 0 && D_8015E320 == 0)
        sf_func_8014F5EC();
    op = iOperationNext();
    switch (op) {
    case 2:
    case 3:
    case 4:
        if (op == 2)
            titleSaveEntries_8015CC5C.item[0].str = D_8015E8F0;
        else
            titleSaveEntries_8015CC5C.item[0].str = D_8015E8F4;
        n = 1;
        for (i = 0; i < D_8015E320; i++) {
            if (BitArrayTest((uint32_t *)&D_8015E588, i)) {
                titleSaveEntries_8015CC5C.item[n].type = 0;
                titleSaveEntries_8015CC5C.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
                titleSaveEntries_8015CC5C.item[n].str = &D_8015C7AC[i];
                n++;
            }
        }
        reserve = 2;
        if (!mSettingsExist)
            reserve = 3;
        if (op != 2 && D_8015E5F8 <= 15 - reserve) {
            titleSaveEntries_8015CC5C.item[n].str = D_8015E8F8;
            titleSaveEntries_8015CC5C.item[n].type = 0;
            titleSaveEntries_8015CC5C.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
            n++;
        }
        titleSaveEntries_8015CC5C.item[n].str = D_8015E71C;
        titleSaveEntries_8015CC5C.item[n].type = 0;
        titleSaveEntries_8015CC5C.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
        titleSaveEntries_8015CC5C.count = n + 1;
        break;
    default:
        titleSaveEntries_8015CC5C.count = 0;
        iTitlePopMode();
        break;
    }
}

/* SF3 unit: title2_i_setup_level | iSetupLevel */
/* SF3 TITLE2 +0x55FC: ported from SF2 src/recovered/overlay_sweep_round11.c (iSetupLevel) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 builds a 19-entry table and selects interface mode 10 (SF2: 21 and 9).
 * Renamed SF2-address labels: D_801582F8->D_8015E0D8, MenuSource_801385D4->MenuSource_8013C3B8. */
#include "sf2/recovered.h"

/* iSetupLevel: Builds the 19-entry level-select menu table, creates and styles its text window and switches the interface to level-select mode. */
void iSetupLevel(void)
{
    extern uint8_t *mData;
    extern int32_t MenuSource_8013C3B8[];
    extern struct E { int32_t a; int32_t *b; uint8_t *c; } D_8015E0D8[];
    int32_t win;
    int32_t i;
    struct E *t = D_8015E0D8;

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

/* SF3 unit: title2_mp_screen_init_56d0 | Title2Function_056D0 */
/* SF3 retail BIN/TITLE2.OVL +0x56D0: a multiplayer-screen initializer, a
 * 688-byte .text. No SF1/SF2 source; written from the retail disassembly. */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t D_8015D110;
extern int32_t D_8015D114;
extern int32_t D_8015D118;
extern int32_t D_8015D12C;
extern int32_t D_8015D130;
extern int32_t mCurItem[];
extern char D_80151180[];
extern int32_t D_80150AD8;
extern int32_t D_8015C79C;
extern uint32_t D_8015C788;
extern uint32_t mMpArenasUnlocked;
extern int gCheatInfo;
extern void iMpSpriteLoader(uint32_t index);

void Title2Function_056D0(void)
{
    int32_t left;
    int32_t middle;
    int32_t right;
    int32_t fallback;
    uint32_t unlocked;
    int cheats;
    uint8_t *data;

    D_8015D114 = 2;
    D_8015D118 = 3;
    D_8015D110 = 0;
    D_8015D12C = 1;
    D_8015D130 = 1;
    mCurItem[0] = 0;
    mCurItem[1] = 0;
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 10);
    left = TextAddWindow(-89, -27, 178, 99);
    TextSetWindowColor(left, 110, 130, 200);
    TextSetWindowJustification(left, 0);
    *(int32_t *)(mData + 0x8004) = left;
    middle = TextAddWindow(-160, 18, 150, 100);
    TextSetWindowColor(middle, 110, 130, 200);
    TextSetWindowJustification(middle, -1);
    *(int32_t *)(mData + 0x8008) = middle;
    right = TextAddWindow(10, 18, 150, 100);
    TextSetWindowColor(right, 110, 130, 200);
    TextSetWindowJustification(right, 1);
    *(int32_t *)(mData + 0x800C) = right;
    EGSFileOpen(D_80151180, (SfAddress *)(mData + 0x18CEC));
    EGSFileReadHogDirectory((SfFileSlot *)*(SfAddress *)(mData + 0x18CEC),
                            (SfHogSectorHeaderView *)(mData + 0x184EC));
    OpenHogForStreaming(D_80151180, (SfHogSectorHeaderView *)(mData + 0x184EC));
    iMpSpriteLoader(-1);
    data = mData;
    fallback = D_80150AD8;
    unlocked = D_8015C788;
    cheats = gCheatInfo;
    *(int32_t *)(data + 0x17CE8) = 4096;
    D_8015C79C = fallback;
    mMpArenasUnlocked = unlocked;
    if (cheats & 0x400)
        mMpArenasUnlocked = unlocked | 0x20;
    if (cheats & 0x800)
        mMpArenasUnlocked |= 0x40;
    if (cheats & 0x1000)
        mMpArenasUnlocked |= 0x80;
    if (cheats & 0x2000)
        mMpArenasUnlocked |= 0x100;
    if (cheats & 0x4000)
        mMpArenasUnlocked |= 0x200;
}

/* SF3 unit: title2_title2select_window_5980 | Title2SelectWindow_5980 */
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

/* SF3 unit: title2_function_059f4 | Title2Function_059F4 Title2Function_05A98 */
/* SF3 retail BIN/TITLE2.OVL +0x59F4..+0x5C84: Title2Function_059F4 (164 bytes) and Title2Function_05A98 (492 bytes); the group's .text (656) is exactly the retail allocation. */
#include "sf3/recovered.h"

/* Title2Function_059F4: multiplayer setup - select a player's entry and redraw its line. */
void Title2Function_059F4(int32_t player, int32_t item)
{
    extern uint8_t D_8012D73C[][5];
    extern int32_t D_8015C76C;
    extern int32_t D_8015C78C;
    extern char **D_8015C780;
    extern int32_t D_8015D1FC;
    extern void Title2Function_05A98(char *name);
    int32_t sel;
    int32_t saved;

    sel = D_8012D73C[player][item];
    saved = D_8015D1FC;
    if (D_8015C78C == -1)
        sel = 5;
    if (D_8015C76C != sel) {
        D_8015C76C = sel;
        D_8015D1FC = 1;
        Title2Function_05A98(D_8015C780[sel]);
        D_8015D1FC = saved;
    }
}

/* Bit-array test idiom of the game code (same helper as src/recovered/i_cas_get_anim_seq_state.c). */
static inline uint32_t iBitArrayTestBits(uint32_t *bits, int32_t index)
{
    int32_t word;
    uint32_t mask;
    uint32_t tag = (uint32_t)bits & 3;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}

/* Title2Function_05A98: multiplayer setup - format and redraw one window line. */
void Title2Function_05A98(char *name)
{
    extern struct Settings {
        uint8_t sel;
        uint8_t pad2[59];
        struct Ctl {
            uint8_t cur;
            uint8_t pad[7];
            uint8_t joy[10][5];
        } ctl;
    } gSettings_8012D6F8;
    extern uint32_t gCheatInfo;
    extern uint32_t D_8015C794;
    extern int32_t D_8015C76C;
    extern int32_t D_8015D1FC;
    extern uint8_t *mData;
    extern char *D_8015E800;
    extern char *D_8015E804;
    extern char *D_8015E734;
    extern char D_80151190[];
    extern char D_80151198[];
    extern SfAddress TextReplaceString(SfAddress text, char *s);
    char buf[40];
    struct Settings *set;
    struct Ctl *ctl;
    int32_t sel;
    int32_t cur;
    int32_t k;

    set = &gSettings_8012D6F8;
    ctl = &set->ctl;
    sel = set->sel;
    cur = ctl->cur;
    if (D_8015D1FC == 0) {
        if (sel != 1 || iBitArrayTestBits(&gCheatInfo, 15))
            sprintf(buf, D_80151190, D_8015E800, name);
        else
            sprintf(buf, D_8015E734);
    } else if (D_8015D1FC == 1) {
        k = ctl->joy[cur][sel];
        if (D_8015C794 == -1)
            k = 5;
        if (k >= D_8015C76C)
            sprintf(buf, D_80151190, D_8015E804, name);
        else
            sprintf(buf, D_8015E734);
    } else if (D_8015D1FC == 2) {
        if (iBitArrayTestBits(&D_8015C794, cur))
            sprintf(buf, D_80151190, D_80151198, name);
        else
            sprintf(buf, D_8015E734);
    } else {
        strcpy(buf, name);
    }
    ((SfAddress *)(mData + 0x8020))[D_8015D1FC] = TextReplaceString(((SfAddress *)(mData + 0x8020))[D_8015D1FC], buf);
}

/* SF3 unit: title2_title2call_with_context_5c84 | Title2CallWithContext_5C84 */
/* SF3 retail BIN/TITLE2.OVL +0x5C84. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern int32_t title2ContextWord_8015D1FC;
extern void Title2Callee_5A98(int32_t value);

void Title2CallWithContext_5C84(int32_t context, int32_t value)
{
    int32_t saved = title2ContextWord_8015D1FC;
    title2ContextWord_8015D1FC = context;
    Title2Callee_5A98(value);
    title2ContextWord_8015D1FC = saved;
}

/* SF3 unit: title2_function_05cc4 | Title2Function_05CC4 */
/* SF3 retail BIN/TITLE2.OVL +0x5CC4 (runtime 0x80156614): Title2Function_05CC4 (2,500 bytes), multiplayer match-setup joystick
   handler (confirm, cancel/teardown, up/down window select, left/right value change). Written for SF3 from the retail disassembly.
   FORCED (see the config row's forced_match): the three right-press stores of firstPlayer/model/arena go through the held
   choices pointer with integer address arithmetic (MP_INFO_FROM_CHOICES). Retail addresses them as -0x88/-0x44/-0x8 off the
   &choices register; plain 'gMpGameInfo.x = v' stores are emitted absolute because gcc 2.7.2 cse's path from the function top
   (PATHLENGTH 10) ends at the switch tree. Best natural form: 48 aligned diff lines (2,492/2,500 bytes). */#include <stdint.h>

typedef struct MatchSelectionView {
    char name[8];
    uint8_t firstPlayer;
    uint8_t unknown01[0x43];
    uint8_t model;
    uint8_t unknown45[0x3B];
    uint8_t arena;
    uint8_t unknown81[7];
    uint8_t choices[10][5];
} MatchSelectionView;
typedef struct SfMpSprite {
    uint8_t unknown00[0x14];
    uint8_t r, g, b;
    uint8_t unknown17[0x28 - 0x17];
    int32_t handle;
} SfMpSprite;

typedef struct SfTitle2Data {
    uint8_t unknown0000[0x1C4F0];
    SfMpSprite arenaSprites[10];
    SfMpSprite modelSprites[12];
    uint8_t unknown1C8B8[0x1CB78 - 0x1C8B8];
    SfMpSprite missionSprites[5];
    uint8_t unknown1CC54[0x1D048 - 0x1CC54];
    SfMpSprite levelSprites[6];
} SfTitle2Data;

extern MatchSelectionView gMpGameInfo;
extern char **D_8015C774, **D_8015C77C, **D_8015C780, **D_8015C784;
extern int32_t D_8015C76C, D_8015D1FC, titleSelectedLevel;
extern uint32_t gCheatInfo, mMpArenasUnlocked;
extern int16_t D_80121B70, D_80121B72, D_80121B74;
extern int8_t titleFlagB_80121B79;
extern int32_t D_80121BC0, D_801223B8, mTitleMode;
extern SfTitle2Data *mData;
extern char *D_8015C728[12];
extern char *D_8015C758[5];
extern void *gTextCamera;
extern void iKillCursor(int32_t);
extern void iStartFirstLevel(int32_t);
extern void Title2Function_01C0C(void);
extern char *strcpy(char *, const char *);
extern void InterfaceForceOff(int32_t, int32_t);
extern void EGSDisplayDeleteSprite(void *, SfMpSprite *);
extern void EGSDeviceGraphicsClearScreen(int32_t);
extern void Title2Shutdown_2760(void);
extern void SysPlaySong(int32_t, int32_t, int32_t, int32_t);
extern void Title2Function_05A98(char *);
extern void Title2Function_059F4(int32_t, int32_t);
extern void Title2SelectWindow_5980(int32_t);

/* FORCED: integer address arithmetic - recover the gMpGameInfo record from the held choices pointer (choices is at +0x90) so the
   stores are addressed off the same register as retail; written plainly they assemble absolute. */
#define MP_INFO_FROM_CHOICES(c) ((MatchSelectionView *)((uint8_t *)(c) - 0x90))

void Title2Function_05CC4(uint32_t pressed)
{
    auto inline uint32_t BitArrayTest(uint32_t *bits, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bits, int32_t index)
    {
        uint32_t tag = (uint32_t)bits & 3;
        int32_t word;
        uint32_t mask;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 31);
        return bits[word] & mask;
    }
    uint32_t firstPlayer = gMpGameInfo.firstPlayer;
    int32_t arena = gMpGameInfo.arena;
    uint32_t model = gMpGameInfo.model;
    uint8_t (*choices)[5] = gMpGameInfo.choices;
    int32_t limit = choices[arena][model];
    int32_t i;
    SfMpSprite *sprite;

    if (BitArrayTest(&pressed, 6)) {
        char *playerName = gMpGameInfo.name;
        if (model == 1 && !BitArrayTest(&gCheatInfo, 15))
            {
                SysPlaySong(5, 0, 0, 0);
                return;
            }
        if (!BitArrayTest(&mMpArenasUnlocked, arena))
            {
                SysPlaySong(5, 0, 0, 0);
                return;
            }
        if (limit < D_8015C76C)
            {
                SysPlaySong(5, 0, 0, 0);
                return;
            }
        iKillCursor(0);
        titleSelectedLevel = arena + 19;
        iStartFirstLevel(1);
        Title2Function_01C0C();
        D_80121B70 = model;
        D_80121B74 = 0;
        D_80121B72 = D_8015C76C;
        strcpy(playerName, D_8015C728[firstPlayer]);
        SysPlaySong(5, 2, 0, 0);
        return;
    }
    if (BitArrayTest(&pressed, 4)) {
        iKillCursor(0);
        InterfaceForceOff(0, 0);
        for (i = 0; i < sizeof(D_8015C728) / sizeof(D_8015C728[0]); i++) {
            sprite = &mData->modelSprites[i];
            if (sprite->handle)
                EGSDisplayDeleteSprite(gTextCamera, sprite);
        }
        for (i = 0; i < 10; i++) {
            sprite = &mData->arenaSprites[i];
            if (sprite->handle)
                EGSDisplayDeleteSprite(gTextCamera, sprite);
        }
        for (i = 0; i < sizeof(D_8015C758) / sizeof(D_8015C758[0]); i++) {
            sprite = &mData->missionSprites[i];
            if (sprite->handle)
                EGSDisplayDeleteSprite(gTextCamera, sprite);
        }
        for (i = 0; i < 6; i++) {
            sprite = &mData->levelSprites[i];
            if (sprite->handle)
                EGSDisplayDeleteSprite(gTextCamera, sprite);
        }
        SysPlaySong(5, 0, 0, 0);
        EGSDeviceGraphicsClearScreen(0);
        D_801223B8 = 0;
        Title2Shutdown_2760();
        mTitleMode = 20;
        D_80121BC0 = 0;
        titleFlagB_80121B79 = 0;
        return;
    }
    if (pressed & 0xF000) {
        if (BitArrayTest(&pressed, 14)) {
            if (D_8015D1FC == 1 && limit < D_8015C76C)
                {
                    SysPlaySong(5, 0, 0, 0);
                    return;
                }
            if (D_8015D1FC == 2 && !BitArrayTest(&mMpArenasUnlocked, arena))
                {
                    SysPlaySong(5, 0, 0, 0);
                    return;
                }
            if (D_8015D1FC == 0 && model == 1 && !BitArrayTest(&gCheatInfo, 15))
                {
                    SysPlaySong(5, 0, 0, 0);
                    return;
                }
            D_8015D1FC = (D_8015D1FC + 1) % 4;
        } else if (BitArrayTest(&pressed, 12)) {
            if (D_8015D1FC == 1 && limit < D_8015C76C)
                {
                    SysPlaySong(5, 0, 0, 0);
                    return;
                }
            if (D_8015D1FC == 2 && !BitArrayTest(&mMpArenasUnlocked, arena))
                {
                    SysPlaySong(5, 0, 0, 0);
                    return;
                }
            if (D_8015D1FC == 0 && model == 1 && !BitArrayTest(&gCheatInfo, 15))
                {
                    SysPlaySong(5, 0, 0, 0);
                    return;
                }
            if (--D_8015D1FC < 0)
                D_8015D1FC = 3;
        } else if (BitArrayTest(&pressed, 13)) {
            switch (D_8015D1FC) {
            case 3:
                firstPlayer = (firstPlayer + 1) % 12;
                MP_INFO_FROM_CHOICES(choices)->firstPlayer = firstPlayer;
                Title2Function_05A98(D_8015C77C[firstPlayer]);
                break;
            case 0:
                model = (model + 1) % 5;
                MP_INFO_FROM_CHOICES(choices)->model = model;
                Title2Function_05A98(D_8015C784[model]);
                Title2Function_059F4(arena, model);
                break;
            case 1:
                if (D_8015C76C >= 4)
                    D_8015C76C = 0;
                else if (D_8015C76C == 3)
                    D_8015C76C = limit == 5 ? 5 : 4;
                else
                    D_8015C76C++;
                Title2Function_05A98(D_8015C780[D_8015C76C]);
                break;
            case 2:
                arena = (arena + 1) % 10;
                MP_INFO_FROM_CHOICES(choices)->arena = arena;
                Title2Function_05A98(D_8015C774[arena]);
                Title2Function_059F4(arena, model);
                break;
            }
        } else if (BitArrayTest(&pressed, 15)) {
            switch (D_8015D1FC) {
            case 3:
                firstPlayer--;
                if ((int32_t)firstPlayer < 0)
                    firstPlayer = 11;
                gMpGameInfo.firstPlayer = firstPlayer;
                Title2Function_05A98(D_8015C77C[firstPlayer]);
                break;
            case 0:
                model--;
                if ((int32_t)model < 0)
                    model = 4;
                gMpGameInfo.model = model;
                Title2Function_05A98(D_8015C784[model]);
                Title2Function_059F4(arena, model);
                break;
            case 1:
                if (D_8015C76C == 0)
                    D_8015C76C = limit == 5 ? 5 : 4;
                else if (D_8015C76C >= 4)
                    D_8015C76C = 3;
                else
                    D_8015C76C--;
                Title2Function_05A98(D_8015C780[D_8015C76C]);
                break;
            case 2:
                arena--;
                if (arena < 0)
                    arena = 9;
                gMpGameInfo.arena = arena;
                Title2Function_05A98(D_8015C774[arena]);
                Title2Function_059F4(arena, model);
                break;
            }
        }
        SysPlaySong(5, 2, 0, 0);
        Title2SelectWindow_5980(D_8015D1FC);
    }
}

/* SF3 unit: title2_title2options_changed_6688 | Title2OptionsChanged_6688 */
/* SF3 retail BIN/TITLE2.OVL +0x6688. Name is a guess: returns 1 when any of three stored
 * option bytes differs from the current option values. */
#include "sf2/recovered.h"

extern uint8_t title2Option_8012D739;
extern uint8_t title2Option_8012D73A;
extern uint8_t title2Option_8012D73B;
extern int32_t MenuCallee_8008F4F4(int32_t index);

int32_t Title2OptionsChanged_6688(void)
{
    int32_t changed = 0;
    if (title2Option_8012D739 != MenuCallee_8008F4F4(0)
            || title2Option_8012D73A != MenuCallee_8008F4F4(1)
            || title2Option_8012D73B != MenuCallee_8008F4F4(2)) {
        changed = 1;
    }
    return changed;
}

/* SF3 unit: title2_function_06704 | Title2Function_06704 */
/* SF3 retail BIN/TITLE2.OVL +0x6704..+0x68D4: Title2Function_06704 (464 bytes); its .text is exactly the retail allocation. */
#include "sf3/recovered.h"

/* Title2Function_06704: multiplayer setup refresh after a cheat change. Renamed labels: Title2Function_05980->Title2SelectWindow_5980. */
void Title2Function_06704(void)
{
    extern int32_t gCheatInfo;
    extern uint8_t D_8012D6B4;
    extern uint8_t D_8012D6F8;
    extern uint8_t D_8012D734;
    extern int32_t D_8015C76C;
    extern char **D_8015C774;
    extern char **D_8015C77C;
    extern char **D_8015C780;
    extern char **D_8015C784;
    extern int32_t D_8015C78C;
    extern int32_t D_8015C794;
    extern int32_t D_8015C7A0;
    extern int32_t D_8015D1FC;
    extern void Title2Function_05A98(char *name);
    extern void Title2SelectWindow_5980(int32_t a);
    int32_t c0;
    int32_t c1;
    int32_t c2;
    int32_t saved;

    c1 = D_8012D6B4;
    c2 = D_8012D6F8;
    c0 = D_8012D734;
    saved = D_8015D1FC;
    D_8015C794 = D_8015C78C;
    if (gCheatInfo & 0x20)
        D_8015C794 |= 0x20;
    if (gCheatInfo & 0x40)
        D_8015C794 |= 0x40;
    if (gCheatInfo & 0x80)
        D_8015C794 |= 0x80;
    if (gCheatInfo & 0x100)
        D_8015C794 |= 0x100;
    if (gCheatInfo & 0x200)
        D_8015C794 |= 0x200;
    D_8015D1FC = 1;
    Title2Function_05A98(D_8015C780[D_8015C76C]);
    D_8015D1FC = 2;
    Title2Function_05A98(D_8015C774[c0]);
    D_8015D1FC = 3;
    Title2Function_05A98(D_8015C77C[c1]);
    D_8015D1FC = 0;
    Title2Function_05A98(D_8015C784[c2]);
    Title2SelectWindow_5980(saved);
    D_8015C7A0 = gCheatInfo;
}

/* SF3 unit: title2_function_068d4 | Title2Function_068D4 */
/* SF3 retail BIN/TITLE2.OVL +0x68D4: Title2Function_068D4 (1,644 bytes), the setup slot of the TITLE2 mode-table entry at 0x8015CEC4
 * (setup 0x80157224, update Title2Function_07BFC, leave Title2Function_07E3C). Written for SF3 from the retail disassembly.
 * The assembler pads its .text to 1,648 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

typedef struct SfMpSprite {
    uint8_t unknown00[0x14];
    uint8_t r, g, b;
    uint8_t unknown17[44 - 0x17];
} SfMpSprite;

typedef struct SfMpColour {
    uint8_t r, g, b, a;
} SfMpColour;

typedef struct SfTitle2Data {
    uint8_t unknown0000[0x8004];
    int32_t windows[7];
    int32_t texts[4];
    uint8_t unknown8030[0x17CE8 - 0x8030];
    int32_t plasmaSpeed;
    uint8_t unknown17CEC[0x1C4F0 - 0x17CEC];
    SfMpSprite arenaSprites[10];
    SfMpSprite modelSprites[12];
    uint8_t unknown1C8B8[0x1CB78 - 0x1C8B8];
    SfMpSprite missionSprites[5];
    uint8_t unknown1CC54[0x1D048 - 0x1CC54];
    SfMpSprite levelSprites[6];
} SfTitle2Data;

/* Title2Function_068D4: multiplayer match-setup screen. Records the three sound volumes (MenuCallee_8008F4F4 channels 0-2) in the
 * option bytes 0x8012D739..B, opens the four caption windows (Model, Mission, Level, Arena) in mData windows 3/0/1/2 with their text ids,
 * runs Title2Function_06704, opens \MPTITLE2.HOG into the work block at D_8015D1F4 and sets the plasma speed to 4096, then creates the
 * 12 model, 10 arena (ARENA0n/ARENAn.TIM), 5 mission and 6 difficulty (MGDIFFn.TIM) sprites with the white D_801511A0 tint at their
 * fixed screen positions and closes the HOG. */
void Title2Function_068D4(void)
{
    extern SfTitle2Data *mData;
    extern int16_t POSITION[];
    extern SfMpColour D_801511A0;
    extern uint8_t title2Option_8012D739, D_8012D73A, D_8012D73B;
    extern char D_80151198[], D_801511A4[], D_801511AC[], D_801511B4[], D_801511BC[];
    extern char D_801511CC[], D_801511D4[], D_801511E4[], D_801511F0[];
    extern char *D_8015C728[12];
    extern char *D_8015C758[5];
    extern uint8_t *D_8015D1F4;
    extern uint8_t MenuCallee_8008F4F4(int32_t channel);
    extern void Title2Function_06704(void);
    extern int32_t sf3_hog_open_with_buffer(const char *name, uint32_t parameter, SfAddress *hog, uint8_t *buffer, uint32_t size);
    extern void sf3_hog_close(SfAddress *hog);
    extern uint32_t EGSHogGetBlockByName(SfAddress hog, const char *name, void *output);
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureLoad(void *texture);
    extern void EGSTextureCreateSprite(void *texture, SfMpSprite *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureSetSpriteTransparency(SfMpSprite *sprite, int32_t on);
    uint8_t *texture[12];
    SfMpColour colour = D_801511A0;
    char name[24];
    SfAddress hog;
    int32_t window;
    int32_t i;
    SfMpSprite *sprite;
    int32_t x = POSITION[0];
    int32_t y = POSITION[1];
    int32_t modelX = x + 0x32;
    int32_t modelY = y - 2;
    int32_t arenaX = x + 0x1F;
    int32_t arenaY = y - 0x53;
    int32_t missionX = x - 0x78;
    int32_t missionY = y - 0x41;
    int32_t levelX = x - 0x78;
    int32_t levelY = y + 0x11;

    title2Option_8012D739 = MenuCallee_8008F4F4(0);
    D_8012D73A = MenuCallee_8008F4F4(1);
    D_8012D73B = MenuCallee_8008F4F4(2);
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 10);
    window = TextAddWindow(-8, 56, 180, 20);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->windows[3] = window;
    mData->texts[3] = TextAddString(window, D_801511A4, -1, 0);
    window = TextAddWindow(-180, -9, 180, 20);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->windows[0] = window;
    mData->texts[0] = TextAddString(window, D_801511AC, -1, 0);
    window = TextAddWindow(-180, 74, 180, 20);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->windows[1] = window;
    mData->texts[1] = TextAddString(window, D_801511B4, -1, 0);
    window = TextAddWindow(-7, -26, 180, 20);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->windows[2] = window;
    mData->texts[2] = TextAddString(window, D_80151198, -1, 0);
    Title2Function_06704();
    sf3_hog_open_with_buffer(D_801511BC, 0, &hog, D_8015D1F4, 0x29810);
    mData->plasmaSpeed = 4096;
    for (i = 0; i < sizeof(D_8015C728) / sizeof(D_8015C728[0]); i++) {
        sprintf(name, D_801511CC, D_8015C728[i]);
        EGSHogGetBlockByName(hog, name, texture);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        sprite = &mData->modelSprites[i];
        EGSTextureCreateSprite(texture, sprite, modelX, modelY, 0, 0);
        sprite->r = colour.r;
        sprite->g = colour.g;
        sprite->b = colour.b;
        EGSTextureSetSpriteTransparency(sprite, 1);
    }
    for (i = 0; i < 10; i++) {
        sprintf(name, i < 9 ? D_801511D4 : D_801511E4, i + 1);
        EGSHogGetBlockByName(hog, name, texture);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        sprite = &mData->arenaSprites[i];
        EGSTextureCreateSprite(texture, sprite, arenaX, arenaY, 0, 0);
        sprite->r = colour.r;
        sprite->g = colour.g;
        sprite->b = colour.b;
        EGSTextureSetSpriteTransparency(sprite, 1);
    }
    for (i = 0; i < sizeof(D_8015C758) / sizeof(D_8015C758[0]); i++) {
        sprintf(name, D_801511CC, D_8015C758[i]);
        EGSHogGetBlockByName(hog, name, texture);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        sprite = &mData->missionSprites[i];
        EGSTextureCreateSprite(texture, sprite, missionX, missionY, 0, 0);
        sprite->r = colour.r;
        sprite->g = colour.g;
        sprite->b = colour.b;
        EGSTextureSetSpriteTransparency(sprite, 1);
    }
    for (i = 0; i < 6; i++) {
        sprintf(name, D_801511F0, i + 1);
        EGSHogGetBlockByName(hog, name, texture);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        sprite = &mData->levelSprites[i];
        EGSTextureCreateSprite(texture, sprite, levelX, levelY, 0, 0);
        sprite->r = colour.r;
        sprite->g = colour.g;
        sprite->b = colour.b;
        EGSTextureSetSpriteTransparency(sprite, 1);
    }
    sf3_hog_close(&hog);
    DrawSync(0);
}




/* SF3 unit: title2_i_setup_tally | iSetupTally */
/* Adapted from SF2 src/recovered/sf2_i_setup_tally.c (b1fae538).
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf2/recovered.h"

#ifdef SF_PS1_MATCHING
#define TALLY_REGISTER(name) __asm__(name)
#else
#define TALLY_REGISTER(name)
#endif

/* TITLE2 +0x6F40. Build the two-player results screen, fold this
 * round into each player's totals and update their best times. */
void iSetupTally(void)
{
    typedef struct {
        uint8_t pad_00[12];
        int32_t round_ticks;
        int32_t pad_10;
        int32_t round_wins, round_deaths, round_kills;
        int32_t pad_20[2];
        int32_t matches, best_ticks, wins, deaths, kills;
        int32_t pad_3c[2];
    } SfTallyPlayer;
    typedef struct {
        uint32_t flags;
        char *text;
        uint32_t pad_08;
    } SfTallyLabel;
    extern uint8_t *mData;
    extern uint8_t tallyArena;
    extern char **tallyArenaNames;
    extern const char titleMpHogName[], tallyTimeFormat[], tallyRoundFormat[], tallyTotalFormat[];
    extern uint32_t tallyElapsedTicks;
    extern char tallyArenaText[], tallyElapsedText[], tallyShortLabels[][4];
    extern char *tallyHeaderText[2];
    extern char *tallyStatsHeading[];
    extern SfTallyLabel tallyLabels[];
    extern SfTallyPlayer tallyPlayers[2];
    extern void iTallySpriteLoader(uint32_t);
    extern int32_t TextAddString(int32_t, char *, int32_t, int32_t);
    extern uint32_t strlen(const char *);
    extern const char tallyBreak[], tallyNoBreak[];
    int32_t len;
    char buffer[40];
    int32_t window, index, elapsed, seconds;
    register char *heading TALLY_REGISTER("$6");
    register SfTallyPlayer *base TALLY_REGISTER("$22");
    SfTallyLabel *label = tallyLabels;
    SfTallyPlayer *player, *opponent;
    char (*shortLabel)[4];

    InterfaceSetMode(0, 10);
    EGSFileOpen(titleMpHogName, (SfAddress *)(mData + 0x18cec));
    EGSFileReadHogDirectory(*(SfFileSlot **)(mData + 0x18cec),
                            (SfHogSectorHeaderView *)(mData + 0x184ec));
    OpenHogForStreaming(titleMpHogName, (SfHogSectorHeaderView *)(mData + 0x184ec));
    iTallySpriteLoader((uint32_t)-1);

    /* Keep the elapsed time and statistics aligned for two-line arena names. */
    strcpy(tallyArenaText, tallyArenaNames[tallyArena]);
    len = strlen(tallyArenaText);
    for (index = 0; index < len; index++)
        if ((uint8_t)tallyArenaText[index] == '\n')
            break;
    elapsed = tallyElapsedTicks / 20;
    label->flags = 0;
    (label++)->text = (char *)tallyHeaderText;
    sprintf(tallyElapsedText, tallyTimeFormat, elapsed / 60, elapsed % 60,
            index >= len ? tallyBreak : tallyNoBreak);
    label->flags = 0;
    (label++)->text = (char *)(tallyHeaderText + 1);
    index = 144;
    shortLabel = tallyShortLabels;
    do {
        label->text = *shortLabel++;
        index++;
        label->flags = 0;
        label++;
    } while (index < 149);

    window = TextAddWindow(-73, -31, 146, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(int32_t *)(mData + 0x8004) = window;
    window = TextAddWindow(-168, 1, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 1);
    *(int32_t *)(mData + 0x8008) = window;
    window = TextAddWindow(-114, 1, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, -1);
    *(int32_t *)(mData + 0x800c) = window;
    window = TextAddWindow(72, 1, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 1);
    *(int32_t *)(mData + 0x8010) = window;
    window = TextAddWindow(126, 1, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, -1);
    base = tallyPlayers;
    *(int32_t *)(mData + 0x8014) = window;

    for (index = 0, player = base; index < 2; index++, player++) {
        int32_t offset;
        /* Keep the current record as the induction pointer. */
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(player) : "0"(player));
#endif
        player->wins += player->round_wins;
        player->kills += player->round_kills;
        player->deaths += player->round_deaths;

        opponent = (SfTallyPlayer *)((1 - index) * sizeof(*base) + (uintptr_t)base);
        if (opponent->round_ticks > 0 &&
            (opponent->round_ticks < opponent->best_ticks || opponent->best_ticks == 0))
            opponent->best_ticks = opponent->round_ticks;

        seconds = opponent->round_ticks / 20;
        heading = tallyStatsHeading[0];
        sprintf(buffer, tallyRoundFormat, heading, player->round_wins,
                player->round_kills, player->round_deaths, seconds / 60, seconds % 60);
        offset = index * 8;
        TextAddString(*(int32_t *)(mData + offset + 0x8008), buffer, -1, 0);

        seconds = opponent->best_ticks / 20;
        heading = tallyStatsHeading[1];
        sprintf(buffer, tallyTotalFormat, heading, player->wins,
                player->kills, player->deaths, seconds / 60, seconds % 60, player->matches);
        TextAddString(*(int32_t *)(mData + offset + 0x800c), buffer, -1, 0);
    }
}

/* SF3 unit: title2_title2reset_cursors_74cc | Title2ResetCursors_74CC */
/* SF3 retail BIN/TITLE2.OVL +0x74CC. Name is a guess: resets both title cursors and, when
 * the save area flag is clear, releases its six 44-byte entries. */
#include "sf2/recovered.h"

extern int32_t mCursors[4];
extern uint8_t *mData;
extern int32_t title2Pool_80122720;
extern void iKillCursor(int32_t cursor);
extern void Title2Native_800128E4(int32_t pool, uint8_t *entry);

void Title2ResetCursors_74CC(void)
{
    int32_t i;
    int32_t *cursor;
    iKillCursor(0);
    iKillCursor(1);
    InterfaceForceOff(0, 0);
    cursor = mCursors;
    mCursors[1] = 0;
    *cursor = 0;
    mCursors[3] = 0;
    mCursors[2] = 0;
    *(int16_t *)cursor = 1;
    *(int16_t *)&mCursors[2] = 1;
    if (*(int32_t *)(mData + 0x9C00) == 0) {
        for (i = 0; i < 6; i++) {
            Title2Native_800128E4(title2Pool_80122720, mData + 0x9BD8 + i * 44);
        }
    }
}


/* SF3 unit: title2_setup_yes_no | iTitleSetupYesNo */
/* SF3 retail TITLE2.OVL +0x7590. Recovered from the TITLE counterpart.
 * iTitleSetupYesNo is a descriptive reconstruction name. */
#include <stdint.h>

typedef uint32_t SfAddress;

typedef struct TitleRow { int32_t kind; int32_t unknown4; SfAddress *sprite; } TitleRow;
typedef struct TitleModeEntry { int32_t count; TitleRow *rows; uint8_t unknown8[24]; } TitleModeEntry;
extern int32_t mTitleMode;
extern TitleModeEntry mModes[];
extern int32_t mCurItem;
extern uint8_t *mData;
extern void InterfaceSetMode(int32_t a, int32_t b);
extern SfAddress TextAddWindow(int32_t x, int32_t y, int32_t w, int32_t h);
extern void TextSetWindowColor(SfAddress window, int32_t a, int32_t b, int32_t c);
extern void TextSetWindowJustification(SfAddress window, int32_t a);
extern void TextSetStringIntensity(SfAddress sprite, int32_t r, int32_t g, int32_t b);

void iTitleSetupYesNo(void)
{
    TitleModeEntry *mode = &mModes[mTitleMode];
    TitleRow *row = mode->rows;
    SfAddress window;
    int32_t i;

    InterfaceSetMode(0, 10);
    window = TextAddWindow(-114, -38, 220, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(SfAddress *)(mData + 0x8004) = window;
    TextSetStringIntensity(*row->sprite, 180, 180, 240);
    if (mode->count >= 2) {
        row++;
        if (row->kind == 1) {
            for (i = 0; i < 2; i++) {
                if (i == mCurItem)
                    TextSetStringIntensity(row->sprite[i], 180, 180, 240);
                else
                    TextSetStringIntensity(row->sprite[i], 110, 130, 200);
            }
        }
    }
}

/* SF3 unit: title2_i_initialize_chooser | iInitializeChooser */
/* SF3 retail TITLE2 +0x76FC..+0x772C: complete chooser initializer.
 * The mode table at file +0xC414 uses +0x76FC as its initialize callback.
 * The former +0x7718 match was the guarded routine's store suffix, beginning
 * in its branch delay slot. The full routine writes the mode word only when
 * the state word at mData+0x9A7C is zero.
 * The SF2 initializer supplies the name and common store behavior. */
#include "sf2/recovered.h"

void iInitializeChooser(void)
{
    extern int32_t titleModeWord;
    extern uint8_t *mData;

    if (*(uint32_t *)(mData + 0x9A7C) == 0)
        titleModeWord = 1;
}

/* SF3 unit: title2_title2refresh_name_772c | Title2RefreshName_772C */
/* SF3 retail BIN/TITLE2.OVL +0x772C. Name is a guess: copies up to eight name characters
 * (space shown as '_') into one-character strings and refreshes their text entries. */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern uint8_t mNameChars[8][4];
extern int32_t *mNameText;
extern int32_t TextReplaceString(int32_t text, uint8_t *string);

void Title2RefreshName_772C(void)
{
    int32_t i;
    for (i = 0; i < 8; i++) {
        uint8_t c = mData[i + 0x9A44];
        if (c == 0) {
            break;
        }
        if (c == ' ') {
            mNameChars[i][1] = '_';
        } else {
            mNameChars[i][1] = c;
        }
        mNameText[i] = TextReplaceString(mNameText[i], mNameChars[i]);
    }
}


/* SF3 unit: title2_title2create_window_77f0 | Title2CreateWindow_77F0 */
/* SF3 retail BIN/TITLE2.OVL +0x77F0. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern int32_t title2Window_8011747C;

void Title2CreateWindow_77F0(void)
{
    int32_t window = TextAddWindow(-50, -38, 100, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    title2Window_8011747C = window;
}


/* SF3 unit: title2_empty_update_callbacks | iUpdateNewGame iUpdateTitle */
/* Two contiguous, independent TITLE2 functions at +0x7850/+0x7858.
 * Mode 0 update points to the first (+0xC3AC); mode 10 update points
 * to the second (+0xC4EC). The per-frame dispatcher calls them without
 * arguments and ignores returns. Names follow the corresponding SF2
 * title-mode table roles; SF3's implementations are empty.
 * The complete allocation is 16 bytes, with no extra padding credit. */
void iUpdateTitle(void)
{
}

void iUpdateNewGame(void)
{
}

/* SF3 unit: title2_title2enter_mode17_7860 | Title2EnterMode17_7860 */
/* SF3 retail BIN/TITLE2.OVL +0x7860. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern int32_t mTitleMode;
extern int32_t title2Word_80121BC0;
extern void Title2Callee_2760(void);

void Title2EnterMode17_7860(void)
{
    Title2Callee_2760();
    mTitleMode = 17;
    title2Word_80121BC0 = 0;
}

/* SF3 unit: title2_function_07894 | Title2Function_07894 */
/* SF3 retail BIN/TITLE2.OVL +0x7894..+0x7A18: Title2Function_07894 (388 bytes); the assembler pads its .text to 400 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* Title2Function_07894 (SF2 twin title_06BB0): fades a row of title sprites (selected one brightens and is displayed, the others dim and are removed at 0). */
/* Title2Function_07894: Fades a row of title sprites: the selected sprite brightens towards 0x40 (0x80 when highlighted, with transparency mode 4) and is added to the display, the others dim by 10 and are removed when they reach 0. */
void Title2Function_07894(struct TitleSprite { uint8_t pad00[0x14]; uint8_t r; uint8_t g; uint8_t b; uint8_t pad17[0x11]; int32_t f28; } *s, int32_t n, int32_t sel, int32_t big)
{
    extern int32_t EGSDisplayAddSprite(uint8_t *display, uint8_t *object);
    extern void EGSTextureSetSpriteTransparency(struct TitleSprite *s, int32_t mode);
    uint8_t c[3];
    int32_t i, max;

    for (i = 0; i < n; i++) {
        struct TitleSprite *p = &s[i];
        c[0] = p->r;
        c[1] = p->g;
        c[2] = p->b;
        if (i != sel) {
            if (c[0] != 0) {
                if (c[0] > 10) {
                    c[0] -= 10;
                } else {
                    c[0] = 0;
                    if (p->f28 != 0)
                        EGSDisplayDeleteSprite((uint8_t *)gTextCamera, (uint8_t *)p);
                }
                c[2] = c[0];
                c[1] = c[0];
                EGSTextureSetSpriteTransparency(p, 1);
            }
        } else {
            max = big ? 0x80 : 0x40;
            if (c[0] != max) {
                if (c[0] < max - 10) {
                    c[0] += 10;
                } else {
                    if (big)
                        EGSTextureSetSpriteTransparency(p, 4);
                    c[0] = max;
                }
                c[2] = c[0];
                c[1] = c[0];
                if (p->f28 == 0)
                    EGSDisplayAddSprite((uint8_t *)gTextCamera, (uint8_t *)p);
            }
        }
        p->r = c[0];
        p->g = c[1];
        p->b = c[2];
    }
}

/* SF3 unit: title2_function_07a18 | Title2Function_07A18 */
/* SF3 retail BIN/TITLE2.OVL +0x7A18..+0x7BFC: Title2Function_07A18 (484 bytes); the assembler pads its .text to 496 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* Title2Function_07A18 (SF2 twin title_06D34): multiplayer title preview update - services stream requests, shows the selected arena preview (dimmed in mode 8 unless unlocked) and both selected player previews when loaded. Renamed labels: D_8012A504->D_8012D6F8, func_80152500->Title2Function_07894. */
/* Title2Function_07A18: Multiplayer title preview update: services stream requests, then (outside the multiplayer sub-mode) shows the selected arena preview if it is loaded - dimmed in title mode 8 unless the arena is unlocked - and shows both selected player previews when their models are loaded (title_06BB0). */
void Title2Function_07A18(void)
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
    extern uint8_t *mData;
    extern int32_t mTitleMpMode;
    extern int32_t mTitleMode;
    extern uint32_t mMpArenasUnlocked[];
    extern uint32_t mMpArenasLoaded[];
    extern uint32_t mMpPlayersLoaded[];
    extern uint8_t sf_elevator_door_info_npc;
    extern uint8_t gGameOptionFlagsB __asm__("gGameOptionFlags");
    extern uint8_t D_8012D6F8;
    extern void CheckStreamRequests(int32_t a);
    extern void Title2Function_07894(uint8_t *s, int32_t n, int32_t sel, int32_t big);
    uint32_t ok;
    int32_t arena;
    int32_t player;

    CheckStreamRequests(0);
    if (mTitleMpMode == 0) {
        /* Register hint (emits no instruction): keeps the mode in v1 and the constant 8 in v0 as in retail. */
        register int32_t mode __asm__("$3") = mTitleMode;
        arena = sf_elevator_door_info_npc;
        if (mode == 8)
            ok = BitArrayTest(mMpArenasUnlocked, arena);
        else
            ok = 1;
        if (BitArrayTest(mMpArenasLoaded, arena))
            Title2Function_07894(mData + 0x1C4F0, 10, arena, ok);
    }
    player = gGameOptionFlagsB;
    if (BitArrayTest(mMpPlayersLoaded, player))
        Title2Function_07894(mData + 0x1C6A8, 27, player, 1);
    player = D_8012D6F8;
    if (BitArrayTest(mMpPlayersLoaded, player))
        Title2Function_07894(mData + 0x1CB78, 27, player, 1);
}

/* SF3 unit: title2_function_07bfc | Title2Function_07BFC */
#include "sf3/recovered.h"

/* SF3 retail BIN/TITLE2.OVL +0x7BFC (344 bytes): Title2Function_07BFC. Placeholder offset name; no SF1/SF2
 * name is attested. Refreshes the options-screen selector rows (game option flags, controller config with
 * its availability bit, settings selection) through Title2Function_07894. Fresh C from the SF3 disassembly;
 * the bit-array test that retail inlines is a GNU nested auto inline helper. */
void Title2Function_07BFC(void)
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
    extern struct Settings {
        uint8_t sel;
        uint8_t pad2[59];
        struct Ctl {
            uint8_t cur;
            uint8_t pad[7];
            uint8_t joy[10][5];
        } ctl;
    } gSettings_8012D6F8;
    extern uint8_t gGameOptionFlagsB __asm__("gGameOptionFlags");
    extern uint32_t D_8015C794[];
    extern int32_t D_8015C76C;
    extern char **D_8015C780;
    extern uint8_t *mData;
    extern void Title2Function_07894(uint8_t *s, int32_t n, int32_t sel, int32_t big);
    extern void Title2CallWithContext_5C84(int32_t context, char *value);
    struct Ctl *ctl;
    int32_t cur;
    int32_t sel;

    Title2Function_07894(mData + 0x1C6A8, 12, gGameOptionFlagsB, 1);
    ctl = &gSettings_8012D6F8.ctl;
    cur = ctl->cur;
    Title2Function_07894(mData + 0x1C4F0, 10, cur, BitArrayTest(D_8015C794, cur));
    sel = gSettings_8012D6F8.sel;
    Title2Function_07894(mData + 0x1CB78, 5, sel, 1);
    Title2Function_07894(mData + 0x1D048, 6, D_8015C76C, ctl->joy[cur][sel] >= D_8015C76C);
    Title2CallWithContext_5C84(1, D_8015C780[D_8015C76C]);
}

/* SF3 unit: title2_title2pop_when_count_reached_7d5c | Title2PopWhenCountReached_7D5C */
/* SF3 retail BIN/TITLE2.OVL +0x7D5C. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern void iTitlePopMode(void);

void Title2PopWhenCountReached_7D5C(void)
{
    if (!(*(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52))) {
        iTitlePopMode();
    }
}

/* SF3 unit: title2_title2leave_mp_7db4 | Title2LeaveMp_7DB4 */
/* SF3 retail BIN/TITLE2.OVL +0x7DB4. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t title2Word_8015C790;
extern int32_t title2Word_8015C798;
extern void Title2Callee_B654(int32_t player, int32_t value);
extern void Title2Callee_B6E4(int32_t player, int32_t value);
extern void MenuCallee_800A6BA0(void);
extern void Title2Native_80026E94(uint8_t *data);

void Title2LeaveMp_7DB4(void)
{
    Title2Callee_B654(0, 10);
    Title2Callee_B6E4(0, 27);
    Title2Callee_B6E4(1, 27);
    MenuCallee_800A6BA0();
    title2Word_8015C790 = 0;
    title2Word_8015C798 = 0;
    InterfaceForceOff(0, 0);
    *(int32_t *)(mData + 0x17CE8) = 4075;
    Title2Native_80026E94(mData + 0x18CEC);
}

/* SF3 unit: title2_function_07e3c | Title2Function_07E3C */
#include "sf2/recovered.h"

/* SF3 retail BIN/TITLE2.OVL +0x7E3C (228 bytes): Title2Function_07E3C. Placeholder offset name; no SF1/SF2
 * name is attested. Multiplayer-chooser teardown: resets the arena/player selectors, deletes the six tally
 * sprites that hold a handle, flushes stream requests, clears the loaded flags, forces the interface off and
 * closes the chooser file. Fresh C from the SF3 disassembly. */
typedef struct SfTallySprite {
    uint8_t unknown_00[20];
    uint8_t r, g, b;
    uint8_t unknown_17[17];
    int32_t handle;
} SfTallySprite;

extern uint8_t *mData;

void Title2Function_07E3C(void)
{
    extern int32_t mMpArenasLoaded;
    extern int32_t mMpPlayersLoaded;
    extern void Title2Function_0B654(int32_t unused, int32_t count);
    extern void Title2Function_0B6E4(int32_t player, int32_t count);
    int32_t i;

    Title2Function_0B654(0, 10);
    Title2Function_0B6E4(0, 12);
    Title2Function_0B6E4(1, 5);
    for (i = 0; i < 6; i++) {
        SfTallySprite *sprite = (SfTallySprite *)(mData + 0x1D048) + i;
        if (sprite->handle)
            EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)sprite);
    }
    FlushAllStreamRequests();
    mMpArenasLoaded = 0;
    mMpPlayersLoaded = 0;
    InterfaceForceOff(0, 0);
    *(int32_t *)(mData + 0x17CE8) = 4075;
    EGSFileClose((SfAddress *)(mData + 0x18CEC));
}


/* SF3 unit: title2_i_leave_tally | iLeaveTally */
#include "sf2/recovered.h"

/* SF3 retail BIN/TITLE2.OVL +0x7F44: iLeaveTally, 296 bytes. Ported from SF2
 * src/recovered/title_overlay_ovla_d.c; SF3 shrinks the first sprite list to 10 at mData+0x1C4F0, the per-player
 * lists to 27 at mData+0x1C6A8 and moves the tally word to mData+0x17CE8 (all visible in the target). */
void iLeaveTally(void)
{
    typedef struct { uint8_t unknown_00[20]; uint8_t r, g, b; uint8_t unknown_17[17]; int32_t handle; } SfTallySprite;
    extern uint8_t *mData;
    extern int32_t mMpArenasLoaded;
    extern int32_t mMpPlayersLoaded;
    SfTallySprite *sprite;
    int32_t i;
    int32_t j;
    uint32_t k;

    mMpArenasLoaded = 0;
    mMpPlayersLoaded = 0;
    sprite = (SfTallySprite *)(mData + 0x1C4F0);
    for (i = 0; i < 10; i++) {
        sprite[i].r = sprite[i].g = sprite[i].b = 0;
        if (sprite[i].handle)
            EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)&sprite[i]);
    }
    for (j = 0; j < 2; j++) {
        sprite = (SfTallySprite *)(mData + (j * 1232 + 0x1C6A8));
        for (k = 0; k < 27; k++) {
            sprite[k].r = sprite[k].g = sprite[k].b = 0;
            if (sprite[k].handle)
                EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)&sprite[k]);
        }
    }
    FlushAllStreamRequests();
    InterfaceForceOff(0, 0);
    *(int32_t *)(mData + 0x17CE8) = 4075;
}

/* SF3 unit: title2_i_create_multi_string | iCreateMultiString */
/* SF3 retail BIN/TITLE2.OVL +0x806C: iCreateMultiString. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round108.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iCreateMultiString(int32_t count, char *buffer, char **locations, ...)
{
    extern char MenuFormat_8015124C[];
    extern int32_t MenuCallee_800F3170(char *destination, const char *format, ...);
    SfAddress *args = (SfAddress *)(&locations + 1);
    while (count-- > 0) {
        args++;
        *locations = buffer;
        buffer += MenuCallee_800F3170(buffer, MenuFormat_8015124C, (char *)(uintptr_t)args[-1]) + 1;
        locations++;
    }
}

/* SF3 unit: title2_function_08104 | Title2Function_08104 Title2Function_0849C Title2Function_08794 */
/* SF3 retail BIN/TITLE2.OVL +0x8104..+0x8E18: Title2Function_08104 (920 bytes), Title2Function_0849C (760) and Title2Function_08794 (1,668), linked as one .text; the assembler pads the 3,348-byte group to 3,360 (12 unowned alignment bytes after the last routine, flagged on its row). Multiplayer-menu routines whose SF2 twins live in SF2 TITLE. */
#include "sf2/recovered.h"

/* Title2Function_08104 (offset placeholder; SF2 twin title_071D8): adds a list of title strings to a text window. Renamed labels: D_8014C070->D_80151254, D_8015873C->D_8015E840, D_80158758->D_8015E85C, D_80158780->D_8015E884, D_801587AC->D_8015E8B0, Title_iCreateMultiString->iCreateMultiString, D_80158670->D_8015E708. */
void Title2Function_08104(int32_t window, int32_t count, struct TitleEntry { int32_t type; char **text; int32_t *strings; } *entry)
{
    struct SF2Font16 { uint32_t word[4]; };
    extern uint8_t *mData;
    extern uint32_t mTitleMode;
    extern char *D_8015E708[4];
    extern char D_80151254[];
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
    } else if (window == ((int32_t *)(mData + 0x8004))[0]) {
        font = (struct SF2Font16 *)(mData + 0x8098);
    } else if (window == ((int32_t *)(mData + 0x8004))[1]) {
        font = (struct SF2Font16 *)(mData + 0x89F8);
    } else if (window == ((int32_t *)(mData + 0x8004))[2]) {
        font = (struct SF2Font16 *)(mData + 0x9218);
    }
    for (i = 0; i < count; i++, entry++) {
        if (mTitleMode == 8)
            cursor = entry->strings;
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
            sprintf(buffer, D_80151254, D_8015E840);
            n = 2;
            strs[1] = buffer;
            break;
        case 5:
            strs[0] = 0;
            n = 8;
            break;
        case 3:
            sprintf(buffer, D_80151254, D_8015E85C);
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

/* Title2Function_0849C (offset placeholder; SF2 twin title_07570). Renamed labels: D_80156BE4->D_8015CCD4, D_80157000->D_8015D110, func_80151228->Title2Function_056D0, func_80152B28->func_80158A54. */
/* Title2Function_0849C: Title menu (re)build for a selection: picks the first set bit of the selection mask (clearing it from mNewMenu) and its window; in multiplayer mode 8 runs the per-player mode's leave/after/change callbacks around re-filling the window strings, otherwise resets both selections and the 30 string slots, runs the title mode's enter/leave/change callbacks, refills the strings and rebuilds the query windows. */
void Title2Function_0849C(int32_t mode)
{
    struct TitleMode { int32_t unk0; int32_t unk4; int32_t unk8; void (*change)(); void (*enter)(); void (*leave)(); void (*after)(); int32_t unk1C; };
    extern uint8_t *mData;
    extern uint32_t mTitleMode;
    extern uint32_t mNewMenu;
    extern int32_t D_8015D110[];
    extern struct TitleMode mMpModes[];
    extern struct TitleMode mModes[];
    extern int32_t D_8015CCD4[];
    extern int32_t mMpPositions[];
    extern void title_01718(void);
    extern void Title2Function_056D0(void);
    extern void func_80158A54(int32_t window, int32_t a, int32_t b);
    extern void iSetSelection(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    struct TitleMode *m;
    struct TitleMode *md;
    int32_t window;
    int32_t text;
    int32_t i;
    int32_t player;

    window = ((int32_t *)(mData + 0x8004))[0];
    if (mTitleMode == 8 && mode == 7) {
        title_01718();
        Title2Function_056D0();
    }
    for (i = 0; i < 7; i++) {
        if ((mode >> i) & 1) {
            mode = i;
            window = ((int32_t *)(mData + 0x8004))[mode];
            mNewMenu &= ~(1 << mode);
            break;
        }
    }
    if (mTitleMode == 8) {
        m = &mMpModes[D_8015D110[mode]];
        text = m->unk4;
        TextRemoveWindowNow(window);
        player = mode - 1;
        if (m->leave)
            m->leave(player);
        func_80158A54(window, m->unk0, text);
        if (m->after)
            m->after(player);
        if (mode == 0) {
            for (i = 0; i < 2; i++)
                if (mMpPositions[i] == 0)
                    m->change(i, D_8015CCD4[i]);
        } else
            m->change(player, D_8015CCD4[player]);
        return;
    }
    md = &mModes[mTitleMode];
    iSetSelection(0, 0, 0, 0, 0);
    iSetSelection(1, 0, 0, 0, 0);
    for (i = 0; i < 30; i++)
        ((int32_t *)(mData + 0x8020))[i] = -1;
    if (md->enter)
        md->enter();
    window = ((int32_t *)(mData + 0x8004))[mode];
    if (window != -1 && md->unk4)
        func_80158A54(window, md->unk0, md->unk4);
    if (md->leave)
        md->leave();
    if (md->change)
        md->change(D_8015CCD4[0]);
    title_01718();
}

/* Title2Function_08794 (offset placeholder; SF2 twin title_078FC): multiplayer option-screen controller. Renamed labels: D_80156BE4->D_8015CCD4. */
/* Title2Function_08794: Multiplayer title controller handler for one player: picks the player's mode (shared mode 0 until the player moves to his own column), moves the cursor up/down with wrap-around and column hand-over (mode 0 to the player's own mode when the arena list allows it, modes 2-3 back to the shared column when the other player is there), sends left/right to the mode's adjust handler, passes modes 4-5 to iProgramMpController, and handles the back button (leave or pop the title mode) and the select / last-item buttons. */
void Title2Function_08794(int32_t player, uint32_t pressed)
{
    struct MpMode { int32_t count; void *entries; void (*execute)(); void (*change)(); void (*adjust)(); void (*leave)(); void (*after)(); int32_t unk1C; };
    extern int32_t mTitleMpMode[];
    extern int32_t TitleCurItem[] __asm__("D_8015CCD4");
    extern int32_t mMpPositions[];
    extern struct MpMode mMpModes[];
    extern uint32_t mMpArenasUnlocked[];
    extern uint8_t sf_elevator_door_info_npc;
    extern uint32_t mNewMenu;
    extern uint8_t *mData;
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iProgramMpController(int32_t player, uint32_t pressed);
    extern void iChangeMpGeneric(int32_t player, int32_t count, int32_t value);
    extern void iLeaveMpOptions(int32_t player);
    extern void EGSDeviceGraphicsClearScreen(int32_t mode);
    extern void Title2LeaveMp_7DB4(void);
    extern void Title2Shutdown_2760(void);
    extern int32_t mTitleMode;
    extern int32_t title2Word_80121BC0;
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
    int32_t pos = mMpPositions[player];
    uint32_t mode;
    struct MpMode *m;
    int32_t item;

    if (pos == 0)
        mode = mTitleMpMode[0];
    else
        mode = mTitleMpMode[player + 1];
    m = &mMpModes[mode];
    if (pressed & 0xF000) {
        item = 1000;
        if (BitArrayTest(&pressed, 12))
            item = TitleCurItem[player] - 1;
        else if (BitArrayTest(&pressed, 14))
            item = TitleCurItem[player] + 1;
        if (item != 1000) {
        if (item < 0) {
            switch (mode) {
            case 0:
                m->change(player, 1000);
                if (TitleCurItem[player] == 0 && !BitArrayTest(mMpArenasUnlocked, sf_elevator_door_info_npc))
                    return;
                mMpPositions[player] = 1;
                m = &mMpModes[mTitleMpMode[player + 1]];
                break;
            case 2:
            case 3:
                if (mMpPositions[1 - player]) {
                    mMpPositions[player] = 0;
                    m->change(player, 1000);
                    m = &mMpModes[0];
                }
                break;
            }
            item = m->count - 1;
        } else if (item >= m->count) {
            if (mode == 0) {
                mMpPositions[player] = 1;
                m->change(player, 1000);
                m = &mMpModes[mTitleMpMode[player + 1]];
            } else switch (mode) {
            case 2:
            case 3:
                if (mMpPositions[1 - player]) {
                    mMpPositions[player] = 0;
                    m->change(player, 1000);
                    m = &mMpModes[0];
                }
                break;
            }
            item = 0;
        }
        m->change(player, item);
        } else if (m->adjust) {
            if (BitArrayTest(&pressed, 15))
                m->adjust(player, -1);
            else if (BitArrayTest(&pressed, 13))
                m->adjust(player, 1);
        }
        return;
    }
    if (mode - 4 < 2) {
        iProgramMpController(player, pressed);
        return;
    }
    if (BitArrayTest(&pressed, 4)) {
        SysPlaySong(5, 0, 0, 0);
        if (BitArrayTest(mMpArenasUnlocked, sf_elevator_door_info_npc)) {
            if (pos == 0) {
                if (mode == 0) {
                    mMpPositions[player] = 1;
                    iChangeMpGeneric(player, 0, 0);
                } else {
                    iLeaveMpOptions(player);
                    mTitleMpMode[0] = 0;
                    TitleCurItem[player] = 2;
                    mNewMenu |= 1;
                }
            } else if (mode - 2 < 2) {
                EGSDeviceGraphicsClearScreen(0);
                Title2LeaveMp_7DB4();
                Title2Shutdown_2760();
                mTitleMode = 20;
                title2Word_80121BC0 = 0;
            } else {
                mTitleMpMode[player + 1] = player + 2;
                TitleCurItem[player] = 4;
                mNewMenu |= 1 << (player + 1);
            }
        }
        return;
    }
    if (BitArrayTest(&pressed, 6)) {
        m->execute(player);
    } else if (BitArrayTest(&pressed, 11)) {
        if (mode - 2 < 2) {
            m->change(player, m->count - 1);
            m->execute(player);
        }
    }
}

/* SF3 unit: title2_i_title_joystick | iTitleJoystick */
/* SF3 USA retail TITLE2 +0x8E18..+0x9358: iTitleJoystick, 1344 bytes.
 * The existing TITLE pad handler supplies the shared key-repeat and
 * unaligned bit-array idioms. SF3 retail determines the mode-2 gate,
 * mode-15 selection controls, two hidden unlock chords and multiplayer
 * dispatch. Names follow the SF2 original MAP order iTitleJoystickMp,
 * iTitleJoystick, iTitleHandleOff; no prototype code is admitted.
 * These structures are access views, not claims of complete input records.
 * All original code and the sole allocated .text match, with no data credit.
 */
#include "sf2/recovered.h"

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


typedef struct SfTitlePad { uint8_t status; uint8_t unknown1[3]; uint16_t buttons; } SfTitlePad;
typedef struct SfTitleMode { int32_t unknown0, unknown4; void (*select)(void); void (*change)(int32_t item); uint8_t unknown10[16]; } SfTitleMode;

extern SfTitleMode mModes[];
extern int32_t mTitleMode;
extern uint8_t *mData;
extern uint32_t D_8015E700;
extern int32_t mMpArenasUnlocked;
extern int32_t D_8015D1FC;
extern int32_t gCheatInfo;
extern int32_t mTitleMpMode[];
extern uint32_t D_8015D200[];
extern int32_t D_8015D208[];
extern int32_t mCurItem[];
extern uint8_t D_80150E3C[];
extern int32_t EGSDeviceControllerRead(SfTitlePad **, uint32_t);
extern void SysPlaySong(int32_t, int32_t, int32_t, int32_t);
extern void Title2Function_05CC4(uint32_t pressed);
extern void Title2Function_08794(int32_t player, uint32_t pressed);
extern void iTitlePopMode(void);

void iTitleJoystick(int32_t mode)
{
    SfTitleMode *m = &mModes[mode];
    SfTitlePad *pad;
    uint32_t pressed;
    uint32_t buttons;
    int32_t i;

    if (mTitleMode == 2 && *(int32_t *)(mData + 0x9A7C) == 6)
        return;
    for (i = 0; mode == 15 ? i <= 0 : i < 2; i++) {
        EGSDeviceControllerRead(&pad, i ? 4 : 0);
        if (pad->status == 0xFF)
            return;
        buttons = pad->buttons;
        D_8015E700 = buttons;
        if (i == 0 && mTitleMode == 15 && mMpArenasUnlocked != -1 && D_8015D1FC == 1 && buttons == 0x25) {
            SysPlaySong(5, 0, 0, 0);
            mMpArenasUnlocked = -1;
            gCheatInfo |= 0x8000;
            return;
        }
        if (i != 0 && mMpArenasUnlocked != -1 && D_8015E700 == 0x8C && mTitleMpMode[0] == 0) {
            SysPlaySong(5, 0, 0, 0);
            mMpArenasUnlocked = -1;
            return;
        }
        if (buttons == D_8015D200[i]) {
            if (--D_8015D208[i] == 0) {
                D_8015D208[i] = 3;
                D_8015D200[i] = 0;
            }
        } else
            D_8015D208[i] = 10;
        pressed = buttons & ~D_8015D200[i];
        D_8015D200[i] = buttons;
        if (mode == 0) {
            mCurItem[0] = 0;
            m->select();
            return;
        }
        if (pressed == 0)
            continue;
        if (mode == 15) {
            Title2Function_05CC4(pressed);
            return;
        }
        if (mode != 8) {
            if (m->select && BIT_ARRAY_TEST(&pressed, 6)) {
                if (i == 0 || (mode == 0 && mCurItem[0] == 0) ||
                    (mode == 10 && mCurItem[0] == 1) || mode == 13 || mode == 1) {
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
            if (BIT_ARRAY_TEST(D_80150E3C, mode) && BIT_ARRAY_TEST(&pressed, 4)) {
                SysPlaySong(5, 0, 0, 0);
                iTitlePopMode();
            }
        } else {
            Title2Function_08794(i, pressed);
        }
    }
}

#undef BIT_ARRAY_TEST

/* SF3 unit: title2_function_09358 | Title2Function_09498 iTitleLeave */
/* TITLE2 +0x9358..+0x9680. The adjacent save entry is a separate unit. */
#include "sf2/recovered.h"

/* iTitleLeave (offset placeholder; TITLE2 counterpart of TITLE iTitleLeave): deletes the six row sprites, flushes the text camera list and leaves the current title mode (save/load or new-game setup). Renamed labels: titleLevel_80158DD0->titleLevel_8015E0B0. */
typedef struct TitleSprite44 { uint8_t unknown0[40]; uint8_t sprite[4]; } TitleSprite44;
extern uint8_t *mData;
extern void TitleCallee_8002C728(void);
extern int32_t mTitleMode;
extern int32_t titleLevel_8015E0B0;
extern uint8_t titleByte_80122374;
extern uint8_t titleFlagA_80121B78;
extern uint8_t titleFlagB_80121B79;
extern int32_t titleWord_80122020;
extern int32_t titleWord_8012236C;
extern int32_t titleTime_801223B8;
extern uint8_t titleHalf_80121B76;
extern uint8_t titleByte_80121B7B;
extern void EGSListFlush(SfAddress *list);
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
    EGSListFlush((SfAddress *)((uint8_t *)gTextCamera + 148));
    titleByte_80121B7B = 0;
    TitleCallee_8002C728();
    switch (mTitleMode) {
    case 17:
        titleWord_80122020 = 0;
        TitleCallee_8002ACBC(titleLevel_8015E0B0, 1, !titleByte_80122374);
        break;
    case 18:
        TitleCallee_8002ACBC(titleLevel_8015E0B0, !titleWord_8012236C, !titleWord_8012236C);
        break;
    case 19:
        TitleCallee_8002ACBC(titleLevel_8015E0B0, !titleWord_8012236C, !titleWord_8012236C);
        break;
    case 20:
        titleFlagA_80121B78 = 0;
        titleByte_80122374 = 0;
        titleHalf_80121B76 = 0;
        TitleCallee_8002C888(5);
        break;
    }
}

/* Title2Function_09498 (offset placeholder): TITLE2 per-frame title update (counterpart of TITLE TitleFunction_061D4). Renamed labels: D_80150B58->D_80150E40, D_8015744C->D_8015CCFC, iRunSelection->Title2Function_0195C, func_80153ABC->func_80154A74, func_80156328->func_80158DEC, func_80156548->func_80159768, iTitleLeave->iTitleLeave. */

void Title2Function_09498(void) {
    extern int32_t D_8015E5E0;
    extern int32_t D_8015E5E4;
    extern int32_t D_8015E5E8;
    extern int32_t D_8015E5EC;
    extern int32_t mDataWord __asm__("mData"); /* integer view; the file-scope declaration above is a byte pointer */
    extern int32_t mNewMenu;
    extern uint32_t mTitleModeU __asm__("mTitleMode"); /* unsigned view; the file-scope declaration above is signed */
    extern void (*D_8015CCFC[][8])(void);
    extern void InterfaceAnimate(int32_t);
    extern void TextUpdate(void);
    extern void Title2Function_0195C(int32_t);
    extern void iTitleLeave(void);
    extern void iTitleStart(void);
    extern void iTitlePushMode(int32_t);
    extern void func_80158DEC(int32_t);
    extern void func_80159768(uint32_t);
    extern void func_800C54EC(int32_t);
    extern void func_80154A74(void);
    extern uint32_t D_80150E40[];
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

    mode = mTitleModeU;
    InterfaceAnimate(0);
    TextUpdate();
    if (D_8015E5E0 != 0 || D_8015E5E4 != 0) {
        Title2Function_0195C(0);
    }
    if (D_8015E5E8 != 0 || D_8015E5EC != 0) {
        Title2Function_0195C(1);
    }
    if (mode >= 0x11) {
        iTitleLeave();
        return;
    }
    if (mode == 0x10) {
        if (sysTick < 0x28) {
            iTitleStart();
            iTitlePushMode(3);
            return;
        }
        iTitleStart();
        iTitlePushMode(0);
        return;
    }
    if (mNewMenu != 0) {
        func_80158DEC(mNewMenu);
    } else {
        if (D_8015CCFC[mode][0] != 0) {
            D_8015CCFC[mode][0]();
        }
        if (mode == mTitleModeU) {
            func_80159768(mode);
        }
        if (BFT(D_80150E40, mode)) {
            func_800C54EC(mDataWord + 0x17CE0);
        }
    }
    if (mTitleModeU != 3 && mTitleModeU < 0x10) {
        func_80154A74();
    }
}

/* SF3 unit: title2_save_screen | Title2Function_09680 */
#include "sf2/recovered.h"
#include "sf3/mp_game_info.h"

/* Title2Function_09680 (offset placeholder): saves/restores the player selections and names and returns to the title interface. */
void Title2Function_09680(int32_t arg)
{
    /* Two native single-player names contain eight characters. Their NUL
     * occupies the selection byte at +8. Keep the full record accessible
     * to strcpy, including this overlap, as on the original hardware. */
    extern uint16_t D_8015C7A4, D_8015C7A6, D_8015C7A8, D_8015C7AA;
    extern uint32_t D_8015CCC8;
    extern uint32_t D_8015C728[12];
    extern uint32_t D_8015C6BC[27];
    extern uint16_t D_80121B72;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gEOLMultiPlayerDone;
    extern int32_t mTitleMode;
    extern char *strcpy(char *dst, const char *src);
    extern void iTitleStart(void);
    extern void iTitlePushMode(int32_t mode);

    D_8015C7A4 = ((uint8_t *)&gMpGameInfo.player[0])[8];
    D_8015C7A6 = ((uint8_t *)&gMpGameInfo.player[1])[8];
    D_8015C7A8 = gMpGameInfo.a;
    D_8015C7AA = D_80121B72;
    D_8015CCC8 = arg;
    if (mTitleMode == 16) {
        iTitleStart();
        iTitlePushMode(0);
        if (gMultiPlayerFlag) {
            iTitlePushMode(8);
            if (gEOLMultiPlayerDone)
                iTitlePushMode(13);
        } else
            iTitlePushMode(15);
    }
    ((uint8_t *)&gMpGameInfo.player[1])[8] = D_8015C7A6;
    gMpGameInfo.a = D_8015C7A8;
    ((uint8_t *)&gMpGameInfo.player[0])[8] = D_8015C7A4;
    if (!gMultiPlayerFlag)
        strcpy((char *)&gMpGameInfo.player[0], (const char *)D_8015C728[(int16_t)D_8015C7A4]);
    else {
        strcpy((char *)&gMpGameInfo.player[0], (const char *)D_8015C6BC[(int16_t)D_8015C7A4]);
        strcpy((char *)&gMpGameInfo.player[1], (const char *)D_8015C6BC[(int16_t)D_8015C7A6]);
    }
    if (arg != -1)
        iTitlePushMode(2);
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 10);
}

/* SF3 unit: title2_i_mp_sprite_loader | iMpSpriteLoader */
#include "sf2/recovered.h"

/* SF3 retail BIN/TITLE2.OVL +0x9818 (1448 bytes): iMpSpriteLoader. Multiplayer screen sprite loader: finds the
 * arena/player load table for the index, marks it loaded, streams the image from the HOG and builds the sprites. */
typedef struct SfMpLoad { uint32_t *loaded; char *format; char **names; uint32_t base; int32_t count; } SfMpLoad;
typedef struct SfMpSelect { uint8_t id; uint8_t unknown1[0x43]; } SfMpSelect;
typedef struct SfTallyColor { uint8_t r, g, b, cd; } SfTallyColor;

void iMpSpriteLoader(uint32_t index)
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
    auto inline void BitArraySet(uint32_t *bitarray, int32_t index);
    inline void BitArraySet(uint32_t *bitarray, int32_t index)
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
        bitarray[word] |= mask;
    }
    extern SfMpLoad D_80151284[2];
    extern SfTallyColor D_801510EC;
    extern uint8_t *mData;
    extern int16_t POSITION[];
    extern uint32_t mMpArenasLoaded[];
    extern uint32_t mMpPlayersLoaded[];
    extern uint8_t D_8012D734;
    extern SfMpSelect D_8012D6B4[2];
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureLoad(void *texture);
    extern void EGSTextureCreateSprite(void *texture, uint8_t *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureSetSpriteTransparency(uint8_t *sprite, int32_t on);
    char name[32];
    uint8_t *texture[12];
    SfTallyColor color;
    SfMpLoad *load;
    int32_t which;
    int32_t id;
    int32_t count;
    int32_t n;
    int32_t ok;
    int32_t x;
    int32_t y;
    uint8_t *sprite;

    for (which = 0; which != 2; which++) {
        uint32_t base, end;

        load = &D_80151284[which];
        base = load->base;
        end = base + load->count;
        if (index >= base && index < end)
            break;
    }
    if (which != 2) {
        color = D_801510EC;
        id = index - load->base;
        BitArraySet(load->loaded, id);
        switch (which) {
        case 0:
            sprite = mData + 0x1c4f0 + id * 44;
            count = 1;
            x = POSITION[0] - 0x35;
            y = POSITION[1] - 0x56;
            break;
        case 1:
            sprite = mData + 0x1c6a8 + id * 44;
            count = 2;
            x = POSITION[0] - 0xa0;
            y = POSITION[1] - 0x37;
            break;
        }
        texture[0] = mData + 0x18cf0;
        DrawSync(0);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        for (n = 0; n < count; n++) {
            EGSTextureCreateSprite(texture, sprite, x, y, 0, 0);
            sprite[0x14] = color.r;
            sprite[0x15] = color.g;
            sprite[0x16] = color.b;
            EGSTextureSetSpriteTransparency(sprite, 1);
            sprite += 0x4d0;
            x = POSITION[0] + 0x61;
        }
    } else {
        which = 0;
        id = 0;
        load = &D_80151284[0];
    }
    n = gSystemTick[0] & 1;
    if (!BitArrayTest(mMpArenasLoaded, D_8012D734)) {
        which = 0;
        id = D_8012D734;
    } else if (!BitArrayTest(mMpPlayersLoaded, D_8012D6B4[n].id)) {
        which = 1;
        id = D_8012D6B4[n].id;
    } else if (!BitArrayTest(mMpPlayersLoaded, D_8012D6B4[1 - n].id)) {
        which = 1;
        id = D_8012D6B4[1 - n].id;
    } else if (++id >= load->count) {
        id = 0;
        if (++which == 2)
            which = 0;
    }
    load = &D_80151284[which];
    for (;;) {
        while (id + load->base != index) {
            if (!BitArrayTest(load->loaded, id))
                break;
            if (++id >= load->count) {
                id = 0;
                if (++which == 2)
                    which = 0;
                load = &D_80151284[which];
            }
        }
        if (BitArrayTest(load->loaded, id))
            ok = 0;
        else {
            sprintf(name, load->format, load->names[id]);
            ok = StreamHogBlock(name, (SfAddress)(mData + 0x18cf0), 0x3800, id + load->base, (SfAddress)iMpSpriteLoader);
        }
        if (ok == 0)
            return;
        BitArraySet(load->loaded, id);
    }
}

/* SF3 unit: title2_i_tally_sprite_loader | iTallySpriteLoader */
#include "sf2/recovered.h"

/* SF3 retail BIN/TITLE2.OVL +0x9DC0 (1376 bytes): iTallySpriteLoader. Tally screen sprite loader: finds the
 * arena/player load table for the index, marks it loaded, streams the image from the HOG and builds the sprites. */
typedef struct SfMpLoad { uint32_t *loaded; char *format; char **names; uint32_t base; int32_t count; } SfMpLoad;
typedef struct SfMpSelect { uint8_t id; uint8_t unknown1[0x43]; } SfMpSelect;
typedef struct SfTallyColor { uint8_t r, g, b, cd; } SfTallyColor;

void iTallySpriteLoader(uint32_t index)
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
    auto inline void BitArraySet(uint32_t *bitarray, int32_t index);
    inline void BitArraySet(uint32_t *bitarray, int32_t index)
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
        bitarray[word] |= mask;
    }
    extern SfMpLoad D_80151284[2];
    extern SfTallyColor D_801510EC;
    extern uint8_t *mData;
    extern int16_t POSITION[];
    extern uint32_t mMpArenasLoaded[];
    extern uint32_t mMpPlayersLoaded[];
    extern uint8_t D_8012D734;
    extern SfMpSelect D_8012D6B4[2];
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureLoad(void *texture);
    extern void EGSTextureCreateSprite(void *texture, uint8_t *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureSetSpriteTransparency(uint8_t *sprite, int32_t on);
    char name[32];
    uint8_t *texture[12];
    SfTallyColor color;
    SfMpLoad *load;
    int32_t which;
    int32_t id;
    int32_t count;
    int32_t ok;
    int32_t n;
    int32_t x;
    int32_t y;
    uint8_t *sprite;

    for (which = 0; which != 2; which++) {
        uint32_t base, end;

        load = &D_80151284[which];
        base = load->base;
        end = base + load->count;
        if (index >= base && index < end)
            break;
    }
    if (which != 2) {
        color = D_801510EC;
        id = index - load->base;
        BitArraySet(load->loaded, id);
        switch (which) {
        case 0:
            sprite = mData + 0x1c4f0 + id * 44;
            count = 1;
            x = POSITION[0] - 0x35;
            y = POSITION[1] - 0x5c;
            break;
        case 1:
            sprite = mData + 0x1c6a8 + id * 44;
            count = 2;
            x = POSITION[0] - 0x96;
            y = POSITION[1] - 0x41;
            break;
        }
        texture[0] = mData + 0x18cf0;
        DrawSync(0);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        for (n = 0; n < count; n++) {
            EGSTextureCreateSprite(texture, sprite, x, y, 0, 0);
            sprite[0x14] = color.r;
            sprite[0x15] = color.g;
            sprite[0x16] = color.b;
            EGSTextureSetSpriteTransparency(sprite, 1);
            sprite += 0x4d0;
            x = POSITION[0] + 0x57;
        }
    }
    n = gSystemTick[0] & 1;
    if (!BitArrayTest(mMpArenasLoaded, D_8012D734)) {
        which = 0;
        id = D_8012D734;
    } else if (!BitArrayTest(mMpPlayersLoaded, D_8012D6B4[n].id)) {
        which = 1;
        id = D_8012D6B4[n].id;
    } else if (!BitArrayTest(mMpPlayersLoaded, D_8012D6B4[1 - n].id)) {
        which = 1;
        id = D_8012D6B4[1 - n].id;
    } else {
        EGSFileClose((SfAddress *)(mData + 0x18cec));
        return;
    }
    load = &D_80151284[which];
    for (;;) {
        while (id + load->base != index) {
            if (!BitArrayTest(load->loaded, id))
                break;
            if (++id >= load->count) {
                id = 0;
                if (++which == 2)
                    which = 0;
                load = &D_80151284[which];
            }
        }
        if (BitArrayTest(load->loaded, id))
            ok = 0;
        else {
            sprintf(name, load->format, load->names[id]);
            ok = StreamHogBlock(name, (SfAddress)(mData + 0x18cf0), 0x3800, id + load->base, (SfAddress)iTallySpriteLoader);
        }
        if (ok == 0)
            return;
        BitArraySet(load->loaded, id);
    }
}

/* SF3 unit: title2_title2confirm_player_a320 | Title2ConfirmPlayer_A320 */
/* SF3 retail BIN/TITLE2.OVL +0xA320. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern int32_t mCurItem[];
extern int32_t title2Word_8015D110;
extern int32_t title2Silent_8015E580;
extern void Title2Callee_B654(int32_t player, int32_t value);

void Title2ConfirmPlayer_A320(int32_t player)
{
    if (mCurItem[player] == 2) {
        title2Word_8015D110 = 1;
        Title2Callee_B654(player, 10);
        title2Silent_8015E580 |= 1;
        mCurItem[player] = 0;
    }
}


/* SF3 unit: title2_mp_execute_a388 | iExecuteMpOptions iExecuteMpPlayer */
/* SF3 retail BIN/TITLE2.OVL +0xA388..0xA658: iExecuteMpOptions and
 * iExecuteMpPlayer, linked as one 720-byte .text. Both names come from the
 * execute slots of SF3's mMpModes table (the same layout as SF2's
 * title_mp_modes.c). Written from the retail disassembly; iExecuteMpOptions
 * follows SF2's control flow plus SF3's extra settings-file checks. */
#include "sf2/recovered.h"

extern int32_t mCurItem[];
extern uint8_t *mData;
extern uint8_t D_8015E5F8;
extern uint8_t mNumSyphonFiles;
extern uint8_t D_8015E5B8;
extern char *D_8015E908;
extern char *D_8015E90C;
extern char *D_8015E968;
typedef struct MpGameInfo { int32_t pad[2]; uint32_t flags; int32_t rest[14]; } MpGameInfo;
extern MpGameInfo gMpGameInfo[];
extern uint8_t D_8012D734;
extern int32_t D_8015D114[];
extern uint32_t mNewMenu;
extern int32_t titleSelectedLevel;
extern int32_t *D_8015CFDC[];
extern char *D_8015E880;
extern void iKillCursor(int32_t which);
extern void iTitlePushMode(int32_t mode);
extern void iCardCheckError(int32_t error);
extern void iQuery(char *text, int32_t type, int32_t unused, void (*callback)(int32_t));
extern void iSaveSettings(int32_t save);
extern void SysPlaySong(int32_t bank, int32_t sound, int32_t volume, int32_t position);
extern void iStartFirstLevel(int32_t mode);
extern void Title2Function_01C0C(void);
extern int32_t TextReplaceString(int32_t string, char *text);
extern void iChangeMpGeneric(int32_t player, int32_t item, int32_t change);

void iExecuteMpOptions(int32_t player)
{
    if (mCurItem[player] == 6) {
        int32_t state;
        iKillCursor(0);
        iKillCursor(1);
        iTitlePushMode(14);
        state = *(int32_t *)(mData + 0x9A7C);
        if (state == 1)
            goto one;
        if (state == 0)
            goto zero;
        if (state == 2)
            goto two;
        goto zero;
one:
        iCardCheckError(1);
        goto done;
two:
        iCardCheckError(2);
        goto done;
zero:
        if (D_8015E5F8 >= 15 && mNumSyphonFiles == 0) {
            iQuery(D_8015E5B8 ? D_8015E90C : D_8015E908, 1, 0, 0);
            goto done;
        }
        if (D_8015E5B8)
            goto settings;
        iQuery(D_8015E968, 2, 0, iSaveSettings);
        goto done;
settings:
        iSaveSettings(1);
done:
        ;
    }
}

void iExecuteMpPlayer(int32_t player)
{
    int32_t item = mCurItem[player];
    int32_t *cur = &mCurItem[player];
    MpGameInfo *info = &gMpGameInfo[player];
    int32_t *text;
    uint32_t bits;

    switch (item) {
    case 4:
        D_8015D114[player] = player + 4;
        bits = mNewMenu;
        *cur = 0;
        mNewMenu = bits | (1 << (player + 1));
        break;
    case 5:
        info->flags |= 0x100;
        if ((gMpGameInfo[1 - player].flags >> 8) & 1) {
            SysPlaySong(5, 1, 0, 0);
            iKillCursor(0);
            iKillCursor(1);
            titleSelectedLevel = D_8012D734 + 29;
            iStartFirstLevel(1);
            Title2Function_01C0C();
            break;
        }
        text = D_8015CFDC[player * 18];
        *text = TextReplaceString(*text, D_8015E880);
        iChangeMpGeneric(player, 5, 0);
        break;
    }
}

/* SF3 unit: title2_i_execute_mp_control | iExecuteMpControl */
/* TITLE2 +0xA658: execute callback for mMpModes[4] and [5], with
 * table references at +0xC86C/+0xC88C. The dispatcher passes a player
 * number and ignores returns. SF2's committed title_mp_modes.c and
 * title_overlay_execmp.c identify the iExecuteMpControl role. */
#include <stdint.h>

void iExecuteMpControl(int32_t player)
{
}

/* SF3 unit: title2_i_change_mp_generic | iChangeMpGeneric */
/* SF3 retail BIN/TITLE2.OVL +0xA660: iChangeMpGeneric. Ported from the SF2 recovered
 * src/recovered/title_overlay_round46.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iChangeMpGeneric(int player, int item, int setting)
{
    typedef struct TitleMpEntry {
        int32_t value;
        void *text;
        SfAddress *rectangles;
    } TitleMpEntry;
    typedef struct TitleMpMode {
        int32_t count;
        TitleMpEntry *entries;
        uint8_t unknown[24];
    } TitleMpMode;
    extern int32_t mMpPositions[2];
    extern int32_t mTitleMpMode[7];
    extern int32_t mCurItem[2];
    extern TitleMpMode mMpModes[6];
    extern void iSetTextRect(int, SfAddress *, int);
    extern void iSetSelection(int, int, int, int, int);
    int mode;
    TitleMpMode *modeEntry;

    if (mMpPositions[player] == 0)
        mode = mTitleMpMode[0];
    else
        mode = mTitleMpMode[player + 1];
    mCurItem[player] = item;
    modeEntry = &mMpModes[mode];
    if (item != 1000)
        iSetTextRect(player, modeEntry->entries[item].rectangles, setting);
    else
        iSetSelection(player, 0, 0, 0, 0);
}

/* SF3 unit: title2_i_change_mp_main | iChangeMpMain */
#include "sf2/recovered.h"

/* SF3 retail BIN/TITLE2.OVL +0xA710: iChangeMpMain, 172 bytes. Ported unchanged from SF2
 * src/recovered/title_overlay_ovla_d.c. */
void iChangeMpMain(int32_t player, int32_t item)
{
    extern int32_t mCurItem[2];
    extern int32_t mMpArenasUnlocked;
    extern uint8_t gMpGameInfo;
    extern void SysPlaySong(int32_t song, int32_t a, int32_t b, int32_t c);
    extern void iChangeMpGeneric(int, int, int);
    SfAddress bits;
    int32_t bit;
    uint32_t tag;
    int32_t word_index;
    uint32_t mask;
    uint32_t word;
    if (mCurItem[player] == 0) {
        bits = (SfAddress)(uintptr_t)&mMpArenasUnlocked;
        bit = (&gMpGameInfo)[136];
        tag = bits & 3;
        if (tag != 0) {
            bit += tag << 3;
            bits &= ~3u;
        }
        word_index = bit >> 5;
        mask = 1u << (bit & 31);
        word = ((const uint32_t *)(uintptr_t)bits)[word_index];
        if (!(word & mask)) {
            SysPlaySong(5, 0, 0, 0);
            return;
        }
    }
    iChangeMpGeneric(player, item, 0);
}

/* SF3 unit: title2_i_change_mp_options | iChangeMpOptions */
/* SF3 retail BIN/TITLE2.OVL +0xA7BC: iChangeMpOptions. Ported from the SF2 recovered
 * src/recovered/title_overlay_round44.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iChangeMpOptions(int player, int option)
{
    extern uint8_t mpOptionIndex_8012D738;
    extern uint8_t gSplitVertical;
    extern void iChangeMpGeneric(int, int, int);
    switch (option) {
    case 0:
        iChangeMpGeneric(player, 0, (mpOptionIndex_8012D738 & 1) + 1);
        break;
    case 1:
        iChangeMpGeneric(player, 1, gSplitVertical != 0);
        break;
    case 5:
        iChangeMpGeneric(player, 5, (uint8_t)SysSoundGetStereoFlag());
        break;
    default:
        iChangeMpGeneric(player, option, 0);
        break;
    }
}

/* SF3 unit: title2_i_change_mp_player | iChangeMpPlayer */
/* SF3 retail BIN/TITLE2.OVL +0xA86C: iChangeMpPlayer. Ported from the SF2 recovered
 * src/recovered/title_overlay_round47.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iChangeMpPlayer(int player, int option)
{
    typedef struct MpGameInfoView {
        uint8_t unknown_00[8];
        uint32_t flags;
        uint8_t unknown_0c[56];
    } MpGameInfoView;
    typedef struct MpPlayerEntriesView {
        uint8_t unknown_00[28];
        SfAddress *name_setting;
        uint8_t unknown_20[40];
    } MpPlayerEntriesView;
    extern MpGameInfoView gMpGameInfo[2];
    extern MpPlayerEntriesView mMpPlayerEntries[2];
    extern uint8_t *mMpPlayerHStrings[];
    extern SfAddress TextReplaceString(SfAddress, uint8_t *);
    extern void iChangeMpGeneric(int, int, int);
    MpGameInfoView *info = &gMpGameInfo[player];

    if (info->flags & 0x100) {
        SfAddress *slot = mMpPlayerEntries[player].name_setting;
        *slot = TextReplaceString(*slot, mMpPlayerHStrings[0]);
        info->flags &= ~0x100;
    }
    switch (option) {
    case 2:
        iChangeMpGeneric(player, 2, ((info->flags >> 9) & 1) + 1);
        break;
    case 3:
        iChangeMpGeneric(player, 3, ((info->flags >> 10) & 1) + 1);
        break;
    default:
        iChangeMpGeneric(player, option, 0);
        break;
    }
}

/* SF3 unit: title2_i_change_mp_control | iChangeMpControl */
/* SF3 retail BIN/TITLE2.OVL +0xA970: iChangeMpControl. Ported from the SF2 recovered
 * src/recovered/title_overlay_round45.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iChangeMpControl(int player, int option)
{
    typedef struct TitleMpEntriesView {
        uint8_t unknown[0x68];
        SfAddress *strings;
    } TitleMpEntriesView;
    typedef struct TitleMpMode {
        int32_t count;
        TitleMpEntriesView *entries;
        uint8_t unknown[24];
    } TitleMpMode;
    extern int32_t mTitleMpMode[7];
    extern TitleMpMode mMpModes[6];
    extern void TextSetStringIntensity(SfAddress, int, int, int);
    extern void iChangeMpGeneric(int, int, int);
    extern void iProgramMpController(int, int);
    TitleMpEntriesView *entries = mMpModes[mTitleMpMode[player + 1]].entries;

    TextSetStringIntensity(entries->strings[1], 110, 130, 200);
    TextSetStringIntensity(entries->strings[2], 110, 130, 200);
    iChangeMpGeneric(player, option, 0);
    iProgramMpController(player, 0);
}

/* SF3 unit: title2_i_modify_mp | iModifyMpMain iModifyMpOptions */
/* SF3 retail BIN/TITLE2.OVL +0xAA90..+0xAD40: iModifyMpMain and iModifyMpOptions,
 * written from the retail disassembly (no SF1/SF2 source). Names come from SF3's
 * mMpModes[0]/[1] modify slots, which match SF2's mMpModes layout. The two
 * routines are contiguous and form one 688-byte .text allocation. */
#include "sf2/recovered.h"

void iModifyMpMain(int32_t player, int32_t dir)
{
    extern int32_t mCurItem[2];
    extern uint8_t gMpGameInfo[];
    extern void Title2InitializeMpMain_B144(int32_t player);
    extern void iChangeMpGeneric(int, int, int);
    uint8_t *arena;
    int32_t delta;

    delta = -1;
    arena = &gMpGameInfo[136];
    if (dir == 1)
        delta = 1;
    switch (mCurItem[player]) {
    case 0:
        if (*arena + delta < 0) {
            *arena = delta + 10;
        } else {
            *arena += delta;
            if (*arena >= 10)
                *arena = 0;
        }
        break;
    case 1:
        if (gMpGameInfo[137] + delta < 0) {
            gMpGameInfo[137] = 99;
        } else {
            gMpGameInfo[137] += delta;
            if (gMpGameInfo[137] >= 100)
                gMpGameInfo[137] = 0;
        }
        break;
    case 2:
        break;
    }
    Title2InitializeMpMain_B144(player);
    iChangeMpGeneric(player, mCurItem[player], 0);
}

void iModifyMpOptions(int32_t player, int32_t dir)
{
    extern int32_t mCurItem[2];
    extern uint8_t gMpGameInfo[];
    extern uint8_t gSplitVertical;
    extern void SysSoundSetMasterVolume(int32_t channel, int32_t volume);
    extern void SysSoundSetStereoFlag(int32_t flag);
    extern void iInitializeMpOptions(int32_t player);
    extern void iChangeMpOptions(int32_t player, int32_t option);
    uint8_t *info;
    int32_t delta;

    delta = -1;
    info = &gMpGameInfo[136];
    if (dir == 1)
        delta = 1;
    switch (mCurItem[player]) {
    case 0:
        if (dir == 1)
            info[4] |= 1;
        else
            info[4] &= ~1;
        break;
    case 1:
        if (dir == 1)
            gSplitVertical = 1;
        else
            gSplitVertical = 0;
        break;
    case 2:
        if (info[5] + delta > 0 && info[5] + delta < 128)
            info[5] += delta;
        SysSoundSetMasterVolume(0, info[5]);
        break;
    case 3:
        if (info[6] + delta > 0 && info[6] + delta < 128)
            info[6] += delta;
        SysSoundSetMasterVolume(1, info[6]);
        break;
    case 4:
        if (info[7] + delta > 0 && info[7] + delta < 128)
            info[7] += delta;
        SysSoundSetMasterVolume(2, info[7]);
        break;
    case 5:
        SysSoundSetStereoFlag(dir == 1);
        break;
    }
    iInitializeMpOptions(player);
    iChangeMpOptions(player, mCurItem[player]);
}

/* SF3 unit: title2_i_modify_mp_player | iModifyMpPlayer */
/* SF3 retail BIN/TITLE2.OVL +0xAD40..+0xAF0C: iModifyMpPlayer (460 bytes); the assembler pads its .text to 464 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iModifyMpPlayer (SF2 twin): steps the selected field of a multiplayer player (model with wrap and loaded check, handicap in steps of 5 within 1..200, two on/off flags), then rebuilds the player and redraws the item. Renamed labels: D_8015655C->D_8015C6BC, D_801565E0->D_8015C79C, D_80156BE4->mCurItem. */
/* iModifyMpPlayer: Multiplayer player setup change: steps the selected field of a player left or right - the character model (wrapping 0..27 and skipping models not loaded, then copying the model name), the handicap (in steps of 5 within 1..200) or the two on/off flags - then rebuilds the player and redraws the changed item. */
void iModifyMpPlayer(int32_t player, int32_t dir)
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
    struct MpPlayer { char name[8]; uint32_t model : 8; uint32_t b8 : 1; uint32_t b9 : 1; uint32_t b10 : 1; uint32_t b11 : 5; uint32_t handicap : 8; uint32_t b24 : 8; uint8_t pad0c[0x38]; };
    extern struct MpPlayer gMpGameInfo[];
    extern int32_t mCurItem[];
    extern uint32_t D_8015C79C[];
    extern char *D_8015C6BC[];
    extern void iInitializeMpPlayer(int32_t player);
    extern void iChangeMpPlayer(int32_t player, int32_t item);
    struct MpPlayer *p;
    int32_t step, v;

    p = &gMpGameInfo[player];
    step = -1;
    if (dir == 1)
        step = 1;
    switch (mCurItem[player]) {
    case 0:
        do {
            if ((int32_t)(p->model + step) < 0) {
                p->model = step + 27;
            } else {
                p->model += step;
                if (p->model >= 27)
                    p->model = 0;
            }
        } while (!BitArrayTest(D_8015C79C, p->model));
        strcpy(p->name, D_8015C6BC[p->model]);
        break;
    case 1:
        step *= 5;
        v = p->handicap + step;
        if (v >= 1 && v <= 200)
            p->handicap += step;
        break;
    case 2:
        if (dir == 1)
            p->b9 = 1;
        else
            p->b9 = 0;
        break;
    case 3:
        if (dir == 1)
            p->b10 = 1;
        else
            p->b10 = 0;
        break;
    }
    iInitializeMpPlayer(player);
    iChangeMpPlayer(player, mCurItem[player]);
}

/* SF3 unit: title2_modify_mp_controller | iModifyMpController */
#include "sf3/recovered.h"

extern int32_t titleMpCurrentItem[2];
extern void titleMpProgramController(int32_t player, int32_t mask);

void iModifyMpController(int32_t player, int32_t choice)
{
    if (titleMpCurrentItem[player] == 8) {
        if (choice == 1) {
            choice = 0x2000;
        } else {
            choice = 0x8000;
        }
        titleMpProgramController(player, choice);
    }
}

/* SF3 unit: title2_i_setup_mp_main | iSetupMpMain */
/* SF3 retail BIN/TITLE2.OVL +0xAF54: iSetupMpMain. Ported from the SF2 recovered
 * src/recovered/title_overlay_round50.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iSetupMpMain(void)
{
    typedef struct TitleDataView {
        uint8_t unknown[0x8004];
        int32_t mp_window;
    } TitleDataView;
    extern char *mStrings[];
    extern char mMpScoreString[32], mMpTimeString[32];
    extern TitleDataView *mData;
    char buffer[32];
    int window;

    sprintf(buffer, mStrings[45], 100);
    sprintf(mMpScoreString, mStrings[41], buffer);
    sprintf(buffer, mStrings[46], 100);
    sprintf(mMpTimeString, mStrings[42], buffer);
    window = TextAddWindow(-89, -27, 178, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->mp_window = window;
}

/* SF3 unit: title2_i_setup_mp_options | iSetupMpOptions */
/* SF3 retail BIN/TITLE2.OVL +0xB018: iSetupMpOptions. Ported from the SF2 recovered
 * src/recovered/title_overlay_ovla_c.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 and SF3's mMpModes[1] setup slot. SF3 uses a wider window (-89, 178; SF2 -72, 144).
 * Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail
 * lease (padded row, flagged unowned_alignment_pad). */#include "sf2/recovered.h"

void iSetupMpOptions(void)
{
    extern uint8_t *mData;
    extern uint8_t gMpGameInfo;
    extern SfAddress mStrings;
    extern uint8_t mMpSfxString[], mMpMusicString[], mMpVoiceString[];
    int32_t window = TextAddWindow(-89, -60, 178, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(int32_t *)(mData + 0x8004) = window;
    (&gMpGameInfo)[141] = SysSoundGetMasterVolume(0);
    (&gMpGameInfo)[142] = SysSoundGetMasterVolume(1);
    (&gMpGameInfo)[143] = SysSoundGetMasterVolume(2);
    sprintf((char *)mMpSfxString, (char *)(uintptr_t)(&mStrings)[54], 100);
    sprintf((char *)mMpMusicString, (char *)(uintptr_t)(&mStrings)[55], 100);
    sprintf((char *)mMpVoiceString, (char *)(uintptr_t)(&mStrings)[56], 100);
}

/* SF3 unit: title2_setup_mp_player | iSetupMpPlayer */
#include "sf3/recovered.h"

extern uint8_t titleMpPlayerEntries[];
extern void *titleMpPlayerSource;
extern void titleMpPlayerCopy(void *destination, void *source, int32_t size);

void iSetupMpPlayer(int32_t index)
{
    titleMpPlayerCopy(&titleMpPlayerEntries[index * 50], titleMpPlayerSource, 100);
}

/* SF3 unit: title2_mp_init | Title2InitializeMpMain_B144 iInitializeMpControl iInitializeMpOptions iInitializeMpPlayer */
/* SF3 retail BIN/TITLE2.OVL +0xB144..0xB654: the multiplayer menu
 * initializers, linked as one 1,296-byte .text. */
#include "sf2/recovered.h"

typedef struct SfTitleMpEntry {
    int32_t value;
    void *text;
    int32_t *rectangles;
} SfTitleMpEntry;

extern SfTitleMpEntry mMpMainEntries[];
extern uint8_t gMpGameInfo[];
extern uint32_t mMpArenasUnlocked;
extern char **mMpArenaNames;
extern char *mMpLockedString;
extern char *mMpOffString;
extern char *mStrings[];
extern char mMpScoreString[32];
extern char mMpTimeString[32];
extern int32_t TextReplaceString(int32_t string, char *text);

void Title2InitializeMpMain_B144(void)
{
    uint8_t *info = &gMpGameInfo[136];
    SfTitleMpEntry *entries = mMpMainEntries;
    int32_t arena = info[0];
    SfAddress bits = (SfAddress)(uintptr_t)&mMpArenasUnlocked;
    int32_t bit = arena;
    uint32_t tag = bits & 3;
    int32_t word_index;
    uint32_t mask;
    uint32_t word;
    char *name;
    int32_t *text;
    char buffer[32];

    if (tag != 0) {
        bit += tag << 3;
        bits &= ~3u;
    }
    word_index = bit >> 5;
    mask = 1u << (bit & 31);
    word = ((const uint32_t *)(uintptr_t)bits)[word_index];
    if (word & mask) {
        name = mMpArenaNames[arena];
    } else {
        name = mMpLockedString;
    }
    text = entries[0].rectangles;
    *text = TextReplaceString(*text, name);
    if (info[1] != 0) {
        sprintf(buffer, mStrings[45], info[1]);
        sprintf(mMpScoreString, mStrings[41], buffer);
    } else {
        sprintf(mMpScoreString, mStrings[41], mMpOffString);
    }
    text = entries[1].rectangles;
    *text = TextReplaceString(*text, mMpScoreString);
    if (info[2] != 0) {
        sprintf(buffer, mStrings[46], info[2]);
        sprintf(mMpTimeString, mStrings[42], buffer);
    } else {
        sprintf(mMpTimeString, mStrings[42], mMpOffString);
    }
}

void iInitializeMpOptions(void)
{
    typedef struct { int32_t value; SfAddress *setting; int32_t *label; } SfTitleMpOptionEntry;
    extern SfTitleMpOptionEntry mMpOptionsEntries[7];
    extern uint8_t gSplitVertical;
    extern uint8_t mMpSfxString[], mMpMusicString[], mMpVoiceString[];
    extern void iModifyMpBool(int32_t *entries, int32_t enabled);
    extern int32_t SysSoundGetStereoFlag(void);
    int32_t *label;

    sprintf((char *)mMpSfxString, mStrings[54], gMpGameInfo[141]);
    label = mMpOptionsEntries[2].label;
    *label = TextReplaceString(*label, (char *)mMpSfxString);
    sprintf((char *)mMpMusicString, mStrings[55], gMpGameInfo[142]);
    label = mMpOptionsEntries[3].label;
    *label = TextReplaceString(*label, (char *)mMpMusicString);
    sprintf((char *)mMpVoiceString, mStrings[56], gMpGameInfo[143]);
    label = mMpOptionsEntries[4].label;
    *label = TextReplaceString(*label, (char *)mMpVoiceString);
    iModifyMpBool(mMpOptionsEntries[0].label + 1, gMpGameInfo[140] & 1);
    iModifyMpBool(mMpOptionsEntries[1].label, gSplitVertical);
    iModifyMpBool(mMpOptionsEntries[5].label, (uint8_t)SysSoundGetStereoFlag());
}

void iInitializeMpPlayer(int32_t player)
{
    typedef struct { int32_t count; SfTitleMpEntry *entries; uint8_t unknown[24]; } SfTitleMpMode;
    typedef struct { uint8_t unknown_00[8]; uint32_t flags; uint8_t unknown_0c[56]; } SfMpGameInfo68;
    extern int32_t mTitleMpMode[7];
    extern SfTitleMpMode mMpModes[6];
    extern char **mMpModelNames;
    extern char mMpPlayerHandicapString[][50];
    extern void iModifyMpBool(int32_t *entries, int32_t enabled);
    SfTitleMpEntry *entries = mMpModes[mTitleMpMode[player + 1]].entries;
    SfMpGameInfo68 *info = &((SfMpGameInfo68 *)gMpGameInfo)[player];
    int32_t *text;

    text = entries[0].rectangles;
    *text = TextReplaceString(*text, mMpModelNames[((uint8_t *)info)[8]]);
    sprintf(mMpPlayerHandicapString[player], mStrings[61], ((uint8_t *)info)[10]);
    text = entries[1].rectangles;
    *text = TextReplaceString(*text, mMpPlayerHandicapString[player]);
    iModifyMpBool(entries[2].rectangles + 1, (info->flags >> 9) & 1);
    iModifyMpBool(entries[3].rectangles + 1, (info->flags >> 10) & 1);
}

void iInitializeMpControl(int32_t player)
{
    typedef struct { int32_t count; SfTitleMpEntry *entries; uint8_t unknown[24]; } SfTitleMpMode;
    extern int32_t mTitleMpMode[7];
    extern SfTitleMpMode mMpModes[6];
    extern uint8_t controllerAssignments[2][8];
    extern int32_t gJoyMap[][9];
    extern char *gButtonStrings[];
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    SfTitleMpEntry *entries = mMpModes[mTitleMpMode[player + 1]].entries;
    int32_t i;
    int32_t string;

    for (i = 0; i < 8; i++) {
        controllerAssignments[player][i] = gJoyMap[player][i];
    }
    for (i = 0; i < 8; i++) {
        int32_t index = controllerAssignments[player][i];
        if (index >= 0) {
            string = TextReplaceString(entries[index].rectangles[1], gButtonStrings[i]);
            TextSetStringJustification(string, 0);
            entries[index].rectangles[1] = string;
        }
    }
}

/* SF3 unit: title2_sprite_fade_b654 | Title2Function_0B654 Title2Function_0B6DC */
/* SF3 retail BIN/TITLE2.OVL +0xB654..0xB6E4: tally sprite clear and an
 * empty stub, linked as one 144-byte .text. */
#include "sf2/recovered.h"

typedef struct SfTallySprite {
    uint8_t unknown_00[20];
    uint8_t r, g, b;
    uint8_t unknown_17[17];
    int32_t handle;
} SfTallySprite;

extern uint8_t *mData;

void Title2Function_0B654(int32_t unused, int32_t count)
{
    SfTallySprite *sprite = (SfTallySprite *)(mData + 0x1C4F0);
    int32_t i;

    for (i = 0; i < count; i++) {
        sprite[i].r = sprite[i].g = sprite[i].b = 0;
        if (sprite[i].handle)
            EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)&sprite[i]);
    }
}

/* A separate native entry, not alignment: mMpModes[1].leave at +0xC820
 * and the direct call at +0x8C80 both target +0xB6DC. The established
 * caller names this iLeaveMpOptions and supplies a player number;
 * preserve the existing export name for regional source ledgers. */
void Title2Function_0B6DC(int32_t player)
{
}

/* SF3 unit: title2_function_0b6e4 | Title2Function_0B6E4 */
/* SF3 retail BIN/TITLE2.OVL +0xB6E4: Title2Function_0B6E4 (168 bytes). Exact at its own bytes; the standalone .text adds 8 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad); the 8-byte stub Title2Function_0B6DC before it is not creditable, so no whole-allocation group exists. */
#include "sf2/recovered.h"

/* Title2Function_0B6E4 (offset placeholder): clears the colour of the first count tally sprites of a player (28 per player) and deletes the displayed ones. */
typedef struct SfTallySprite {
    uint8_t unknown_00[20];
    uint8_t r, g, b;
    uint8_t unknown_17[17];
    int32_t handle;
} SfTallySprite;

extern uint8_t *mData;

void Title2Function_0B6E4(int32_t player, int32_t count)
{
    SfTallySprite *sprite = (SfTallySprite *)(mData + 0x1C6A8) + player * 28;
    int32_t i;

    for (i = 0; i < count; i++) {
        sprite[i].r = sprite[i].g = sprite[i].b = 0;
        if (sprite[i].handle)
            EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)&sprite[i]);
    }
}

/* SF3 unit: title2_i_program_mp_controller | iProgramMpController */
/* SF3 retail BIN/TITLE2.OVL +0xB78C..+0xBD68: iProgramMpController (1,500 bytes); the assembler pads its .text to 1,504 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iProgramMpController (SF2 twin name): multiplayer controller programming screen. Renamed labels: D_8011412C->D_80116E84, D_8014C0E8->D_80151214, D_80156BE4->D_8015CCD4, D_80157100->D_8015D210, D_80157108->D_8015D218. */
/* iProgramMpController: Multiplayer controller programming: on the button rows assigns each pressed button to the current action (clearing its old label and any other button with that action) and relabels it; on the accept row either restores the default map, checks that all eight buttons are assigned and copies them to gJoyMap (or jumps to the first unassigned one), and advances the player's menu; left/right cycle the default/custom/reset state with row highlighting; finally redraws the option. */
void iProgramMpController(int32_t player, uint32_t pressed)
{
    struct MpEntry { int32_t type; char **text; int32_t *strings; };
    struct MpMode { int32_t count; struct MpEntry *entries; int32_t unk8; void (*change)(); void (*enter)(); void (*leave)(); void (*after)(); int32_t unk1C; };
    extern int32_t mTitleMpMode[];
    extern int32_t TitleCurItem[] __asm__("D_8015CCD4");
    extern struct MpMode mMpModes[];
    extern uint32_t D_8015D210[];
    extern uint8_t D_8015D218[];
    extern uint8_t controllerAssignments[][8];
    extern int32_t gJoyMap[][9];
    extern uint32_t mNewMenu;
    extern char D_80151214[];
    extern char *D_80116E84[];
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iInitializeMpControl(int32_t player);
    extern void iChangeMpControl(int32_t player, int32_t option);
    extern void iChangeMpGeneric(int32_t player, int32_t count, int32_t value);
    auto inline void BitArraySet(uint32_t *bitarray, int32_t index);
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline void BitArraySet(uint32_t *bitarray, int32_t index)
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
        bitarray[word] |= mask;
    }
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
    int32_t item = TitleCurItem[player];
    struct MpEntry *entries = mMpModes[mTitleMpMode[player + 1]].entries;
    int32_t i;
    int32_t done;

    if (item < 8) {
        D_8015D210[player] = 0;
        for (i = 0; i < 8; i++) {
            if (BitArrayTest((uint32_t *)&pressed, i)) {
                int32_t j;
                uint8_t old = controllerAssignments[player][i];
                if (old != item && old != 0xFF)
                    entries[old].strings[1] = TextReplaceString(entries[old].strings[1], D_80151214);
                for (j = 0; j < 8; j++)
                    if (controllerAssignments[player][j] == item)
                        controllerAssignments[player][j] = 0xFF;
                controllerAssignments[player][i] = item;
                entries[item].strings[1] = TextReplaceString(entries[item].strings[1], D_80116E84[i]);
                SysPlaySong(5, 2, 0, 0);
            }
        }
        return;
    }
    entries += 8;
    if (BitArrayTest((uint32_t *)&pressed, 6)) {
        done = 0;
        switch (D_8015D210[player]) {
        case 2:
            for (i = 0; i < 9; i++)
                gJoyMap[player][i] = D_8015D218[i];
            iInitializeMpControl(player);
            break;
        case 1: {
            uint32_t bits = 0;
            for (i = 0; i < 8; i++)
                if (controllerAssignments[player][i] != 0xFF)
                    BitArraySet(&bits, controllerAssignments[player][i]);
            for (i = 0; i < 8; i++)
                if (!BitArrayTest(&bits, i))
                    break;
            if (i == 8) {
                for (i = 0; i < 8; i++)
                    gJoyMap[player][i] = controllerAssignments[player][i];
                done = 1;
            } else {
                iChangeMpControl(player, i);
            }
            break;
        }
        case 0:
            iInitializeMpControl(player);
            done = 1;
            break;
        }
        if (done) {
            mTitleMpMode[player + 1] = player + 2;
            TitleCurItem[player] = 4;
            mNewMenu |= 1 << (player + 1);
        }
        return;
    }
    if (BitArrayTest((uint32_t *)&pressed, 13)) {
        switch (D_8015D210[player]) {
        case 0:
            D_8015D210[player] = 1;
            TextSetStringIntensity(entries->strings[1], 0x8C, 0xF0, 0x8C);
            SysPlaySong(5, 2, 0, 0);
            break;
        case 1:
            D_8015D210[player] = 2;
            TextSetStringIntensity(entries->strings[1], 0x6E, 0x82, 0xC8);
            TextSetStringIntensity(entries->strings[2], 0xF0, 0x8C, 0x8C);
            SysPlaySong(5, 2, 0, 0);
            break;
        }
    } else if (BitArrayTest((uint32_t *)&pressed, 15)) {
        switch (D_8015D210[player]) {
        case 1:
            D_8015D210[player] = 0;
            TextSetStringIntensity(entries->strings[1], 0x6E, 0x82, 0xC8);
            SysPlaySong(5, 2, 0, 0);
            break;
        case 2:
            D_8015D210[player] = 1;
            TextSetStringIntensity(entries->strings[1], 0x8C, 0xF0, 0x8C);
            TextSetStringIntensity(entries->strings[2], 0x6E, 0x82, 0xC8);
            SysPlaySong(5, 2, 0, 0);
            break;
        }
    }
    iChangeMpGeneric(player, 8, D_8015D210[player]);
}

