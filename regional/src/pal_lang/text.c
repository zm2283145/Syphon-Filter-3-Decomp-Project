/* SF3 unit: text_window_mini | TextSetWindowMini */
#include "sf3/recovered.h"

/*
 * PAL French/German/Italian/Spanish builds: the mini (narrow-font) window mode
 * is not used with the localised fonts, so the setter always clears flag 0x10
 * and ignores its argument. US/PAL-E: src/recovered/text_window_mini.c.
 */
void TextSetWindowMini(uint32_t index, uint32_t mini)
{
    SfTextWindowView *window = sf3_text_window_for_index(index);
    (void)mini;
    if (window)
        window->flags &= ~0x10u;
}

/* SF3 unit: text_add_string_common | iTextAddStringCommon */
/* Localized PAL version of src/recovered/text_add_string_common.c. Address notes below refer to that source. */
/* Adapted from SF2 text_add_string_common.c and SF1 demo_map_matches.c.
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
#include "sf3/text.h"

struct SfTextSpriteBlock;

/* Adapted from SF1 iTextAddStringCommon (60f93aa, demo_map_matches.c).
 * The low byte of the ticket identifies the slot. The next byte holds
 * the running checksum of the input characters. */
int32_t iTextAddStringCommon(SfTextWindowView *window, uint8_t *text, int32_t ticks,
                             void *sprites, int16_t *x, int16_t *y)
{
    typedef struct SfTbGlyph {
        SfAddress node;
        uint8_t r, g, b, pad;
        int16_t x, y;
        uint8_t u, v, w, h;
    } SfTbGlyph;
    typedef struct SfTbString {
        SfAddress glyphs;
        uint32_t start, end;
        uint16_t length;
        uint16_t xOffset;
        uint8_t r, g, b;
        uint8_t lineCount;
        uint8_t flags;
        uint8_t serial;
        uint16_t speed;
        SfAddress next;
    } SfTbString;
    SfTbString *s;
    extern uint8_t mDashCoords[3];
    extern struct SfTextSpriteBlock *iTextAllocateSpriteBlock(int32_t count);
    extern int32_t EGSDisplayAddChar(uint8_t *display, SfAddress *sprite);
    extern int32_t iTextGetButton(uint8_t *token, void *sprite);
    extern uint8_t iTextConvertCharToSprite(int32_t code, void *sprite, int32_t mini);
    extern void iMaybeTextUpdate(void);
    SfTbGlyph *ch;
    SfTbGlyph *wordStart;
    int32_t len;
    int32_t i;
    int32_t lines;
    int32_t startX;
    int32_t sum;
    int32_t dx;
    int32_t rows;
    int32_t dy;
    uint32_t tick;
    uint32_t end;
    int32_t late;
    int32_t n;
    int32_t ticket;
    int32_t softHyphen;
    uint8_t code;

    wordStart = 0;
    lines = 1;
    sum = 0;
    startX = *x;
    if ((window != 0 && (window->width == 0 || window->height == 0)) || (sprites != 0 && ((SfTbGlyph *)sprites)->node != 0)) {
        return -1;
    }
    n = mCurStringIndex;
    s = (SfTbString *)&mStringCache[n];
    while (s->flags & 1) {
        if (++mCurStringIndex >= 64) {
            mCurStringIndex = 0;
        }
        if (n == mCurStringIndex) {
            return -1;
        }
        s = (SfTbString *)&mStringCache[mCurStringIndex];
    }
    len = Textstrlen(text);
    if (!sprites) {
        sprites = iTextAllocateSpriteBlock(len);
        if (!sprites) goto failed;
    }
    s->glyphs = (SfAddress)(uintptr_t)sprites;
    if (window != 0) {
        window->flags |= 3;
    }
    late = mNextUpdate != gSystemTick[0];
    tick = gSystemTick[0];
    s->start = tick + late;
    end = tick + ticks;
    s->end = end;
    if (end < tick) {
        s->end = -1;
    }
    ch = ((SfTbGlyph *)(uintptr_t)s->glyphs);
    n = 0;
    softHyphen = 0;
    for (; *text != 0; text++) {
        code = *text;
        sum += code;
        switch (code) {
        case '\\':
            softHyphen = 1;
            wordStart = 0;
            break;
        case ' ':
            softHyphen = 0;
            wordStart = 0;
            *x += 4;
            break;
        case '\r':
            break;
        case '\t':
            if (window != 0) {
                *x = window->x + ((*x - window->x) / 25 + 1) * 25;
            } else {
                *x = ((SfTbGlyph *)sprites)->x + ((*x - ((SfTbGlyph *)sprites)->x) / 25 + 1) * 25;
            }
            softHyphen = 0;
            wordStart = 0;
            break;
        case '\n':
            *x = startX;
            *y += 8;
            softHyphen = 0;
            wordStart = 0;
            lines++;
            break;
        default:
            if (window != 0 && window->y + window->height < *y) {
                goto tooTall;
            }
            if (window == 0 || *x < window->x + window->width) {
                if (wordStart == 0) {
                    wordStart = ch;
                }
                ch->x = *x;
                ch->y = *y;
                ch->b = 0;
                ch->g = 0;
                ch->r = 0;
                if (ch->node == 0) {
                    EGSDisplayAddChar((uint8_t *)(uintptr_t)gTextCamera, &ch->node);
                }
                if (*text == '%') {
                    text++;
                    *x += iTextGetButton(text, ch);
                    if (*text == 'r' || *text == 'l' || *text == 's') {
                        text++;
                    }
                } else {
                    *x += iTextConvertCharToSprite(*text, ch, window != 0 && (window->flags & 0x10));
                }
                if (*text == '-') {
                    softHyphen = 0;
                    wordStart = 0;
                }
                ch++;
                n++;
            } else {
                if (wordStart != 0) {
                    dx = wordStart->x - startX;
                    if (softHyphen) {
                        ch->x = wordStart->x;
                        {
                            int16_t dashY = wordStart->y;
                            uint8_t width = mDashCoords[2], u = mDashCoords[0], v = mDashCoords[1];
                            ch->y = dashY;
                            ch->w = width;
                            ch->u = u;
                            ch->v = v;
                            ch->h = 8;
                            ch->r = ch->g = ch->b = 0;
                        }
                        n++;
                        if (!ch->node) EGSDisplayAddChar((uint8_t *)(uintptr_t)gTextCamera, &ch->node);
                    }
                    for (; wordStart != ch; wordStart++) {
                        wordStart->x -= dx;
                        wordStart->y += 8;
                    }
                    if (softHyphen) {
                        ch++;
                        softHyphen = 0;
                    }
                    wordStart = 0;
                    *x -= dx;
                } else {
                    *x = startX;
                }
                *y += 8;
                lines++;
                text--;
            }
            break;
        }
    }
    /* SF3 uses the window origin for strings with no drawable characters. */
    if (len > 0) {
        s->xOffset = ((SfTbGlyph *)(uintptr_t)s->glyphs)[0].x;
    } else {
        s->xOffset = window->x;
    }
    s->length = n;
    sum &= 0xFF;
    s->lineCount = lines;
    s->serial = sum;
    if (s->length != 0) {
        dy = ((SfTbGlyph *)(uintptr_t)s->glyphs)[n - 1].y - ((SfTbGlyph *)(uintptr_t)s->glyphs)[0].y;
        rows = dy / 8;
        if (rows < 15) {
            s->speed = (rows + 1) << 12;
        } else {
            s->speed = 0xFFFF;
        }
    } else {
        s->speed = 0x1000;
    }
    if (window) {
        if (window->flags & 0x10) s->flags |= 0x80;
        if ((window->flags & 0x20) && s->lineCount > 1) {
            int32_t shift = (s->lineCount - 1) * 8;
            for (i = 0; i < s->length; i++) ((SfTbGlyph *)(uintptr_t)s->glyphs)[i].y -= shift;
        }
        s->r = window->color[0];
        s->g = window->color[1];
        s->b = window->color[2];
        goto finish;
tooTall:
        s->length = n;
        iTextDeleteString((SfTextStringView *)s);
failed:
        return -1;
    } else {
        s->b = s->g = s->r = 128;
    }
finish:
    s->flags |= 1;
    iMaybeTextUpdate();
    ticket = mCurStringIndex | (sum << 8);
    if (++mCurStringIndex >= 64) mCurStringIndex = 0;
    return ticket;
}

