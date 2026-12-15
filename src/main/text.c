/* SF3 unit: text_initialize | TextInitialize */
#include "sf3/recovered.h"

void TextInitialize(uint32_t value)
{
    SfOffset4 defaults = sf3_text_camera_defaults;
    SfTextWindowView *window = mWindowList;
    SfTextStringView *string = mStringCache;
    int32_t i;
    if (value) {
        EGSCameraCreate(0, &defaults, 1, &sf3_text_camera_parameter, 4, 4, 0,
                        &gTextCamera);
        *(uint16_t *)(uintptr_t)(gTextCamera + 6) |= 1;
    }
    mCurSpriteIndex = 0;
    mCurStringIndex = 0;
    mNextUpdate = 0xFFFFFFFFu;
    for (i = 0; i < 8; ++i, ++window) {
        window->width = window->height = window->x = window->y = 0;
        window->strings = 0;
        window->flags = 0;
        window->color[0] = window->color[1] = window->color[2] = 128;
        window->unknown_07 = 0;
        window->background = 0;
    }
    for (i = 0; i < 64; ++i, ++string) {
        string->count = 0;
        string->deadline_08 = 0;
        string->unknown_04 = 0;
        string->glyphs = 0;
        string->next = 0;
        string->flags = 0;
    }
    mPersistentText = 0;
    TextSpriteInitialize(mTextSpriteCache, 175);
}

/* SF3 unit: text_sprite_initialize | TextSpriteInitialize */
#include "sf3/recovered.h"

void TextSpriteInitialize(uint8_t *sprites, uint32_t count)
{
    /* Retail reserves eight stack bytes; the original local is unknown. */
    volatile uint8_t frame[8];
    uint8_t *word = sprites;
    int32_t i = (int32_t)count - 1;
    if (count != 0) {
        do {
            sprites[15] = 8;
            sprites[4] = 0;
            sprites[5] = 0;
            sprites[6] = 0;
            sprites += 16;
            *(uint32_t *)word = 0;
            word += 16;
        } while (--i != -1);
    }
}

/* SF3 unit: text_windows | TextAddWindow TextRemoveWindow TextRemoveWindowNow TextSetWindowJustification iTextRemoveWindow */
#include "sf3/recovered.h"

int32_t TextAddWindow(int32_t x, int32_t y, int32_t width, int32_t height)
{
    SfTextWindowView *window = mWindowList;
    int32_t index;
    for (index = 0; index < 8; ++index, ++window) {
        if (window->x == x && window->y == y &&
            window->width == width && window->height == height) {
            SfListNode *node;
            window->flags |= 3;
            if (window->strings) {
                node = (SfListNode *)(uintptr_t)window->strings;
                do {
                    SfTextStringView *string =
                        (SfTextStringView *)(uintptr_t)node->value;
                    if (gSystemTick[0] >= string->deadline_08) {
                        SfListNode *next = (SfListNode *)(uintptr_t)node->next;
                        iTextDeleteString(string);
                        EGSListRemove(&window->strings, node);
                        node = next;
                    } else
                        node = (SfListNode *)(uintptr_t)node->next;
                } while (node);
            }
            window->unknown_07 = 0;
            return index;
        }
    }
    window = mWindowList;
    index = 0;
    /* The next slot's flags are read before the index bound. */
    while ((window->flags & 1) && index < 8) {
        ++window;
        ++index;
    }
    if (index >= 8)
        return -1;
    window->color[0] = window->color[1] = window->color[2] = 0x80;
    window->x = (int16_t)x;
    window->y = (int16_t)y;
    window->width = (int16_t)width;
    window->height = (int16_t)height;
    window->background = 0;
    window->unknown_07 = 0;
    window->flags = 3;
    return index;
}

uint32_t iTextRemoveWindow(SfTextWindowView *window)
{
    SfListNode *node;
    if ((SfAddress)(uintptr_t)window >=
        (SfAddress)(uintptr_t)(mWindowList + 8))
        return 0;
    if (window->strings) {
        node = (SfListNode *)(uintptr_t)window->strings;
        do {
            iTextRemoveString((SfTextStringView *)(uintptr_t)node->value);
            node = (SfListNode *)(uintptr_t)node->next;
        } while (node);
    } else
        window->flags &= ~1u;
    return 1;
}

uint32_t TextRemoveWindow(uint32_t index)
{
    SfTextWindowView *window = sf3_text_window_for_index(index);
    iMaybeTextUpdate();
    if (window)
        return (uint8_t)iTextRemoveWindow(window);
    return 0;
}

uint32_t TextRemoveWindowNow(uint32_t index)
{
    SfTextWindowView *window = sf3_text_window_for_index(index);
    if (!window)
        return 0;
    while (window->strings) {
        iTextDeleteString((SfTextStringView *)(uintptr_t)
            ((SfListNode *)(uintptr_t)window->strings)->value);
        EGSListRemove(&window->strings,
                      (SfListNode *)(uintptr_t)window->strings);
    }
    window->flags &= ~1u;
    if (window->background &&
        *(uint32_t *)(uintptr_t)window->background != 0)
        EGSDisplayDeletePoly(gTextCamera,
                             (uint8_t *)(uintptr_t)window->background);
    iMaybeTextUpdate();
    return 1;
}

