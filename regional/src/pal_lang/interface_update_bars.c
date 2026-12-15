/* Localized PAL version of src/recovered/interface_update_bars.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* Adapted from SF2 src/recovered/interface_update_bars.c.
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
#include "sf3/recovered.h"

#ifdef SF_PS1_MATCHING
#define BAR_BEFORE(p, q) ((int32_t)(uintptr_t)(p) < (int32_t)(uintptr_t)(q))
#define BAR_REGISTER(reg) __asm__(reg)
#define BAR_ASSIGN(dst, src) __asm__("" : "=r"(dst) : "0"(src))
#define BAR_KEEP_WITH(q, v) __asm__("" : "=r"(q) : "0"(q), "r"(v))
#define BAR_KEEP2(a, b) __asm__("" : : "r"(a), "r"(b))
#define BAR_KEEP3(a, b, c) __asm__("" : : "r"(a), "r"(b), "r"(c))
#define BAR_MEMORY() __asm__("" : : : "memory")
#define BAR_RELEASE_A0() __asm__("" : : : "$4")
#else
#define BAR_BEFORE(p, q) ((p) < (q))
#define BAR_REGISTER(reg)
#define BAR_ASSIGN(dst, src) ((dst) = (src))
#define BAR_KEEP_WITH(q, v) ((void)0)
#define BAR_KEEP2(a, b) ((void)0)
#define BAR_KEEP3(a, b, c) ((void)0)
#define BAR_MEMORY() ((void)0)
#define BAR_RELEASE_A0() ((void)0)
#endif

/* Clamp each change to five pixels. The lower bound has three
   register allocations across the four original call sites. */
static inline int32_t maximum(int32_t a, int32_t b)
{
    if (a < b)
        a = b;
    return a;
}
static inline int32_t minimum(int32_t a, int32_t b)
{
    if (a > b)
        a = b;
    return a;
}

static inline int maxThird(int a, int b)
{
    {
        register int v BAR_REGISTER("$6");
        BAR_ASSIGN(v, a);
        a = v;
    }
    if (a < b)
        a = b;
    return a;
}
static inline int maxFourth(int a, int b)
{
    {
        register int v BAR_REGISTER("$3");
        BAR_ASSIGN(v, a);
        a = v;
    }
    if (a < b)
        a = b;
    return a;
}

/* Two adjoining widths share the first box. The two additional boxes
 * are only updated in single-player mode. Empty constraints preserve the
 * retail register allocation and load scheduling without emitting code. */
