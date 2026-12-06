/* SF3 retail BIN/TITLE2.OVL +0x1C0C..+0x1F7C: Title2Function_01C0C (880 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* Title2Function_01C0C (offset placeholder; TITLE2 copy of TitleFunction_00D10): title query windows for title modes 4/7, 8, 13 and 15. Renamed labels: D_80150B60->D_80150E48. */
/* Title2Function_01C0C: Title query windows: removes the two title query windows, then for title modes 4/7, 8 and 13 creates the matching window set (colour, justification) from the rectangle table and adds the prompt strings. */
void Title2Function_01C0C(void)
{
    struct Rect { int32_t x; int32_t y; int32_t w; int32_t h; };
    extern uint8_t *mData;
    extern uint32_t mTitleMode;
    extern struct Rect D_80150E48[];
    extern char *D_8015E730;
    extern char *D_8015E728;
    extern char *D_8015E724;

    extern int32_t TextAddString(int32_t window, char *text, int32_t a, int32_t b);
    int32_t i;
    int32_t *rect;
    int32_t w1;
    int32_t w2;
    int32_t w4;
    int32_t w5;

    for (i = 0; i < 2; i++) {
        if (*(int32_t *)(mData + 0x9a90 + i * 4) != -1) {
            TextRemoveWindowNow(*(int32_t *)(mData + 0x9a90 + i * 4));
            *(int32_t *)(mData + 0x9a90 + i * 4) = -1;
        }
    }
    switch (mTitleMode) {
    case 4:
    case 7:
        w1 = TextAddWindow(D_80150E48[0].x, D_80150E48[0].y, D_80150E48[0].w, D_80150E48[0].h);
        TextSetWindowColor(w1, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w1, 1);
        *(int32_t *)(mData + 0x9a90) = w1;
        TextAddString(w1, D_8015E730, -1, 0);
        TextAddString(*(int32_t *)(mData + 0x9a90), D_8015E728, -1, 0);
        break;
    case 8:
        rect = &D_80150E48[1].x;
        w2 = TextAddWindow(rect[0], rect[1], rect[2], rect[3]);
        TextSetWindowColor(w2, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w2, 1);
        *(int32_t *)(mData + 0x9a90) = w2;
        TextAddString(w2, D_8015E730, -1, 0);
        rect += 4;
        w4 = TextAddWindow(rect[0], rect[1], rect[2], rect[3]);
        TextSetWindowColor(w4, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w4, -1);
        *(int32_t *)(mData + 0x9a94) = w4;
        TextAddString(w4, D_8015E724, -1, 0);
        TextAddString(*(int32_t *)(mData + 0x9a94), D_8015E728, -1, 0);
        break;
    case 13:
        w5 = TextAddWindow(D_80150E48[3].x, D_80150E48[3].y, D_80150E48[3].w, D_80150E48[3].h);
        TextSetWindowColor(w5, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w5, -1);
        *(int32_t *)(mData + 0x9a90) = w5;
        TextAddString(w5, D_8015E728, -1, 0);
        break;
    case 15:
        w1 = TextAddWindow(-178, -103, 68, 50);
        TextSetWindowColor(w1, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w1, 1);
        *(int32_t *)(mData + 0x9a90) = w1;
        TextAddString(w1, D_8015E730, -1, 0);
        w4 = TextAddWindow(100, 77, 84, 20);
        TextSetWindowColor(w4, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w4, -1);
        *(int32_t *)(mData + 0x9a94) = w4;
        TextAddString(w4, D_8015E724, -1, 0);
        TextAddString(*(int32_t *)(mData + 0x9a94), D_8015E728, -1, 0);
        break;
    }
}