void TextSetWindowJustification(uint32_t index, int32_t justification)
{
    SfTextWindowView *window = sf3_text_window_for_index(index);
    if (window) {
        switch (justification) {
        case 0:
            window->flags |= 4;
            window->flags &= ~8u;
            break;
        case -1:
            window->flags &= ~4u;
            window->flags &= ~8u;
            break;
        case 1:
            window->flags &= ~4u;
            window->flags |= 8;
            break;
        }
    }
}

/* SF3 unit: text_window_mini | TextSetWindowMini */
#include "sf3/recovered.h"

void TextSetWindowMini(uint32_t index, uint32_t mini)
{
    SfTextWindowView *window = sf3_text_window_for_index(index);
    if (window) {
        if ((uint8_t)mini)
            window->flags |= 0x10;
        else
            window->flags &= ~0x10u;
    }
}

/* SF3 unit: text_window_color | TextSetWindowColor */
#include "sf3/recovered.h"

void TextSetWindowColor(uint32_t index, uint32_t color0, uint32_t color1,
                        uint32_t color2)
{
    SfTextWindowView *window = sf3_text_window_for_index(index);
    if (window) {
        window->color[0] = (uint8_t)color0;
        window->color[1] = (uint8_t)color1;
        window->color[2] = (uint8_t)color2;
    }
}

/* SF3 unit: text_window_background | TextSetWindowBackground */
#include "sf3/recovered.h"

uint8_t *TextSetWindowBackground(uint32_t index, uint8_t *packet)
{
    SfTextWindowView *window = sf3_text_window_for_index(index);
    uint8_t *previous = 0;
    if (window) {
        previous = (uint8_t *)(uintptr_t)window->background;
        window->background = (SfAddress)(uintptr_t)packet;
        window->flags |= 0x24;
        if (*(uint32_t *)packet == 0) {
            EGSDisplayBuildPoly4F(packet, 0, 0, 0, 0, 0);
            *(uint16_t *)(packet + 4) = 7;
        }
    }
    return previous;
}

/* SF3 unit: text_activate_all_windows | TextActivateAllWindows */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/text_add_string.c, SF2 retail 0x800A606C); names from the SF2 SYPHON.MAP. */

void TextActivateAllWindows(uint32_t activate)
{
    SfTextWindowView *window = mWindowList;
    int32_t i;
    SfListNode *node;
    uint8_t *string;
    typedef struct SfTextCharView { uint32_t word[4]; } SfTextCharView;
    SfTextCharView *character;
    for (i = 0; i < 9; i++, window++) {
        if (i == 8 || (window->flags & 1)) {
            if (i < 8) {
                node = (SfListNode *)(uintptr_t)window->strings;
                if ((uint8_t)activate) {
                    window->flags |= 2;
                } else {
                    window->flags &= ~2;
                }
            } else {
                node = (SfListNode *)(uintptr_t)mPersistentText;
            }
            for (; node; node = (SfListNode *)(uintptr_t)node->next) {
                string = (uint8_t *)(uintptr_t)node->value;
                character = (SfTextCharView *)(*(uint8_t **)string + *(uint16_t *)(string + 12) * 16);
                if ((uint8_t)activate) {
                    string[0x14] &= ~0x10;
                    while (*(SfTextCharView **)string < character--) {
                        if (character->word[0] == 0x80000000) {
                            EGSDisplayAddChar((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)character);
                        }
                    }
                } else {
                    string[0x14] |= 0x10;
                    while (*(SfTextCharView **)string < character--) {
                        EGSDisplayDeleteChar((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)character);
                        character->word[0] = 0x80000000;
                    }
                }
            }
        }
    }
    if ((uint8_t)activate) {
        iMaybeTextUpdate();
    }
}

/* SF3 unit: text_strlen | Textstrlen */
#include "sf3/recovered.h"

uint32_t Textstrlen(const uint8_t *text)
{
    uint32_t c = *text;
    uint32_t count = 0;
    if (c == 0)
        return 0;
    do {
        if ((uint8_t)c != ' ' && (c - 9u) >= 2u && (uint8_t)c != '\r')
            ++count;
        ++text;
        c = *text;
    } while (c != 0);
    return count;
}

/* SF3 unit: text_allocate_sprite_block | iTextAllocateSpriteBlock */
#include "sf3/recovered.h"

/* iTextAllocateSpriteBlock: name from the SF2 prototype SYPHON.MAP (neighbour after Textstrlen, same 192-byte size as SF2 0x800A103C; globals mCurSpriteIndex/mTextSpriteCache from the same MAP refs); finds count free 16-byte sprite cache slots, wrapping once. */

typedef struct SfTextSpriteBlock {
    int32_t used_00;
    int32_t opaque_04[3];
} SfTextSpriteBlock;

SfTextSpriteBlock *iTextAllocateSpriteBlock(int32_t count)
{
    int32_t cur = mCurSpriteIndex;
    int32_t wrapped = 0;
    int32_t start = cur;
    SfTextSpriteBlock *block;
    int32_t i;

    do {
        if (count + cur >= 175) {
            if (wrapped)
                return 0;
            wrapped = 1;
            cur = 0;
        }
        block = &((SfTextSpriteBlock *)mTextSpriteCache)[cur];
        for (i = count - 1; i >= 0; i--) {
            if (block[i].used_00) {
                int32_t next = cur + i + 1;
                int32_t end = next + count;
                if (cur < start && next >= start)
                    return 0;
                cur = next;
                if (end >= 175 && start < count)
                    return 0;
                block = 0;
                break;
            }
        }
    } while (block == 0);
    mCurSpriteIndex = cur + count;
    return block;
}
/* SF3 unit: text_add_string_common | iTextAddStringCommon */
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

