/* SF3 unit: title2_animate_level | AnimateLevel */
#include "sf3/title2_names.h"
/* PAL adaptation of src/recovered/title2_animate_level.c. Each extra text sprite moves subsequent fields by 16 bytes. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* SF3 retail BIN/TITLE2.OVL +0x1410: iAnimateLevel. Exact at its own bytes; the standalone .text adds 4 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round9.c (AnimateLevel, SF2 637040a). SF3 interface lines at gInterface+(0xCCC + PAL_HUD_SHIFT)/+(0xCE4 + PAL_HUD_SHIFT) (SF2 +0xCC8/+0xCE0) and frame packets at mData+0x17CE0 (SF2 +0x19CB4); same C as TITLE AnimateLevel. Renamed SF2-address labels: D_8014BC88->D_80150DB0, D_80157388->D_8015D228, D_801578F8->D_8015D738, D_80157E68->D_8015DC48, TitleCallee_800621C4->TitleCallee_80064664, TitleCallee_800623B8->TitleCallee_80064858. */
/* iAnimateLevel: Title level-select panel animation: builds or deletes the two frame lines and animates the border and grid. */
uint8_t iAnimateLevel(uint8_t start, int32_t step)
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

/* SF3 unit: title2_function_059f4 | Title2Function_05A98 */
#include "sf3/title2_names.h"
/* PAL adaptation of src/recovered/title2_function_059f4.c. Address notes refer to the US source. */
#include "sf3/recovered.h"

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

/* iReplaceMini: multiplayer setup - format and redraw one window line. */
void iReplaceMini(char *name)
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
            strcpy(buf, name);
        else
            sprintf(buf, D_8015E734);
    } else {
        strcpy(buf, name);
    }
    ((SfAddress *)(mData + 0x8020))[D_8015D1FC] = TextReplaceString(((SfAddress *)(mData + 0x8020))[D_8015D1FC], buf);
}

/* SF3 unit: title2_window_animate_01064 | Title2Function_01064 */
#include "sf3/title2_names.h"
/* PAL adaptation of src/recovered/title2_window_animate_01064.c. Each extra text sprite moves subsequent fields by 16 bytes. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf2/recovered.h"

/* SF3 retail BIN/TITLE2.OVL +0x1064 (940 bytes): AnimateTallyScreen. Title mode 13
 * window animator: on start builds the frame/line styles and the grid lines, then the four highlight lines; on
 * close deletes them; every step animates the border and grid and sizes the highlight box. Called from
 * iAnimateMemCardScreen (title2_window_reveal_160c.c). */
uint8_t AnimateTallyScreen(uint8_t start, int32_t step)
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

/* SF3 unit: title2_window_reveal_009b8 | Title2Function_009B8 */
#include "sf3/title2_names.h"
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

uint8_t AnimateMiniScreen(uint8_t start, int32_t step)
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

/* SF3 unit: title2_window_reveal_00c9c | Title2Function_00C9C */
#include "sf3/title2_names.h"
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

uint8_t AnimateTwoPlayerScreen(uint8_t start, int32_t step)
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

/* SF3 unit: title2_window_reveal_160c | Title2Function_0160C */
#include "sf3/title2_names.h"
/* PAL adaptation of src/recovered/title2_window_reveal_160c.c. Each extra text sprite moves subsequent fields by 16 bytes. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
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
extern uint8_t AnimateMiniScreen(uint8_t start, int32_t step);
extern uint8_t AnimateTwoPlayerScreen(uint8_t start, int32_t step);
extern uint8_t AnimateTallyScreen(uint8_t start, int32_t step);
#ifdef SF_PS1_MATCHING
#undef iAnimateLevel
#define iAnimateLevel Title2Function_01410
#endif
extern uint8_t iAnimateLevel(uint8_t start, int32_t step);

uint8_t iAnimateMemCardScreen(uint8_t start, int32_t step)
{
    uint8_t *iface = Title2InterfaceBuffer;
    uint8_t *line = iface + (3276 + PAL_HUD_SHIFT);

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            Title2Native_80064664(13, D_80150AE8, D_8015D228, D_8015D738, mData + 0x17CE0);
            Title2Native_80064858(D_8015DC48, 20, 10, -124, 120, -42, 58, 5, 6);
            EGSDisplayBuildLineF(line, 0xB4645A, 0x440080, 0x440080);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
            line = iface + (3300 + PAL_HUD_SHIFT);
            EGSDisplayBuildLineF(line, 0xB4645A, 0x370080, 0x440080);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
        } else {
            EGSDisplayDeletePoly(gTextCamera, line);
            line = iface + (3300 + PAL_HUD_SHIFT);
            EGSDisplayDeletePoly(gTextCamera, line);
        }
    } else {
        *(uint32_t *)(iface + (3292 + PAL_HUD_SHIFT)) = ((128 - step * 139 / 12) & 0xFFFF) | 0x440000;
    }
    InterfaceAnimateBorder(step, 13, D_8015D228, D_8015D738);
    InterfaceAnimateGrid(step, 20, 10, D_8015DC48);
    return 1;
}

