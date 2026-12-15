/* SF3 unit: text_run_window_background | iRunWindowBackground */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/text_window_background.c, SF2 retail 0x800A7968); names from the SF2 SYPHON.MAP. */

void iRunWindowBackground(uint8_t *window)
{
    extern int16_t *iTextWindowRect(uint8_t *window);
    int16_t *rect = iTextWindowRect(window);
    uint8_t *poly = *(uint8_t **)(window + 16);
    *(uint32_t *)(poly + 16) = (uint16_t)rect[0] | (rect[1] << 16);
    *(uint32_t *)(poly + 20) = ((rect[0] + rect[2]) & 0xFFFF) | (rect[1] << 16);
    *(uint32_t *)(poly + 24) = (uint16_t)rect[0] | ((rect[1] + rect[3]) << 16);
    *(uint32_t *)(poly + 28) = ((rect[0] + rect[2]) & 0xFFFF) | ((rect[1] + rect[3]) << 16);
    if (*(SfAddress *)poly == 0) {
        EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, poly);
    }
    *(uint32_t *)(poly + 12) = (((window[6] >> 2) << 16) + ((window[5] >> 2) << 8) + (window[4] >> 2)) | 0x28000000;
    poly[15] |= 2;
}

/* SF3 unit: text_update | TextUpdate */
#include "sf3/recovered.h"

/* TextUpdate: SYPHON.MAP name by position (after iRunWindowBackground) with the SF2 references; re-arms itself through EGSDisplayQueueInterrupt (as iMaybeTextUpdate does). mLastTextTick is an authored name. */

/* TextUpdate: SYPHON.MAP name by position (after iRunWindowBackground) with the same SF2 references (gSystemTick,
 * mWindowList, iTextUpdateWindow, SysIsPaused); SF3 schedules itself through EGSDisplayQueueInterrupt instead of the
 * SF2 timer. mLastTextTick (gp 0x80122008) is an authored name. Runs the window updates once per tick and re-arms
 * itself for the earliest tick any window needs. */
extern uint32_t mLastTextTick;
extern uint32_t iTextUpdateWindow(SfTextWindowView *window);

void TextUpdate(void)
{
    uint32_t next = (uint32_t)-1;
    uint32_t tick = gSystemTick[0];
    SfTextWindowView *window;
    uint32_t t;
    uint8_t i;

    if (tick != 0 && mLastTextTick == tick) {
        return;
    }
    mLastTextTick = tick;
    window = mWindowList;
    for (i = 0; i < 8; i++, window++) {
        if (*(uint32_t *)window != 0) {
            t = iTextUpdateWindow(window);
            if (t < next) {
                next = t;
            }
        }
    }
    t = iTextUpdateWindow(0);
    if (t < next) {
        next = t;
    }
    if (!(uint8_t)SysIsPaused()) {
        if (next == 0) {
            SysPostMessage(29, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
            mNextUpdate = gSystemTick[0] + 1;
        } else if (next != mNextUpdate) {
            if (next != (uint32_t)-1) {
                EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)TextUpdate, next - gSystemTick[0] + 1, 0);
            }
            mNextUpdate = next;
        }
    } else {
        mNextUpdate++;
    }
}
/* SF3 unit: text_set_string_intensity | TextSetStringIntensity */
#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id);

void TextSetStringIntensity(uint32_t id, uint8_t red, uint8_t green, uint8_t blue)
{
    SfTextStringView *string = iGetString(id);

    if (string != NULL) {
        string->unknown_10[0] = red;
        string->unknown_10[1] = green;
        string->unknown_10[2] = blue;
        iMaybeTextUpdate();
    }
}

/* SF3 unit: text_replace_string | TextReplaceString */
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

/* SF3 unit: text_animate_string_off | iTextAnimateStringOff */
#include "sf3/recovered.h"