/* SF3 unit: text_window_offsets | iTextGetWindowOffsets */
#include "sf3/recovered.h"

void iTextGetWindowOffsets(const uint8_t *window, uint16_t *x,
                           uint16_t *y)
{
    const uint8_t *node =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(window + 0x14);
    register int32_t width __asm__("$7") = 0;
    register int32_t scale __asm__("$3");
    int32_t product;
    register int32_t offset __asm__("$3");
    register int32_t result __asm__("$7");
    register uint32_t inset __asm__("$2");

    while (node) {
        const uint8_t *glyph =
            (const uint8_t *)(uintptr_t)*(const SfAddress *)node;
        width += glyph[0x13];
        node = (const uint8_t *)(uintptr_t)*(const SfAddress *)(node + 8);
    }
    scale = 8;
    if (window && (*(const uint32_t *)window & 0x10)) {
        scale = 6;
    }
    product = width * scale;
    inset = window[7];
    __asm__ volatile ("" : "+r" (inset));
    inset = (int32_t)(inset << 24) >> 24;
    /* Retain the product in LO until the signed inset is ready. */
    __asm__ volatile ("" : "+r" (inset) : "l" (product));
    offset = product - (int32_t)inset;
    __asm__ volatile ("" : "+r" (offset) : : "memory");
    result = offset;
    if (*(const uint32_t *)window & 0x20) {
        result = -offset;
    }
    *y = result + *(const uint16_t *)(window + 0x0a);
    *x = *(const uint16_t *)(window + 8);
}

/* SF3 unit: text_add_string | TextAddString */
#include "sf3/text.h"

/* Ported from the SF2 repository source (src/recovered/text_add_string.c, SF2 retail 0x800A6B7C); names from the SF2 SYPHON.MAP. */

int32_t TextAddString(uint32_t id, SfAddress text, uint32_t flags, int32_t duration)
{
    extern SfTextStringView *iGetString(uint32_t id);
    uint16_t x;
    uint16_t y;
    SfTextWindowView *window = sf3_text_window_for_index(id);
    int32_t ticket;
    uint8_t *string;
    if (window == 0) {
        return -1;
    }
    iTextGetWindowOffsets((const uint8_t *)window, &x, &y);
    ticket = iTextAddStringCommon(window, (uint8_t *)(uintptr_t)text, (int32_t)flags,
                                      (void *)(uintptr_t)(uint32_t)duration, (int16_t *)&x, (int16_t *)&y);
    if (ticket != -1) {
        string = (uint8_t *)iGetString(ticket);
        *(SfAddress *)(string + 24) = 0;
        EGSListAddToEnd(&window->strings, 0, (uint32_t)(uintptr_t)string);
        if (window->flags & 4) {
            string[0x14] |= 8;
            *(int16_t *)(string + 14) += window->width / 2;
            iPlaceString((SfTextStringView *)string);
        } else if (window->flags & 8) {
            string[0x14] |= 0x40;
            *(int16_t *)(string + 14) += window->width;
            iPlaceString((SfTextStringView *)string);
        }
    }
    return ticket;
}

/* SF3 unit: text_add_string_multi | TextAddStringMulti */
#include "sf3/text.h"

/* TextAddStringMulti: SYPHON.MAP name by position (SF2 order, same size, callees iTextGetWindowOffsets, iTextAddStringCommon, iGetString, iTextRemoveString, EGSListAddToEnd, iPlaceString). Adds 'count' strings to text window 'id' as one chained block (each string's start time follows the previous one's length), rolling back all of them if one fails; returns the first ticket and optionally fills tickets[]. Centred (flag 4) and right-justified (flag 8) windows shift every line by the last line's extent. Field names are authored. */

typedef struct SfMultiGlyph {
    uint8_t pad_00[8];
    int16_t x;
    uint8_t pad_0a[4];
    uint8_t w;
    uint8_t pad_0f;
} SfMultiGlyph;

typedef struct SfMultiString {
    SfMultiGlyph *glyphs;
    uint8_t pad_04[8];
    uint16_t count;
    int16_t x;
    uint8_t pad_10[3];
    uint8_t lines;
    uint8_t flags;
    uint8_t pad_15[3];
    struct SfMultiString *next;
} SfMultiString;

