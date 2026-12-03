#include "sf3/recovered.h"

// SYM mData=0x8015E5F0
// SYM titleLetters_80158DE0=0x80158DE0
// SYM titleLetterSprites_801573A8=0x801573A8
// SYM TitleCallee_800AAC9C=0x800AAC9C
typedef struct TitleLetter { uint8_t unknown0; uint8_t ch; uint8_t unknown2[2]; } TitleLetter;
extern uint8_t *mData;
extern TitleLetter titleLetters_80158DE0[];
extern SfAddress *titleLetterSprites_801573A8;
extern SfAddress TitleCallee_800AAC9C(SfAddress sprite, TitleLetter *letter);

void iTitleSetupNameLetters(void)
{
    int32_t i;
    for (i = 0; i < 8; i++) {
        uint8_t ch = mData[i + 0x9A44];
        if (!ch)
            break;
        if (ch == ' ')
            titleLetters_80158DE0[i].ch = '_';
        else
            titleLetters_80158DE0[i].ch = ch;
        titleLetterSprites_801573A8[i] = TitleCallee_800AAC9C(titleLetterSprites_801573A8[i], &titleLetters_80158DE0[i]);
    }
}