/* Adapted from the SF2 project's MIT-licensed matching C. */
void iTextAnimateStringOff(uint8_t *node)
{
    register uint8_t *cursor __asm__("$7") = node;
    while (cursor) {
        int32_t count = *(uint16_t *)(cursor + 0x0c);
        register uint8_t *data __asm__("$3") =
            (uint8_t *)(uintptr_t)*(SfAddress *)cursor;
        if (count > 0) {
            register uint8_t *sprite __asm__("$5") = data + 6;
            do {
                --count;
                sprite[-2] -= sprite[-2] >> 2;
                sprite[-1] -= sprite[-1] >> 2;
                sprite[0] -= sprite[0] >> 2;
                sprite += 16;
            } while (count > 0);
        }
        cursor = (uint8_t *)(uintptr_t)*(SfAddress *)(cursor + 0x18);
    }
}

/* SF3 unit: text_animate_string_on | iTextAnimateStringOn */
#include "sf3/recovered.h"

/* iTextAnimateStringOn (SYPHON.MAP name, SF2 byte-match counterpart; SF3 gSystemTick 0x801223B8, gSystemState 0x80121B88, mTextLastSoundTick 0x8012200C authored name) */

extern int32_t gSystemState[];

/* iTextAnimateStringOn (SYPHON.MAP; gSystemTick, gSystemState, SysPlaySong). Reveals a text string: the number of
 * characters shown grows with (gSystemTick - start) * speed / 4096; while characters are still appearing a typing
 * sound plays once per tick (flag 4, or system state 4; song 3 in state 7, else 4). The next speed>>12 characters
 * are lit white and every shown character fades a quarter of the way to the string colour (one step when the
 * difference is under 4). Returns 0 once the whole string is shown and the last character has reached the colour.
 * Field names and mTextLastSoundTick (sdata 0x8011F2DC, no map symbol) are authored. */

int32_t iTextAnimateStringOn(uint8_t *text)
{
    typedef struct {
        uint8_t pad_00[4];
        uint8_t r, g, b;
        uint8_t pad_07[9];
    } OnSprite;
    typedef struct {
        OnSprite *sprites;
        uint32_t start;
        uint8_t pad_08[4];
        uint16_t count;
        uint8_t pad_0e[2];
        uint8_t r, g, b;
        uint8_t pad_13;
        uint8_t flags;
        uint8_t pad_15;
        uint16_t speed;
    } OnString;
    extern int32_t mTextLastSoundTick;
    extern uint32_t sTick __asm__("gSystemTick");
    extern void SysPlaySong(int32_t song, int32_t index, int32_t vol, int32_t pan);
    OnString *s = (OnString *)text;
    OnSprite *sp;
    int32_t elapsed;
    int32_t shown;
    int32_t i;
    int32_t extra;

    elapsed = sTick;
    elapsed -= s->start;
    elapsed *= s->speed;
    elapsed /= 4096;
    if (elapsed > s->count) {
        shown = s->count;
    } else {
        if (s->count != 0 && sTick != mTextLastSoundTick && ((s->flags & 4) || gSystemState[0] == 4)) {
            mTextLastSoundTick = sTick;
            if (gSystemState[0] == 7)
                SysPlaySong(5, 3, 0, 0);
            else
                SysPlaySong(5, 4, 0, 0);
        }
        shown = elapsed;
    }
    extra = s->speed >> 12;
    if (shown + extra >= 0 && shown < s->count) {
        int32_t n = extra;
        for (i = 0; i < n; i++) {
            if (shown + i >= s->count) break;
            if (shown + i >= 0) {
                sp = &s->sprites[shown + i];
                sp->r = 255;
                sp->g = 255;
                sp->b = 255;
            }
        }
    }
    sp = s->sprites;
    for (i = 0; i < shown; i++, sp++) {
        uint8_t dr = (s->r - sp->r) / 4;
        uint8_t dg = (s->g - sp->g) / 4;
        uint8_t db = (s->b - sp->b) / 4;
        if (dr)
            sp->r += dr;
        else if (sp->r < s->r)
            sp->r++;
        else if (sp->r > s->r)
            sp->r--;
        if (dg)
            sp->g += dg;
        else if (sp->g < s->g)
            sp->g++;
        else if (sp->g > s->g)
            sp->g--;
        if (db)
            sp->b += db;
        else if (sp->b < s->b)
            sp->b++;
        else if (sp->b > s->b)
            sp->b--;
    }
    sp--;
    if (!(shown == s->count && sp->r == s->r && sp->b == s->g && sp->g == s->b)) return 1;
    return 0;
}
/* SF3 unit: sf3_fade_step_colors | sf_func_800AB3CC */
#include "sf3/main_names.h"
/* SF3 MAIN 0x800AB3CC (312 bytes). Steps each entry's RGB toward the fade target: one eighth of the
 * remaining difference per call, or one unit once the difference is below 8. */