int32_t TextAddStringMulti(uint32_t id, int32_t count, SfAddress *texts, uint32_t flags, int32_t duration,
                           int32_t *tickets)
{
    extern SfMultiString *iGetStringM(int32_t ticket) __asm__("iGetString");
    extern void iTextRemoveStringM(SfMultiString *string) __asm__("iTextRemoveString");
    extern void iPlaceStringM(SfMultiString *string) __asm__("iPlaceString");
    uint16_t x;
    uint16_t y;
    int32_t prev = -1;
    int32_t first = -1;
    SfTextWindowView *window = sf3_text_window_for_index(id);
    int32_t ticket;
    int32_t i;
    int32_t shift;
    SfMultiString *string;
    SfMultiGlyph *last;

    if (window == 0) {
        return -1;
    }
    iTextGetWindowOffsets((const uint8_t *)window, &x, &y);
    for (i = 0; i < count; i++) {
        SfAddress text = texts[i];
        ticket = iTextAddStringCommon(window, (uint8_t *)(uintptr_t)text, (int32_t)flags,
                                      (void *)(uintptr_t)(uint32_t)duration, (int16_t *)&x, (int16_t *)&y);
        if (ticket == -1) {
            while (i-- > 0) {
                iTextRemoveStringM(iGetStringM(tickets[i]));
            }
            for (i = 0; i < count; i++) {
                tickets[i] = -1;
            }
            return -1;
        }
        string = iGetStringM(ticket);
        if (prev != -1) {
            iGetStringM(prev)->next = string;
            iGetStringM(first)->lines += string->lines - 1;
        } else {
            EGSListAddToEnd(&window->strings, 0, (uint32_t)(uintptr_t)string);
            first = ticket;
        }
        if (tickets) {
            tickets[i] = ticket;
        }
        duration += string->count * 16;
        prev = ticket;
    }
    if (window->flags & 4) {
        string = iGetStringM(prev);
        last = &string->glyphs[string->count - 1];
        shift = window->x + window->width;
        shift -= last->x + last->w;
        shift /= 2;
        for (string = iGetStringM(first); string; string = string->next) {
            last = &string->glyphs[string->count - 1];
            string->x = (string->x + last->x + last->w) / 2 + shift;
            string->flags |= 8;
            iPlaceStringM(string);
        }
    }
    if (window->flags & 8) {
        SfMultiGlyph *g;

        string = iGetStringM(prev);
        g = &string->glyphs[string->count - 1];
        shift = window->x + window->width;
        shift -= g->x + g->w;
        for (string = iGetStringM(first); string; string = string->next) {
            g = &string->glyphs[string->count - 1];
            string->x = g->x + g->w + shift;
            string->flags |= 0x40;
            iPlaceStringM(string);
        }
    }
    return first;
}
/* SF3 unit: text_add_persistent_string | TextAddPersistentString */
#include "sf3/text.h"

/* Ported from the SF2 repository source (src/recovered/text_string_speed.c, SF2 retail 0x800A7038); names from the SF2 SYPHON.MAP. */

int32_t TextAddPersistentString(SfAddress text, int32_t duration, int16_t x, int16_t y)
{
    extern SfTextStringView *iGetString(uint32_t id);
    extern SfAddress mPersistentText;
    int16_t px = x;
    int16_t py = y;
    int32_t ticket;
    uint8_t *string;
    if (duration == 0) {
        return -1;
    }
    ticket = iTextAddStringCommon(0, (uint8_t *)(uintptr_t)text, -1,
                                  (void *)(uintptr_t)(uint32_t)duration, &px, &py);
    if (ticket != -1) {
        EGSListAdd(&mPersistentText, (uint32_t)(uintptr_t)iGetString(ticket));
        string = (uint8_t *)iGetString(ticket);
        string[0x14] &= ~0x80;
    }
    return ticket;
}

/* SF3 unit: text_add_movable_string | TextAddMovableString */
#include "sf3/text.h"

/* Ported from the SF2 repository source (src/recovered/text_string_speed.c, SF2 retail 0x800A70D8); names from the SF2 SYPHON.MAP. */

int32_t TextAddMovableString(SfAddress text, uint32_t flags)
{
    extern SfTextStringView *iGetString(uint32_t id);
    extern SfAddress mPersistentText;
    int16_t x;
    int16_t y;
    int32_t ticket;
    uint8_t *string;
    y = 400;
    x = 400;
    ticket = iTextAddStringCommon(0, (uint8_t *)(uintptr_t)text, (int32_t)flags, 0, &x, &y);
    if (ticket != -1) {
        EGSListAdd(&mPersistentText, (uint32_t)(uintptr_t)iGetString(ticket));
        string = (uint8_t *)iGetString(ticket);
        string[0x14] &= ~0x80;
    }
    return ticket;
}

/* SF3 unit: text_remove_string | TextRemoveString */
#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

void TextRemoveString(uint32_t id)
{
    SfTextStringView *string = iGetString(id);

    if (string != NULL) {
        iTextRemoveString(string);
        iMaybeTextUpdate();
    }
}

/* SF3 unit: text_remove_string_internal | iTextRemoveString */
#include "sf3/recovered.h"

/* iTextRemoveString: SYPHON.MAP name by position (between TextRemoveString and TextIsStringShowing, same 180-byte size as the SF2 prototype). gSystemTick is reached through a block-scope scalar alias so each loop iteration reloads it with lui as in retail. */

/* iTextRemoveString: SYPHON.MAP name by position (between TextRemoveString and TextIsStringShowing; same 180 bytes as
 * the SF2 prototype). For every string in the chain it shifts each glyph's colour bytes down by one glyph (the
 * fade-out step) and clamps the string's deadline to the current tick. */