/* SF3 unit: text_window_offsets | iTextGetWindowOffsets */
/* Localized PAL version of src/recovered/text_window_offsets.c. Address notes below refer to that source. */
#include "sf3/recovered.h"

void iTextGetWindowOffsets(const uint8_t *window, uint16_t *x,
                           uint16_t *y)
{
    const uint8_t *node =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(window + 0x14);
    register int32_t width __asm__("$3") = 0;
    register int32_t offset __asm__("$7");
    register int32_t result __asm__("$3");
    register uint32_t inset __asm__("$2");

    while (node) {
        const uint8_t *glyph =
            (const uint8_t *)(uintptr_t)*(const SfAddress *)node;
        width += glyph[0x13];
        node = (const uint8_t *)(uintptr_t)*(const SfAddress *)(node + 8);
    }
    /* Keep the byte load unsigned until the explicit sign extension,
     * and finish the subtraction before reading the window flags. */
    inset = window[7];
    __asm__ volatile ("" : "+r" (inset));
    offset = width * 8 - (int8_t)inset;
    __asm__ volatile ("" : "+r" (offset) : : "memory");
    result = offset;
    if (*(const uint32_t *)window & 0x20) {
        result = -offset;
    }
    *y = result + *(const uint16_t *)(window + 0x0a);
    *x = *(const uint16_t *)(window + 8);
}

