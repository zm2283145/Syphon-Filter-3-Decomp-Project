/* SF3 retail BIN/TITLE.OVL +0x4508..+0x4818: iTitleWrapItem (244 bytes) and iChangeNamer (540 bytes), linked as one 784-byte .text that is exactly the retail allocation (iTitleWrapItem's former 12-byte alignment pad is gone). */
#include "sf2/recovered.h"

// SYM mTitleMode=0x8015741C
// SYM mModes=0x80157434
// SYM mCurItem=0x80157424
// SYM TitleCallee_800AAC44=0x800AAC44
// SYM TitleCallee_801540FC=0x801540FC
typedef struct TitleRow { int32_t unknown0; int32_t unknown4; SfAddress *sprite; } TitleRow;
typedef struct TitleModeEntry { int32_t count; TitleRow *rows; uint8_t unknown8[24]; } TitleModeEntry;
extern int32_t mTitleMode;
extern TitleModeEntry mModes[];
extern int32_t mCurItem[];
extern void TitleCallee_800AAC44(SfAddress sprite, int32_t r, int32_t g, int32_t b);
extern void TitleCallee_801540FC(int32_t a, SfAddress *sprite, int32_t c);

void iTitleWrapItem(int32_t item)
{
    TitleModeEntry *mode = &mModes[mTitleMode];
    TitleRow *row;

    if (item < 0)
        item = mode->count - 1;
    else if (item >= mode->count)
        item = 0;
    row = &mode->rows[mCurItem[0]];
    TitleCallee_800AAC44(*row->sprite, 110, 130, 200);
    mCurItem[0] = item;
    row = &mode->rows[item];
    TitleCallee_800AAC44(*row->sprite, 180, 180, 240);
    TitleCallee_801540FC(0, row->sprite, 0);
}

/* iChangeNamer (SF2 twin title_052D8): namer letter change - with up/down steps the current filename letter through the 37-character set and replaces its text, otherwise wraps the item to 0..7 and makes it current; then re-places the text rectangle. Renamed labels: D_8014BFE4->mNamerLetters, D_80156B68->mNamerSprites, D_80156BE4->mCurItem. */
/* iChangeNamer: Namer letter change: reads pad 0; with the up/down buttons (bits 14/12) steps the current filename letter through the 37-character set by the requested distance (wrapping) and replaces its text, otherwise wraps the requested item to 0..7 and makes it current; then re-places the text rectangle on the current item. */
void iChangeNamer(int32_t item)
{
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bitarray[word] & mask;
    }
    struct Pad { uint8_t pad[4]; uint16_t buttons; };
    extern int32_t mCurItem[];
    extern int32_t *mNamerSprites;
    extern char mFilenameLetters[][4];
    extern char mNamerLetters[];
    extern void EGSDeviceControllerRead(struct Pad **pad, int32_t port);
    extern int32_t TextReplaceString(int32_t text, char *s);
    extern void iSetTextRect(int32_t a, int32_t *text, int32_t b);
    struct Pad *pad;
    uint32_t pressed;
    int32_t delta, i, c;

    EGSDeviceControllerRead(&pad, 0);
    pressed = pad->buttons;
    if (BitArrayTest(&pressed, 14) || BitArrayTest(&pressed, 12)) {
        delta = item - mCurItem[0];
        c = mFilenameLetters[mCurItem[0]][1];
        for (i = 0; i < 37; i++) {
            if (c == mNamerLetters[i]) {
                c = i;
                break;
            }
        }
        if (i >= 37)
            c = 37;
        c -= delta;
        while (c < 0)
            c += 37;
        while (c >= 37)
            c -= 37;
        mFilenameLetters[mCurItem[0]][1] = mNamerLetters[c];
        mNamerSprites[mCurItem[0]] = TextReplaceString(mNamerSprites[mCurItem[0]], mFilenameLetters[mCurItem[0]]);
    } else {
        while (item >= 8)
            item -= 8;
        while (item < 0)
            item += 8;
        mCurItem[0] = item;
    }
    iSetTextRect(0, mNamerSprites, mCurItem[0]);
}