void iTextRemoveString(SfTextStringView *string)
{
    extern uint32_t gSystemTickWord __asm__("gSystemTick");
    int32_t i;

    for (; string != 0; string = (SfTextStringView *)string->next) {
        for (i = 1; i < string->count; i++) {
            ((SfTextGlyphView *)string->glyphs)[i].unknown_00[4] = ((SfTextGlyphView *)string->glyphs)[i - 1].unknown_00[4];
            ((SfTextGlyphView *)string->glyphs)[i].unknown_00[5] = ((SfTextGlyphView *)string->glyphs)[i - 1].unknown_00[5];
            ((SfTextGlyphView *)string->glyphs)[i].unknown_00[6] = ((SfTextGlyphView *)string->glyphs)[i - 1].unknown_00[6];
        }
        if (string->deadline_08 > gSystemTickWord) {
            string->deadline_08 = gSystemTickWord;
        }
    }
}
/* SF3 unit: text_is_string_showing | TextIsStringShowing */
#include "sf3/recovered.h"

/* SF2 SYPHON.MAP names this string-cache query. The low byte of an ID selects
 * the slot. Its upper bits must match the slot generation. */
#ifdef SF_PS1_MATCHING
#define TEXT_REGISTER(name) __asm__(name)
#else
#define TEXT_REGISTER(name)
#endif

uint32_t TextIsStringShowing(uint32_t id)
{
    register SfTextStringView *string;
    register uint32_t slotGeneration TEXT_REGISTER("$5");
    register uint32_t generationDifference TEXT_REGISTER("$2");
    register uint32_t glyphs;
    register uint32_t showing TEXT_REGISTER("$5");

    if (id == (uint32_t)-1)
        goto hidden;

    string = &mStringCache[id & 0xff];
    generationDifference = id >> 8;
    slotGeneration = string->unknown_15[0];
    glyphs = string->glyphs;
    generationDifference = slotGeneration ^ generationDifference;
    showing = generationDifference == 0;

    if (glyphs) {
#ifdef SF_PS1_MATCHING
        /* Preserve the retail byte-mask sequence after the glyph-pointer test. */
        __asm__("" : "=r"(showing) : "0"(showing));
#endif
        showing &= 1;
    } else {
        showing = 0;
    }

    if (string->deadline_08 != (uint32_t)-1) {
        if (string->deadline_08 < mNextUpdate)
            goto hidden;
        showing &= 1;
    }
    goto done;

hidden:
    showing = 0;
done:
    return showing;
}

/* SF3 unit: text_string_speed | TextSetStringSpeed */
#include "sf3/recovered.h"

/* The getter's complete native body is a separate, uncredited reference. */
extern uint8_t *iGetString(uint32_t ticket);

uint32_t TextSetStringSpeed(uint32_t ticket, uint32_t speed)
{
    uint8_t *string = iGetString(ticket);
    uint32_t old = 0;

    if (string) {
        old = *(uint16_t *)(string + 22);
        *(uint16_t *)(string + 22) = speed;
    }
    return old;
}

/* SF3 unit: text_show_string_now | TextShowStringNow */
#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

typedef struct SfTextGlyphColor16 {
    uint8_t pad_00[4];
    uint8_t red_04;
    uint8_t green_05;
    uint8_t blue_06;
    uint8_t pad_07[9];
} SfTextGlyphColor16;

void TextShowStringNow(uint32_t id)
{
    SfTextStringView *string = iGetString(id);
    int32_t i;

    if (string != NULL) {
        string->unknown_04 = 0;
        for (i = 0; i < string->count; i++) {
            ((SfTextGlyphColor16 *)(uintptr_t)string->glyphs)[i].red_04 = 255;
            ((SfTextGlyphColor16 *)(uintptr_t)string->glyphs)[i].green_05 = 255;
            ((SfTextGlyphColor16 *)(uintptr_t)string->glyphs)[i].blue_06 = 255;
        }
    }
}

/* SF3 unit: text_string_make_noise | TextStringMakeNoise */
#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

void TextStringMakeNoise(uint32_t id, uint8_t noise)
{
    SfTextStringView *string = iGetString(id);

    if (string != NULL) {
        if (noise) {
            string->flags |= 4;
        } else {
            string->flags &= ~4;
        }
    }
}

/* SF3 unit: text_move_string_by_id | TextMoveString */
#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

void TextMoveString(uint32_t id, int32_t x, int32_t y)
{
    SfTextStringView *string = iGetString(id);

    if (string != NULL) {
        iMoveString(string, x, y);
    }
}


/* SF3 unit: text_set_string_justification | TextSetStringJustification */
#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

void TextSetStringJustification(uint32_t id, uint32_t justification)
{
    SfTextStringView *string = iGetString(id);

    if (string != NULL) {
        if (justification == 0) {
            string->flags = (string->flags | 8) & ~0x40;
        } else if (justification == 1) {
            string->flags = (string->flags | 0x40) & ~8;
        } else {
            string->flags &= ~0x48;
        }
        iPlaceString(string);
    }
}

/* SF3 unit: text_string_length | TextStringLength */
#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

uint32_t TextStringLength(uint32_t id, uint32_t all)
{
    SfTextStringView *string = iGetString(id);
    uint32_t length = 0;

    if (all) {
        for (; string != NULL; string = (SfTextStringView *)(uintptr_t)string->next) {
            length += string->count;
        }
    } else if (string != NULL) {
        length = string->count;
    }
    return length;
}

