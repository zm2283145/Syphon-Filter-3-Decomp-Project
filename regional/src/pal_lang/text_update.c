/* SF3 unit: text_get_char_uv_coords | iTextGetCharUVCoords */
/* Localized PAL version of src/recovered/text_get_char_uv_coords.c. Address notes below refer to that source. */
#include "sf3/recovered.h"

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

/* Descriptive names for PAL glyph cells indexed by extended character codes. */
extern uint8_t palExtendedGlyphs[][3];
extern uint8_t palInvertedQuestion[4], palInvertedExclamation[4];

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
    case 0xdf ... 0xfc:
        return palExtendedGlyphs[c - 0xdf];
    case 0xc0 ... 0xdd:
        /* C0 uses the second cell of the same table. */
        return palExtendedGlyphs[c - 0xbf];
    case 0xbf:
        return palInvertedQuestion;
    case 0xa1:
        return palInvertedExclamation;
    }
    return 0;
}

/* SF3 unit: text_convert_char_to_sprite | iTextConvertCharToSprite */
/* Localized PAL version of src/recovered/text_convert_char_to_sprite.c. Address notes below refer to that source. */
#include "sf3/recovered.h"

uint8_t iTextConvertCharToSprite(int32_t characterCode, void *glyph, int32_t miniMode)
{
    extern uint8_t *iTextGetCharUVCoords(uint8_t c);
    uint8_t *sprite = glyph;
    const uint8_t *coords = iTextGetCharUVCoords(characterCode);

    sprite[15] = 8;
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
        if ((uint8_t)miniMode)
            return spacing + 1;
        return spacing + 2;
    }
    sprite[14] = 0;
    return 0;
}

