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
            *y += (window != 0 && (window->flags & 0x10)) ? 6 : 8;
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
                        wordStart->y += (window != 0 && (window->flags & 0x10)) ? 6 : 8;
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
                *y += (window != 0 && (window->flags & 0x10)) ? 6 : 8;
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
        if (window != 0 && (window->flags & 0x10)) {
            rows = dy / 6;
        } else {
            rows = dy / 8;
        }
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