#include <stdint.h>

#include "text_glyph.inc"

typedef struct {
    SfTextGlyph16 *glyphs;
    uint8_t unknown04[8];
    uint16_t count;
    uint8_t unknown0E[2];
    uint8_t targetRed, targetGreen, targetBlue;
} FadeState;

void iTextAnimateStringColor(FadeState *fade)
{
    int32_t i;
    SfTextGlyph16 *glyph;
    int32_t dr, dg, db;

    for (i = 0, glyph = fade->glyphs; i < fade->count; i++, glyph++) {
        dr = fade->targetRed;
        dr -= glyph->red_04;
        dr /= 8;
        dg = fade->targetGreen;
        dg -= glyph->green_05;
        dg /= 8;
        db = fade->targetBlue;
        db -= glyph->blue_06;
        db /= 8;
        if (dr != 0) glyph->red_04 += dr;
        else if (glyph->red_04 < fade->targetRed) glyph->red_04++;
        else if (glyph->red_04 > fade->targetRed) glyph->red_04--;
        if (dg != 0) glyph->green_05 += dg;
        else if (glyph->green_05 < fade->targetGreen) glyph->green_05++;
        else if (glyph->green_05 > fade->targetGreen) glyph->green_05--;
        if (db != 0) glyph->blue_06 += db;
        else if (glyph->blue_06 < fade->targetBlue) glyph->blue_06++;
        else if (glyph->blue_06 > fade->targetBlue) glyph->blue_06--;
    }
}

/* SF3 unit: text_delete_string | iTextDeleteString */
#include "sf3/recovered.h"

#include "text_glyph.inc"
void iTextDeleteString(SfTextStringView *string)
{
    int32_t count;
    SfTextStringView *next;
    SfTextGlyph16 *glyph;

    if (string != NULL) {
        count = string->count;
        next = (SfTextStringView *)(uintptr_t)string->next;
        glyph = (SfTextGlyph16 *)(uintptr_t)string->glyphs;
        if (next != NULL) {
            iTextDeleteString(next);
        }
        for (; count > 0; count--) {
            glyph->blue_06 = 0;
            glyph->green_05 = 0;
            glyph->red_04 = 0;
            EGSDisplayDeleteChar((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)glyph++);
        }
        string->glyphs = 0;
        string->flags = 0;
        string->next = 0;
        string->count = 0;
        string->deadline_08 = 0;
    }
}

/* SF3 unit: text_get_char_uv_coords | iTextGetCharUVCoords */
#include "sf3/recovered.h"

/* iTextGetCharUVCoords: name from the SF2 prototype SYPHON.MAP (SF2 0x800A3718, followed by iTextConvertCharToSprite as in SF3); large-font glyph lookup by character switch (jump table at 0x8010DA98). Glyph table names from the same MAP. */

/* iTextGetCharUVCoords: name from the SF2 prototype SYPHON.MAP (SF2 0x800A3718, followed by
   iTextConvertCharToSprite as here). Returns the 3-byte (u, v, width) font cell for a large-font
   character, or 0 when the font has no glyph for it. Table and glyph names from the same MAP. */