/* SF3 unit: itext_string_rect | iTextStringRect */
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
    if (str->flags & 0x80) {
        lineHeight = 6;
    }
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

/* SF3 unit: text_string_rect | TextStringRect */
#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);
uint32_t iTextStringRect(SfTextStringView *string, void *rect);

uint32_t TextStringRect(uint32_t id, void *rect)
{
    SfTextStringView *string = iGetString(id);

    if (string == NULL) {
        return 0;
    }
    return iTextStringRect(string, rect);
}

/* SF3 unit: text_i_window_rect | iTextWindowRect */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/text_add_string.c, SF2 retail 0x800A770C); names from the SF2 SYPHON.MAP. */

int16_t *iTextWindowRect(SfTextWindowView *window)
{
    /* sf_text_window_rect: authored name for the function-static RECT that the MAP lists as "rect.448". */
    extern int16_t sf_text_window_rect[4];
    extern int16_t *iTextStringRect(uint8_t *string, int32_t all);
    SfListNode *node = (SfListNode *)(uintptr_t)window->strings;
    int16_t *rect;
    uint8_t *first = (uint8_t *)(uintptr_t)node->value;
    if (node) {
        rect = iTextStringRect(first, 1);
        sf_text_window_rect[0] = rect[0];
        sf_text_window_rect[1] = rect[1];
        sf_text_window_rect[2] = rect[2];
        sf_text_window_rect[3] = rect[3];
        while ((node = (SfListNode *)(uintptr_t)node->next) != 0) {
            rect = iTextStringRect((uint8_t *)(uintptr_t)node->value, 1);
            if (rect[0] < sf_text_window_rect[0]) {
                sf_text_window_rect[2] += sf_text_window_rect[0] - rect[0];
                sf_text_window_rect[0] = rect[0];
            }
            if (rect[1] < sf_text_window_rect[1]) {
                sf_text_window_rect[3] += sf_text_window_rect[1] - rect[1];
                sf_text_window_rect[1] = rect[1];
            }
            if (rect[0] + rect[2] > sf_text_window_rect[0] + sf_text_window_rect[2]) {
                sf_text_window_rect[2] = rect[0] + rect[2] - sf_text_window_rect[0];
            }
            if (rect[1] + rect[3] > sf_text_window_rect[1] + sf_text_window_rect[3]) {
                sf_text_window_rect[3] = rect[1] + rect[3] - sf_text_window_rect[1];
            }
        }
        sf_text_window_rect[0] -= 3;
        sf_text_window_rect[1] -= 2;
        sf_text_window_rect[2] += 7;
        sf_text_window_rect[3] += 4;
    } else {
        sf_text_window_rect[3] = 0;
        sf_text_window_rect[2] = 0;
        sf_text_window_rect[1] = 0;
        sf_text_window_rect[0] = 0;
    }
    return sf_text_window_rect;
}

/* SF3 unit: text_window_rect | TextWindowRect */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

uint32_t iTextWindowRect(SfTextWindowView *window);

uint32_t TextGetWindowRect(uint32_t index)
{
    SfTextWindowView *window;

    if (index >= 8) {
        window = NULL;
    } else {
        window = &mWindowList[index];
    }
    return iTextWindowRect(window);
}

/* SF3 unit: text_change_string_duration | TextChangeStringDuration */
#include "sf3/recovered.h"

/* gSystemTick is the SF2 prototype SYPHON.MAP counterpart name (absolute word here). */
extern uint32_t gSystemTickAbs[];

SfTextStringView *iGetString(uint32_t id);

uint32_t TextChangeStringDuration(uint32_t id, uint32_t duration)
{
    SfTextStringView *string = iGetString(id);
    uint32_t deadline;

    if (string == NULL) {
        return 0;
    }
    deadline = gSystemTickAbs[0] + duration;
    if (deadline >= string->deadline_08) {
        if (deadline < gSystemTickAbs[0]) {
            string->deadline_08 = (uint32_t)-1;
        } else {
            string->deadline_08 = deadline;
        }
        iMaybeTextUpdate();
    }
    return string->deadline_08;
}

/* SF3 unit: text | TextComputeChecksum */
#include "sf3/recovered.h"

uint32_t TextComputeChecksum(const uint8_t *text)
{
    uint32_t checksum;
    uint8_t character = *text;
    checksum = 0;
    while (character != 0) {
        checksum = character + checksum;
        ++text;
        character = *text;
    }
    return (uint8_t)checksum;
}

/* SF3 unit: text_update_window | iTextUpdateWindow */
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
    /* register hints: retail keeps the list cursor in s4 and the scroll total in s5 */
    register int32_t scroll __asm__("$21");
    register SfListNode *node __asm__("$20");
    int32_t step;
    int32_t dt;
    int32_t n;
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
                if (win != 0 && (win->flags & 0x10)) {
                    step = 6;
                }
                h = s[0x13];
                if (step >= 9) {
                    n = step / 9 + 1;
                    if (8 - step / n < dt) {
                        scroll += n * h;
                    }
                } else if (8 - step < dt) {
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

/* SF3 unit: string_set_use_msg | StringSetUseMsg */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/string_messages.c, SF2 retail 0x800A9B24); names from the SF2 SYPHON.MAP. */

