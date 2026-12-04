/* SF3 retail TITLE2.OVL +0x4FDC. Recovered from the TITLE counterpart.
 * iTitleWrapItem is a descriptive reconstruction name. */
#include <stdint.h>

typedef uint32_t SfAddress;

typedef struct TitleRow { int32_t unknown0; int32_t unknown4; SfAddress *sprite; } TitleRow;
typedef struct TitleModeEntry { int32_t count; TitleRow *rows; uint8_t unknown8[24]; } TitleModeEntry;
extern int32_t mTitleMode;
extern TitleModeEntry mModes[];
extern int32_t mCurItem[];
extern void TextSetStringIntensity(SfAddress sprite, int32_t r, int32_t g, int32_t b);
extern void TitleCallee_80154E20(int32_t a, SfAddress *sprite, int32_t c);

void iTitleWrapItem(int32_t item)
{
    TitleModeEntry *mode = &mModes[mTitleMode];
    TitleRow *row;

    if (item < 0)
        item = mode->count - 1;
    else if (item >= mode->count)
        item = 0;
    row = &mode->rows[mCurItem[0]];
    TextSetStringIntensity(*row->sprite, 110, 130, 200);
    mCurItem[0] = item;
    row = &mode->rows[item];
    TextSetStringIntensity(*row->sprite, 180, 180, 240);
    TitleCallee_80154E20(0, row->sprite, 0);
}
