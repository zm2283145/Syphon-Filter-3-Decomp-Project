#include "sf3/recovered.h"

// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM menuOptions_8014F2F0=0x8014F2F0
// SYM MenuCallee_8014A70C=0x8014A70C
// SYM MenuCallee_8014A590=0x8014A590
// SYM MenuCallee_8014A664=0x8014A664
// SYM MenuCallee_8014A6AC=0x8014A6AC
// SYM SysPlaySong=0x8008FA58
// SYM MenuCallee_8008F478=0x8008F478
// SYM MenuCallee_801481B0=0x801481B0
typedef struct MenuItem { int32_t type; void *text; int32_t extra; } MenuItem;
extern int32_t menuSelection_8014F1E8;
extern MenuItem menuOptions_8014F2F0[];
extern void MenuCallee_8014A70C(int32_t direction);
extern void MenuCallee_8014A590(void);
extern void MenuCallee_8014A664(void);
extern void MenuCallee_8014A6AC(void);
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern void MenuCallee_8008F478(int32_t value);
extern void MenuCallee_801481B0(MenuItem *item, int32_t state, int32_t mode);

int32_t MenuFunction_03E8C(int32_t direction)
{
    MenuItem *item = &menuOptions_8014F2F0[menuSelection_8014F1E8];

    switch (menuSelection_8014F1E8) {
    case 2:
        MenuCallee_8014A70C(direction);
        MenuCallee_8014A590();
        return 1;
    case 3:
        MenuCallee_8014A70C(direction);
        MenuCallee_8014A664();
        return 1;
    case 4:
        MenuCallee_8014A70C(direction);
        MenuCallee_8014A6AC();
        return 1;
    case 5:
        SysPlaySong(5, 2, 0, 0);
        direction = direction > 0;
        MenuCallee_8008F478(direction);
        MenuCallee_801481B0(item, direction, 1);
        return 1;
    }
    return 0;
}