extern uint8_t mCapitalLetterCoords[][3];
extern uint8_t mLowerLetterCoords[][3];
extern uint8_t mNumberCoords[][3];
extern uint8_t mColonCoords[4];
extern uint8_t mSlashCoords[4];
extern uint8_t mPeriodCoords[4];
extern uint8_t mQuestionCoords[4];
extern uint8_t mExclamationCoords[4];
extern uint8_t mSingleQuoteCoords[4];
extern uint8_t mQuoteCoords[4];
extern uint8_t mCommaCoords[4];
extern uint8_t mDashCoords[4];
extern uint8_t mLParenCoords[4];
extern uint8_t mRParenCoords[4];
extern uint8_t mSemicolonCoords[4];
extern uint8_t mDegreeCoords[4];
extern uint8_t mUnderscoreCoords[4];

uint8_t *iTextGetCharUVCoords(uint8_t c)
{
    switch (c) {
    case 'a': case 'b': case 'c': case 'd': case 'e': case 'f': case 'g': case 'h': case 'i':
    case 'j': case 'k': case 'l': case 'm': case 'n': case 'o': case 'p': case 'q': case 'r':
    case 's': case 't': case 'u': case 'v': case 'w': case 'x': case 'y': case 'z':
        return mLowerLetterCoords[c - 'a'];
    case 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G': case 'H': case 'I':
    case 'J': case 'K': case 'L': case 'M': case 'N': case 'O': case 'P': case 'Q': case 'R':
    case 'S': case 'T': case 'U': case 'V': case 'W': case 'X': case 'Y': case 'Z':
        return mCapitalLetterCoords[c - 'A'];
    case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8':
    case '9':
        return mNumberCoords[c - '0'];
    case ':':
        return mColonCoords;
    case '?':
        return mQuestionCoords;
    case '!':
        return mExclamationCoords;
    case '.':
        return mPeriodCoords;
    case '/':
        return mSlashCoords;
    case ',':
        return mCommaCoords;
    case '\'':
        return mSingleQuoteCoords;
    case '"':
        return mQuoteCoords;
    case '-':
        return mDashCoords;
    case '(':
        return mLParenCoords;
    case ')':
        return mRParenCoords;
    case ';':
        return mSemicolonCoords;
    case 176:
        return mDegreeCoords;
    case '_':
        return mUnderscoreCoords;
    }
    return 0;
}
/* SF3 unit: text_convert_char_to_sprite | iTextConvertCharToSprite */
#include "sf3/recovered.h"

uint8_t iTextConvertCharToSprite(int32_t characterCode, void *glyph, int32_t miniMode)
{
    extern uint8_t *iTextGetCharUVCoords(uint8_t c);
    extern const uint8_t mMiniLetterCoords[][3];
    extern const uint8_t mMiniNumberCoords[][3];
    extern const uint8_t mMiniColonCoords[4], mMiniPeriodCoords[4];
    extern const uint8_t mMiniQuestionCoords[4], mMiniExclamationCoords[4];
    extern const uint8_t mMiniSingleQuoteCoords[4], mMiniQuoteCoords[4];
    extern const uint8_t mMiniCommaCoords[4], mMiniDashCoords[4], mMiniUnderscoreCoords[4];
    uint8_t c = characterCode;
    uint8_t *sprite = glyph;
    uint8_t mini = miniMode;
    register const uint8_t *coords __asm__("$5");
    int32_t height;

    if (mini) {
        /* Keep the scaled character and biased table address separate in the case code. */
#define MINI_CELL(table, first) ({ \
    register uint32_t character __asm__("$2") = c; \
    register uint32_t offset __asm__("$3"); \
    register uintptr_t base __asm__("$2"); \
    __asm__("" : "=r"(character) : "0"(character)); \
    offset = character * sizeof((table)[0]); \
    __asm__("" : "=r"(offset) : "0"(offset)); \
    base = (uintptr_t)(table) - (first) * sizeof((table)[0]); \
    __asm__("" : "=r"(base) : "0"(base)); \
    (const uint8_t *)(offset + base); \
})
        switch (c) {
        case 'a' ... 'z': coords = MINI_CELL(mMiniLetterCoords, 'a'); break;
        case 'A' ... 'Z': coords = MINI_CELL(mMiniLetterCoords, 'A'); break;
        case '0' ... '9': coords = MINI_CELL(mMiniNumberCoords, '0'); break;
        case ':': coords = mMiniColonCoords; break;
        case '?': coords = mMiniQuestionCoords; break;
        case '!': coords = mMiniExclamationCoords; break;
        case '.': coords = mMiniPeriodCoords; break;
        case ',': coords = mMiniCommaCoords; break;
        case '\'': coords = mMiniSingleQuoteCoords; break;
        case '"': coords = mMiniQuoteCoords; break;
        case '-': coords = mMiniDashCoords; break;
        case '_': coords = mMiniUnderscoreCoords; break;
        default: coords = 0; break;
        }
