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

