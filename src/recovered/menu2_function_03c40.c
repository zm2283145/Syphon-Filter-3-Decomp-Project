#include "sf3/recovered.h"

// SYM menuBase_80117688=0x80117688
// SYM MenuCallee_8008FFC4=0x8008FFC4
// SYM menuTime_801223B8=0x801223B8
// SYM menuState_8012D79C=0x8012D79C
// SYM SysPlaySong=0x8008FA58
// SYM MenuCallee_800681E0=0x800681E0
// SYM MenuCallee_80090028=0x80090028
// SYM MenuCallee_800907A4=0x800907A4
extern SfAddress menuBase_80117688;
extern void MenuCallee_8008FFC4(int32_t a);
extern uint32_t menuTime_801223B8;
extern SfAddress menuState_8012D79C;
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, SfOffset4 *position);
extern uint32_t MenuCallee_800681E0(int32_t a);
extern uint8_t MenuCallee_80090028(void);
extern void MenuCallee_800907A4(void);

void MenuFunction_03C40(void)
{
    uint32_t *timer = (uint32_t *)(uintptr_t)(menuBase_80117688 + 0x1E28C);

    MenuCallee_8008FFC4(0);
    if (*timer <= menuTime_801223B8) {
        const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012D79C;
        SfOffset4 position = *(const SfOffset4 *)(uintptr_t)state[3];
        SysPlaySong(1, 27, 0, &position);
        *timer = menuTime_801223B8 + MenuCallee_800681E0(2);
    }
    if (MenuCallee_80090028())
        MenuCallee_800907A4();
}