#undef MINI_CELL
        height = 6;
    } else {
        coords = iTextGetCharUVCoords(c);
        height = 8;
    }

    __asm__("" : "=r"(coords) : "0"(coords));
    sprite[15] = height;
    if (coords) {
        const volatile uint8_t *cell = coords;
        register uint8_t u __asm__("$3") = cell[0];
        register uint8_t v __asm__("$4") = cell[1];
        register uint8_t width __asm__("$2") = cell[2];
        register uint32_t spacing __asm__("$3");

        /* The retail spacing calculation widens the width separately from the byte store. */
        __asm__("" : "=r"(u), "=r"(v), "=r"(width) : "0"(u), "1"(v), "2"(width));
        sprite[12] = u;
        __asm__("" : "=r"(spacing) : "0"((uint32_t)width) : "memory");
        sprite[14] = width;
        sprite[13] = v;
        if (mini)
            return spacing + 1;
        return spacing + 2;
    }
    __asm__ volatile("" : : : "$5");
    sprite[14] = 0;
    return 0;
}

/* SF3 unit: text_get_button | iTextGetButton */
#include "sf3/recovered.h"

/* iTextGetButton: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x800A8C24); symbols relocated to SF3 addresses. */

int iTextGetButton(uint8_t *token, void *sprite_)
{
    typedef struct SfTextCharSprite {
        uint8_t pad[12];
        uint8_t u;
        uint8_t v;
        uint8_t w;
        uint8_t h;
    } SfTextCharSprite;
    extern uint8_t mButtonCoords[][3];
    extern uint8_t mPercentCoords[4];
    extern uint8_t mButtonDCoords[4];
    extern uint8_t mButtonUCoords[4];
    extern uint8_t mButtonRLCoords[4];
#define sprite ((SfTextCharSprite *)sprite_)
    uint8_t *uv = 0;

    switch (token[0]) {
    case 'd':
        uv = mButtonDCoords;
        break;
    case 'u':
        uv = mButtonUCoords;
        break;
    case 'c':
    case 'o':
        uv = mButtonCoords[5];
        break;
    case 's':
        switch (token[1]) {
        case 'q':
            uv = mButtonCoords[7];
            break;
        case 'e':
            uv = mButtonCoords[8];
            break;
        case 't':
            uv = mButtonCoords[11];
            break;
        }
        break;
    case 'x':
        uv = mButtonCoords[6];
        break;
    case 't':
        uv = mButtonCoords[4];
        break;
    case 'l':
        switch (token[1]) {
        case '1':
            uv = mButtonCoords[2];
            break;
        case '2':
            uv = mButtonCoords[0];
            break;
        }
        break;
    case 'r':
        switch (token[1]) {
        case '1':
            uv = mButtonCoords[3];
            break;
        case '2':
            uv = mButtonCoords[1];
            break;
        case 'l':
            uv = mButtonRLCoords;
            break;
        }
        break;
    case '%':
        uv = mPercentCoords;
        break;
    }
    if (uv) {
        uint8_t w = uv[2];
        uint8_t u = uv[0];
        uint8_t v = uv[1];
        sprite->h = 8;
        sprite->w = w;
        sprite->u = u;
        sprite->v = v;
        return w + 2;
    }
    return 0;
#undef sprite
}

