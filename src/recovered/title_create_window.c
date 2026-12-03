#include "sf3/recovered.h"

// SYM TitleCallee_800A8700=0x800A8700
// SYM TitleCallee_800A8B48=0x800A8B48
// SYM TitleCallee_800A8A40=0x800A8A40
// SYM TitleCallee_800A6E9C=0x800A6E9C
// SYM titleWindow_8011747C=0x8011747C
extern SfAddress TitleCallee_800A8700(int32_t x, int32_t y, int32_t w, int32_t h);
extern void TitleCallee_800A8B48(SfAddress window, int32_t a, int32_t b, int32_t c);
extern void TitleCallee_800A8A40(SfAddress window, int32_t a);
extern void TitleCallee_800A6E9C(int32_t a, int32_t b);
extern SfAddress titleWindow_8011747C;

void iTitleCreateWindow(void)
{
    SfAddress window = TitleCallee_800A8700(-50, -38, 100, 99);
    TitleCallee_800A8B48(window, 110, 130, 200);
    TitleCallee_800A8A40(window, 0);
    titleWindow_8011747C = window;
    TitleCallee_800A6E9C(0, 0);
}
