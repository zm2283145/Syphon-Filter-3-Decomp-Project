/* SF3 retail TITLE2.OVL +0x7590. Recovered from the TITLE counterpart.
 * iTitleSetupYesNo is a descriptive reconstruction name. */
#include <stdint.h>

typedef uint32_t SfAddress;

typedef struct TitleRow { int32_t kind; int32_t unknown4; SfAddress *sprite; } TitleRow;
typedef struct TitleModeEntry { int32_t count; TitleRow *rows; uint8_t unknown8[24]; } TitleModeEntry;
extern int32_t mTitleMode;
extern TitleModeEntry mModes[];
extern int32_t mCurItem;
extern uint8_t *mData;
extern void InterfaceSetMode(int32_t a, int32_t b);
extern SfAddress TextAddWindow(int32_t x, int32_t y, int32_t w, int32_t h);
extern void TextSetWindowColor(SfAddress window, int32_t a, int32_t b, int32_t c);
extern void TextSetWindowJustification(SfAddress window, int32_t a);
extern void TextSetStringIntensity(SfAddress sprite, int32_t r, int32_t g, int32_t b);

void iTitleSetupYesNo(void)
{
    TitleModeEntry *mode = &mModes[mTitleMode];
    TitleRow *row = mode->rows;
    SfAddress window;
    int32_t i;

    InterfaceSetMode(0, 10);
    window = TextAddWindow(-114, -38, 220, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(SfAddress *)(mData + 0x8004) = window;
    TextSetStringIntensity(*row->sprite, 180, 180, 240);
    if (mode->count >= 2) {
        row++;
        if (row->kind == 1) {
            for (i = 0; i < 2; i++) {
                if (i == mCurItem)
                    TextSetStringIntensity(row->sprite[i], 180, 180, 240);
                else
                    TextSetStringIntensity(row->sprite[i], 110, 130, 200);
            }
        }
    }
}