SfAddress StringSetUseMsg(int32_t id, int32_t info_index, int32_t type)
{
    typedef struct { uint8_t pad[0x2A]; uint8_t kind; uint8_t pad2[5]; int32_t link; uint8_t pad3[0x18]; } SfInfo;
    extern SfAddress gUseMsgs[];
    extern uint8_t *gameObjectsInfo_far[];
    extern SfAddress *gGobjArray_far[];
    extern SfAddress gStringTable[];
    extern uint8_t gWeaponInfo[];
    SfAddress msg = gUseMsgs[type * 4];
    uint8_t *target;
    int32_t link;
    int32_t n;
    if (type == 41) {
        link = ((SfInfo *)gameObjectsInfo_far[0])[info_index].link;
        if (link != -1) {
            if (((SfInfo *)gameObjectsInfo_far[0])[info_index].kind == 0x55)
                msg = gUseMsgs[39 * 4];
            else {
                target = (uint8_t *)gGobjArray_far[0][link];
                if (target != 0 && target[0x26] == 0xC)
                    msg = gStringTable[14];
            }
        }
    } else if (type == 22) {
        if ((n = gWeaponInfo[0x325]) >= 2)
            msg = gUseMsgs[23 * 4];
    } else if (type == 24) {
        if ((n = gWeaponInfo[0x349]) >= 2)
            msg = gUseMsgs[25 * 4];
    }
    return msg;
}

/* SF3 unit: string_take_object_msg | StringTakeObjectMsg */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/string_messages.c, SF2 retail 0x800A9C30); names from the SF2 SYPHON.MAP. */

void StringTakeObjectMsg(uint32_t unused, SfAddress *out, int32_t count, int32_t type, int32_t index)
{
    extern SfAddress gUseMsgs[][4];
    if ((type != 0x16 && type != 0x18) || count == 1) {
        *out = gUseMsgs[type][index];
    } else if (type == 0x16) {
        *out = gUseMsgs[23][index];
    } else {
        *out = gUseMsgs[25][index];
    }
}

/* SF3 unit: string_objective_msg | StringObjectiveMsg */
#include "sf3/recovered.h"

/* gStringTable is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress gStringTable[];

void StringObjectiveMsg(SfAddress *message, uint32_t unused, uint8_t complete, uint8_t primary)
{
    if (complete) {
        if (primary) {
            *message = gStringTable[5];
        } else {
            *message = gStringTable[6];
        }
    } else {
        *message = gStringTable[7];
    }
}

/* SF3 unit: string_mission_failed_msg | StringMissionFailedMsg */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/string_messages.c, SF2 retail 0x800A9CEC); names from the SF2 SYPHON.MAP. */

void StringMissionFailedMsg(void)
{
    extern SfAddress gStringTable[];
    extern void LevelMissionStatusMsg(SfAddress string);
    LevelMissionStatusMsg(gStringTable[8]);
}

/* SF3 unit: string_interact_objects_remaining | StringInteractObjectsRemaining */
#include "sf3/recovered.h"

/* StringInteractObjectsRemaining: SYPHON.MAP name (SF2 counterpart by position, size 264 and references sprintf, mStringSubObjectiveInfo, TextIsStringShowing, TextRemoveString, InterfaceMessage). */

void StringInteractObjectsRemaining(char *buffer, char *plural, char *singular, int32_t count)
{
    typedef struct SfSubObjectiveInfo {
        int32_t text;
        char *key;
    } SfSubObjectiveInfo;
    extern SfSubObjectiveInfo mStringSubObjectiveInfo[2];
    extern int sprintf(char *buffer, const char *format, ...);
    extern int32_t TextIsStringShowing(int32_t text);
    extern void TextRemoveString(int32_t text);
    extern int32_t InterfaceMessage(char *iface, char *text, int32_t width);
    int32_t i;
    int32_t slot = 2;

    sprintf(buffer, count < 2 ? singular : plural, count);
    for (i = 0; i < 2; i++) {
        if (!TextIsStringShowing(mStringSubObjectiveInfo[i].text))
            slot = i;
        else if (mStringSubObjectiveInfo[i].key == plural)
            TextRemoveString(mStringSubObjectiveInfo[i].text);
    }
    if (slot != 2) {
        mStringSubObjectiveInfo[slot].key = plural;
        mStringSubObjectiveInfo[slot].text = InterfaceMessage(0, buffer, 0);
    }
}

/* SF3 unit: string_objects_remaining | StringObjectiveObjectsRemaining */
#include "sf3/recovered.h"

int sprintf(char *buffer, const char *format, ...);

void StringObjectiveObjectsRemaining(char *buffer, const char *format, const char *plural,
                                     const char *single, int32_t done, int32_t total)
{
    int32_t remaining = total;

    if (done != total) {
        remaining = total - done;
    }
    if (remaining != total) {
        format = remaining >= 2 ? plural : single;
    }
    sprintf(buffer, format, remaining);
}


/* SF3 unit: string_init_messages | StringInitMessages */
#include "sf3/recovered.h"

/* mStringSubObjectiveInfo is the SF2 prototype SYPHON.MAP counterpart name. */
typedef struct SfSubObjectiveInfoView {
    int32_t message_00;
    int32_t time_04;
} SfSubObjectiveInfoView;