/* SF3 unit: itext_string_rect | iTextStringRect */
/* Localized PAL version of src/recovered/itext_string_rect.c. Address notes below refer to that source. */
/* SF3 MAIN 0x800AA10C: ported from SF2 src/recovered/sf2_claude_main_r6.c (iTextStringRect) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8011F9B0->D_8012270C. */
#include "sf2/recovered.h"

/* iTextStringRect: measures the screen rectangle covered by a text string (all lines, recursing into the next line, or the first only) into the shared static box and returns its address. Ported from the SF1 decomp (SfTextStringRectOf) with SF2's 16-byte character records (x/y at +8/+10, byte width at +14) and gp-small box */
int16_t *iTextStringRect(uint8_t *s, int32_t all)
{
    typedef struct SfTextRectBox { int16_t x; int16_t y; int16_t w; int16_t h; } SfTextRectBox;
    typedef struct SfTextRectChar { uint8_t pad_0[8]; int16_t x; int16_t y; uint8_t pad_c[2]; uint8_t w; uint8_t pad_f; } SfTextRectChar;
    typedef struct SfTextRectString {
        SfTextRectChar *chars;
        uint8_t pad_4[8];
        uint16_t length;
        uint8_t pad_e[6];
        uint8_t flags;
        uint8_t pad_15[3];
        uint8_t *next;
    } SfTextRectString;
    extern SfTextRectBox SfTextStringRectBox __asm__("D_8012270C");
    SfTextRectString *str = (SfTextRectString *)s;
    SfTextRectChar *ch;
    int32_t i;
    int32_t lineHeight;

    if (str == 0) {
        return 0;
    }
    lineHeight = 8;
    ch = str->chars;
    SfTextStringRectBox.x = ch->x;
    SfTextStringRectBox.y = ch->y;
    SfTextStringRectBox.w = ch->w;
    SfTextStringRectBox.h = lineHeight;
    if (all && str->next != 0) {
        iTextStringRect(str->next, 1);
    }
    for (i = 0; i < str->length; i++, ch++) {
        if (SfTextStringRectBox.x > ch->x) {
            SfTextStringRectBox.w += SfTextStringRectBox.x - ch->x;
            SfTextStringRectBox.x = ch->x;
        }
        if (SfTextStringRectBox.y > ch->y) {
            SfTextStringRectBox.h += SfTextStringRectBox.y - ch->y;
            SfTextStringRectBox.y = ch->y;
        }
        if (SfTextStringRectBox.w + SfTextStringRectBox.x < ch->w + ch->x) {
            SfTextStringRectBox.w = ch->x + ch->w - SfTextStringRectBox.x;
        }
        if (SfTextStringRectBox.h + SfTextStringRectBox.y < ch->y + lineHeight) {
            SfTextStringRectBox.h = ch->y + lineHeight - SfTextStringRectBox.y;
        }
    }
    return &SfTextStringRectBox.x;
}

/* SF3 unit: text_update_window | iTextUpdateWindow */
/* Localized PAL version of src/recovered/text_update_window.c. Address notes below refer to that source. */
/* SF3 MAIN 0x800AA808: ported from SF2 src/recovered/sf2_sweep_round14.c (sf_func_800A7BD4) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: func_800A8798->func_800AB3CC. */
#include "sf2/recovered.h"

