#include "sf3/recovered.h"

/* TextReplaceString 0x800AAC9C (988 bytes): SF2 prototype SYPHON.MAP name. Fresh C from the SF3
 * disassembly (copilot round 9). Replaces a text slot's string and re-lays out its glyphs. Keys:
 * built with -G8; gSystemTick is declared as an array so retail's lui addressing is kept. Field names
 * are guesses. */
typedef struct {
    int32_t used;
    uint8_t r, g, b, pad07;
    int16_t x, y;
    uint8_t pad0c[3];
    uint8_t h;
} SfTrsGlyph;
typedef struct {
    SfTrsGlyph *glyphs;
    uint32_t pad04;
    uint32_t deadline;
    uint16_t count;
    int16_t anchor_x;
    uint8_t r, g, b, pad13;
    uint8_t flags;
    uint8_t sum;
} SfTrsString;
int32_t TextReplaceString(int32_t id, char *text)
{
    extern SfTrsString *sfTrsGet(int32_t id) __asm__("iGetString");
    extern int32_t sfTrsLen(char *text) __asm__("Textstrlen");
    extern SfTrsGlyph *sfTrsAlloc(int32_t count) __asm__("iTextAllocateSpriteBlock");
    extern int32_t sfTrsDel(uint32_t display, SfTrsGlyph *glyph) __asm__("EGSDisplayDeleteChar");
    extern int32_t sfTrsAdd(uint32_t display, SfTrsGlyph *glyph) __asm__("EGSDisplayAddChar");
    extern int32_t strlen(const char *s);
    extern int32_t sfTrsButton(char *token, SfTrsGlyph *glyph) __asm__("iTextGetButton");
    extern uint8_t func_800AB6CC(int32_t c, SfTrsGlyph *glyph, int32_t mode);
    extern void sfTrsPlace(SfTrsString *s) __asm__("iPlaceString");
    extern uint32_t sfTrsTick[] __asm__("gSystemTick");
    extern uint32_t sfTrsCamera __asm__("gTextCamera");
    SfTrsString *s;
    SfTrsGlyph *g;
    int32_t count;
    int32_t x0;
    int32_t sum;
    int32_t c;
    int32_t x;
    int32_t y;
    int32_t n;
    int32_t i;

    s = sfTrsGet(id);
    count = 0;
    sum = 0;
    if (s == 0 || s->deadline <= sfTrsTick[0] || (g = s->glyphs) == 0)
        return -1;
    x0 = x = g->x;
    y = g->y;
    n = sfTrsLen(text);
    if (s->count < n) {
        for (g = &s->glyphs[s->count]; g < &s->glyphs[n]; g++) {
            if (g->used != 0) {
                g = s->glyphs;
                s->glyphs = sfTrsAlloc(n);
                for (i = 0; i < s->count; i++) {
                    s->glyphs[i].r = g[i].r;
                    s->glyphs[i].g = g[i].g;
                    s->glyphs[i].b = g[i].b;
                    sfTrsDel(sfTrsCamera, &g[i]);
                    sfTrsAdd(sfTrsCamera, &s->glyphs[i]);
                }
                break;
            }
        }
    }
    g = s->glyphs;
    n = strlen(text);
    for (i = 0; i < n; i++) {
        sum += text[i];
        switch (text[i]) {
        case ' ':
            x += 4;
            break;
        case '\t':
            x += 25;
            break;
        case '\n':
            x = x0;
            y += g->h;
            break;
        case '\r':
            break;
        default:
            c = text[i];
            g->x = x;
            g->y = y;
            if (c == '%') {
                i++;
                x += sfTrsButton(&text[i], g);
                if (text[i] == 'l' || text[i] == 'r' || text[i] == 's') {
                        i++;
                }
            } else {
                x += func_800AB6CC(c, g, s->flags >> 7);
            }
            count++;
            g++;
            break;
        }
    }
    while (count < s->count) {
        sfTrsDel(sfTrsCamera, g);
        g++;
        s->count--;
    }
    while (s->count < count) {
        g = &s->glyphs[s->count];
        if (g->used == 0)
            sfTrsAdd(sfTrsCamera, g);
        if (s->count != 0) {
            g->r = g[-1].r;
            g->g = g[-1].g;
            g->b = g[-1].b;
        } else {
            g->r = s->r;
            g->g = s->g;
            g->b = s->b;
        }
        s->count++;
    }
    sfTrsPlace(s);
    s->sum = sum;
    return ((uint8_t)sum << 8) | (id & 0xFF);
}