extern SfSubObjectiveInfoView mStringSubObjectiveInfo[];

void StringInitMessages(void)
{
    int32_t i;

    for (i = 0; i < 2; i++) {
        mStringSubObjectiveInfo[i].message_00 = -1;
        mStringSubObjectiveInfo[i].time_04 = 0;
    }
}

/* SF3 unit: string_contact_mei_xing_msg | StringContactMeiXingMsg */
#include "sf3/recovered.h"

/* StringContactMeiXingMsg: name and globals from the SF2 SYPHON.MAP counterpart (same size 184, after StringInitMessages). The button lookup is an inline helper taking the action (1); its parameter copy is what puts 'li a1,1' before 'i = 0'. Compiled with gcc-2.7.2-psx. */
extern char *gButtonStrings[];
extern int32_t gJoyMap[];

static inline char *iStringGetButtonForAction(int32_t action)
{
    uint32_t i;
    for (i = 0; i < 9; i++) {
        if (gJoyMap[i] == action)
            return gButtonStrings[i];
    }
    return 0;
}
int32_t StringContactMeiXingMsg(void)
{
    extern char *gButtonStrings[];
    extern int32_t gJoyMap[];
    extern char mContactLianXingMsg[];
    extern char *gStringTable[];
    extern int32_t gContactLianXingMsgH;
    extern int32_t InterfaceMessage(uint32_t a, char *message, uint32_t c);
    extern void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(void);
    extern void SysExeTickQueueTimer(void (*callback)(void), uint32_t ticks, uint32_t argument);
    extern void TextStringMakeNoise(int32_t ticket, uint32_t noise);
    char *button = iStringGetButtonForAction(1);
    sprintf(mContactLianXingMsg, (char *)gStringTable[27], button);
    gContactLianXingMsgH = InterfaceMessage(0, mContactLianXingMsg, 100);
    SysExeTickQueueTimer(LevelRemoveContactMeiXingMsgForAddingObjectiveMsg, 99, 0xE0C00000);
    TextStringMakeNoise(gContactLianXingMsgH, 1);
    return gContactLianXingMsgH;
}



/* SF3 unit: string_replace_contact | StringReplaceContactMeiXingMsg */
#include "sf3/recovered.h"

/* gContactLianXingMsgH is the SF2 prototype SYPHON.MAP counterpart name. */
extern uint32_t gContactLianXingMsgH;

uint32_t TextIsStringShowing(uint32_t id);
void TextRemoveString(uint32_t id);
uint32_t InterfaceMessage(uint32_t mode, SfAddress message, uint32_t flags);
void TextStringMakeNoise(uint32_t id, uint8_t noise);

void StringReplaceContactMeiXingMsg(SfAddress message)
{
    if (TextIsStringShowing(gContactLianXingMsgH)) {
        TextRemoveString(gContactLianXingMsgH);
    }
    if (message != 0) {
        TextStringMakeNoise(InterfaceMessage(0, message, 0), 1);
    }
    gContactLianXingMsgH = (uint32_t)-1;
}

/* SF3 unit: subtitle_request | SubtitleRequest */
#include "sf3/recovered.h"

/* ssSubtitleXAPlaying, ssSubtitleText, ssSubtitleFrames and ssThisXA are SF2
 * prototype SYPHON.MAP counterpart names; ssSubtitleBuffer is a guess. The\r
 * function name SubtitleRequest is a guess (SF3-only routine). */
extern int32_t ssSubtitleXAPlaying;
extern char *ssSubtitleText;
extern uint32_t ssSubtitleFrames;
extern uint32_t ssThisXA;
extern uint32_t ssThisXATime;
extern uint32_t ssExecuteTime;
extern char ssSubtitleBuffer[];

void iSubtitle(char *text, uint32_t frames);
char *strcpy(char *dest, const char *src);
void SubtitleRequest(char *text, uint32_t frames, uint8_t withXA)
{
    if (withXA) {
        if (ssThisXATime != ssExecuteTime - 1) {
            return;
        }
        if (ssSubtitleXAPlaying != ssThisXA) {
            goto queue;
        }
    } else {
        ssSubtitleXAPlaying = -2;
    }
    strcpy(ssSubtitleBuffer, text);
    iSubtitle(ssSubtitleBuffer, frames);
    return;
queue:
    ssSubtitleText = text;
    ssSubtitleFrames = frames;
}

/* SF3 unit: script_event_subtitle | iScriptEventSubtitle */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_subtitle.c, SF2 retail 0x800B3644); global names from the SF2 SYPHON.MAP.
 * SubtitleRemove is the 92-byte subtitle-stop helper that retail split out of SYPHON.MAP iScriptEvent
 * (the 540-byte event runner at 0x800B6894, which calls it for event 5 on the level script). */

void SubtitleRemove(int32_t id)
{
    extern int32_t ssSubtitleXAPlaying;
    extern void Subtitle(char *text);
    if (id == ssSubtitleXAPlaying) {
        ssSubtitleXAPlaying = -1;
        EGSDisplayQueueInterrupt((SfAddress)Subtitle, 0, 0x7FFFFFFF);
        TextRemoveWindowNow(TextAddWindow(-100, 42, 200, 32));
    }
}