void iInterfaceUpdateBars(uint8_t *iface)
{
    typedef struct {
        int32_t unknown[3];
        uint32_t color;
        int16_t x0, y0, x1, y1, x2, y2, x3, y3;
    } Bar;
    typedef struct {
        int16_t x, y;
    } Point;
    typedef struct {
        Bar bars[4];
        uint8_t box[3][48];
        int32_t ids[3];
        /* INIT initializes a contiguous block of 16-byte text sprites at +0x11C. */
        uint8_t label0[PAL_FIRST_LABEL * 16];
        uint8_t label1[PAL_SECOND_LABEL * 16];
        uint8_t label2[(PAL_HUD_GLYPHS - PAL_FIRST_LABEL - PAL_SECOND_LABEL) * 16];
    } Group;
    typedef union {
        uint32_t word;
        uint8_t c[4];
    } Color;
    extern int32_t TextAddPersistentString(SfAddress, int32_t, int16_t, int16_t);
    extern void TextSetStringIntensity(uint32_t, uint8_t, uint8_t, uint8_t);
    extern int32_t TextReplaceString(int32_t, char *);
    extern void TextRemoveString(uint32_t);
    extern int32_t iAnimateBarBox(uint8_t *, int16_t *, uint8_t);
    extern char *D_8013C34C, *D_8013C350, *D_8013C354, *D_8013C358;
    extern uint32_t D_8010D16C, D_8010D170, D_8010D174;
#define FIELD(n) (*(int32_t *)(iface + (n)))
#define HIDDEN ((0x1f81 >> FIELD(100)) & 1)
#define SET_COLOR(b, v)                                                    \
    (b)->color = (v) | 0x28000000;                                         \
    ((uint8_t *)&(b)->color)[3] |= 2
#define ADD_LABEL(k, t)                                                          \
    if ((g->ids[k] = TextAddPersistentString(                                    \
             (SfAddress)(uintptr_t)(t), (int32_t)(uintptr_t)g->label##k,       \
             pos.x + (int16_t)(x + 2), pos.y + (int16_t)(y - 8))) != -1)        \
        TextSetStringIntensity(g->ids[k], iface[(3176 + PAL_HUD_SHIFT)], iface[(3177 + PAL_HUD_SHIFT)], iface[(3178 + PAL_HUD_SHIFT)])
#define REMOVE_LABEL(k)                                                    \
    TextRemoveString(g->ids[k]);                                           \
    g->ids[k] = -1
#define LIMIT(a, n)                                                        \
    a = maximum(a, (n) - 5);                                               \
    a = minimum(a, (n) + 5)
/* Interpolate the three color channels, leaving the command byte clear. */
#define PULSE(b, v, w)                                                     \
    {                                                                      \
        uint8_t *p, *q, *r;                                                \
        Color *result;                                                     \
        int32_t u, t;                                                      \
        colors[0].word = v;                                                \
        colors[1].word = w;                                                \
        u = ((int32_t)rcos(gSystemTick[0] << 8) + 4096) >> 5;              \
        t = 256 - u;                                                       \
        result = &out;                                                     \
        BAR_ASSIGN(result, result);                                        \
        r = result->c;                                                     \
        q = colors[1].c;                                                   \
        p = colors[0].c;                                                   \
        out.c[3] = 0;                                                      \
        do {                                                               \
            int32_t value = u * *p++ + t * *q;                             \
            value >>= 8;                                                   \
            BAR_ASSIGN(value, value);                                      \
            {                                                              \
                register uint8_t *h BAR_REGISTER("$6");                    \
                BAR_ASSIGN(h, q);                                          \
                q = h;                                                     \
            }                                                              \
            BAR_KEEP_WITH(q, value);                                       \
            *r++ = value;                                                  \
            q++;                                                           \
        } while (BAR_BEFORE(r, out.c + 3));                                \
        (b)->color = out.word | 0x28000000;                                \
    }
    register Group *g BAR_REGISTER("$19") = (Group *)(iface + 116);
    uint8_t *obj = **(uint8_t ***)(iface + 32);
    int32_t x, y;
    Point pos;
    /* The third word preserves the gap before the interpolated color. */
    Color colors[3], out;
    Bar *first = &g->bars[0];
    Bar *second;
    register Bar *b BAR_REGISTER("$17");
    register char *title BAR_REGISTER("$5");
    int32_t innerWidth;
    int32_t totalWidth;
    int32_t previousWidth;
    int32_t previousTotal;
    BAR_ASSIGN(first, first);
    second = (Bar *)(iface + 148);
    pos.x = FIELD(12) + 7;
    pos.y = FIELD(16) + 6;
    x = FIELD(4);
    y = FIELD(8);

    if (!HIDDEN && FIELD(40) > 0) {
        int16_t *hp = *(int16_t **)(obj + 24);
        int a = hp[3];
        innerWidth = a / 12;
        {
            int h = hp[4];
            totalWidth = h / 3;
        }
        if (!innerWidth) {
            PULSE(second, 255, 0);
            BAR_MEMORY();
            title = D_8013C34C;
        } else {
            SET_COLOR(second, D_8010D16C);
            title = D_8013C350;
        }
    } else {
        totalWidth = 0;
        innerWidth = 0;
        title = 0;
    }
    {
        int x1 = first->x1, x0 = first->x0, x2 = second->x1;
        BAR_KEEP3(x1, x0, x2);
        previousWidth = x1 - x0;
        previousTotal = x2 - x0;
    }
    {
        register int32_t tmp BAR_REGISTER("$21");
        BAR_ASSIGN(tmp, previousWidth);
        previousWidth = tmp;
    }
    BAR_KEEP2(innerWidth, first);

    if (title) {
        int32_t id = g->ids[0];
        if (id != -1) {
            if (previousWidth > 0 && innerWidth == 0)
                g->ids[0] = TextReplaceString(id, title);
            else if (previousWidth == 0 && innerWidth > 0)
                g->ids[0] = TextReplaceString(g->ids[0], title);
        } else {
            BAR_RELEASE_A0();
            ADD_LABEL(0, title);
        }
    } else if (g->ids[0] != -1) {
        REMOVE_LABEL(0);
    }

    iAnimateBarBox(g->box[0], &pos.x, FIELD(40) > 0 && !HIDDEN);
    {
        register int tmp BAR_REGISTER("$21");
        BAR_ASSIGN(tmp, previousWidth);
        previousWidth = tmp;
    }
    if (innerWidth != previousWidth) {
        int32_t width;
        width = maximum(innerWidth, previousWidth - 5);
        width = minimum(width, previousWidth + 5);
        first->x1 = second->x0 = first->x0 + width;
        first->x3 = second->x2 = first->x2 + width;
        totalWidth = maximum(totalWidth, width);
    } else {
        {
            register int tmp BAR_REGISTER("$21");
            BAR_ASSIGN(tmp, previousWidth);
            previousWidth = tmp;
        }
        totalWidth = maximum(totalWidth, innerWidth);
    }
    if (totalWidth != previousTotal) {
        LIMIT(totalWidth, previousTotal);
        second->x1 = first->x0 + totalWidth;
        second->x3 = first->x2 + totalWidth;
    }

    /* The lower two bars have their own show and hide thresholds. */
    if (!gMultiPlayerFlag) {
        int32_t previousFourth, level;
        pos.x += 0; /* The retail point update writes both halfwords. */
        pos.y += 15;
        b = &g->bars[2];
        if (FIELD(40) > 0) {
            level = -1;
            if ((*(uint8_t **)(obj + 32))[0x580]) {
                int16_t *state = *(int16_t **)(obj + 20);
                if (state[0] >= 0) {
                    int v = minimum(state[31], 100);
                    level = ((int)((unsigned)v >> 31) + v) >> 1;
                }
            }
        } else
            level = -1;
        {
            unsigned int t;
            int x1 = b->x1;
            b->color = D_8010D170 | 0x28000000;
            t = ((uint8_t *)b)[15];
            BAR_MEMORY();
            {
                t |= 2;
                previousWidth = x1 - b->x0;
            }
            ((uint8_t *)b)[15] = t;
        }
        if (g->ids[1] == -1) {
            if (level >= 0) {
                ADD_LABEL(1, D_8013C354);
            }
        } else if (level < 0) {
            REMOVE_LABEL(1);
        }
        iAnimateBarBox(g->box[1], &pos.x, level != -1);
        if (level < 0)
            level = 0;
        if (level != previousWidth) {
            level = maxThird(level, previousWidth - 5);
            level = minimum(level, previousWidth + 5);
            b->x1 = b->x0 + level;
            b->x3 = b->x2 + level;
        }

        level = 0;
        pos.x += 0; /* The retail point update writes both halfwords. */
        pos.y += 15;
        b = &g->bars[3];
        if (FIELD(40) > 0) {
            level = 50 - FIELD(96) * 50 / 4096;
            if (level < 3)
                level = 0;
            else if (level > 50)
                level = 50;
        }
        if (level >= 49) {
            PULSE(b, 0, 255);
        } else {
            SET_COLOR(b, D_8010D174);
        }
        previousFourth = b->x1 - b->x0;
        if (g->ids[2] == -1) {
            if (level > 0) {
                ADD_LABEL(2, D_8013C358);
            }
        } else if (!level) {
            REMOVE_LABEL(2);
        }
        iAnimateBarBox(g->box[2], &pos.x, level);
        if (level != previousFourth) {
            level = maxFourth(level, previousFourth - 5);
            level = minimum(level, previousFourth + 5);
            b->x1 = b->x0 + level;
            b->x3 = b->x2 + level;
        }
        FIELD(96) = 4096;
    }
#undef FIELD
#undef HIDDEN
#undef SET_COLOR
#undef ADD_LABEL
#undef REMOVE_LABEL
#undef LIMIT
#undef PULSE
}