/* iTextUpdateWindow: Text window string ticker: walks a window's string list (or the persistent list), scrolls lines when earlier strings expire, deletes expired strings and removes empty windows, animates strings on/off, and returns the earliest pending deadline; then clamps the window scroll and runs or frees the window background. */
uint32_t iTextUpdateWindow(SfTextWindowView *win) {
    extern void iTextAnimateStringOn(uint8_t *node);
    extern void func_800AB3CC(uint8_t *node);
    extern void iRunWindowBackground(SfTextWindowView *window);
    SfListNode *prev;
    uint8_t *s;
    uint16_t *p;
    uint8_t *g;
    int32_t i;
    int32_t scroll;
    SfListNode *node;
    int32_t step;
    int32_t dt;
    int32_t h;
    uint32_t result;
    uint32_t count;
    uint32_t dl;
    uint32_t tick;
    auto inline int32_t duration(uint8_t *t, uint32_t c);
    auto inline int32_t duration(uint8_t *t, uint32_t c) { return (int32_t)(c << 12) / *(uint16_t *)(t + 0x16) + 8; }

    result = -1;
    if (win != 0) {
        node = (SfListNode *)win->strings;
    } else {
        node = (SfListNode *)mPersistentText;
    }
    scroll = 0;
    if (node != 0) {
        do {
            s = (uint8_t *)node->value;
            if (s[0x14] & 0x10) {
                if (*(uint32_t *)(s + 8) < 0xFFFFFFFF) {
                    *(uint32_t *)(s + 8) += 1;
                }
                goto next;
            }
            if (win != 0 && scroll != 0) {
                for (; s != 0; s = *(uint8_t **)(s + 0x18)) {
                    g = *(uint8_t **)s;
                    i = 0;
                    if (i < *(uint16_t *)(s + 0xC)) {
                        p = (uint16_t *)(g + 0xA);
                        do {
                        if (!(win->flags & 0x20)) {
                            *p -= scroll;
                        } else {
                            *p += scroll;
                        }
                            i++;
                            p += 8;
                        } while (i < *(uint16_t *)(s + 0xC));
                    }
                }
                s = (uint8_t *)node->value;
            }
            step = 8;
            dl = *(uint32_t *)(s + 8);
            tick = gSystemTick[0];
            if (tick >= dl) {
                dt = tick - dl;
                h = s[0x13];
                if (dt > 0) {
                    scroll += h;
                }
                if (dt >= 8) {
                    iTextDeleteString((SfTextStringView *)s);
                    prev = node;
                    node = (SfListNode *)node->next;
                    if (win != 0) {
                        win->unknown_07 -= step * h;
                        EGSListRemove(&win->strings, prev);
                        if (win->strings == 0 && win->background == 0) {
                            iTextRemoveWindow(win);
                        }
                    } else {
                        EGSListRemove(&mPersistentText, prev);
                    }
                    continue;
                }
                iTextAnimateStringOff(s);
                result = 0;
            } else {
                for (; s != 0; s = *(uint8_t **)(s + 0x18)) {
                    count = *(uint16_t *)(s + 0xC);
                    if (*(uint32_t *)(s + 4) + duration(s, count) >= gSystemTick[0]) {
                        iTextAnimateStringOn(s);
                        result = 0;
                    } else if ((*(uint32_t *)(s + 0x10) & 0xFFFFFF) !=
                               (*(uint32_t *)(*(uint8_t **)s + count * 16 - 0xC) & 0xFFFFFF)) {
                        func_800AB3CC(s);
                        result = 0;
                    } else if (*(uint32_t *)(s + 8) < result) {
                        result = *(uint32_t *)(s + 8);
                    }
                }
            }
        next:
            node = (SfListNode *)node->next;
        } while (node != 0);
    }
    if (win != 0) {
        if ((int8_t)(win->unknown_07 += scroll) < 0) {
            win->unknown_07 = 0;
        }
        if (win->strings == 0 && (int8_t)win->unknown_07 != 0) {
            win->unknown_07 = 0;
        }
        if (win->background != 0) {
            if (win->strings != 0 && (win->flags & 2)) {
                iRunWindowBackground(win);
                return result;
            }
            if (*(uint32_t *)win->background != 0) {
                EGSDisplayDeletePoly(gTextCamera, (uint8_t *)win->background);
            }
        }
    }
    return result;
}

