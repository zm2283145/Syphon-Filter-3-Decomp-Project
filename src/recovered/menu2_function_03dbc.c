#include "sf3/recovered.h"

// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM MenuCallee_8008F4F4=0x8008F4F4
// SYM MenuCallee_8008F4AC=0x8008F4AC
// SYM menuBase_80117688=0x80117688
// SYM MenuCallee_80148520=0x80148520
// SYM MenuCallee_80090028=0x80090028
// SYM MenuCallee_8014A6AC=0x8014A6AC
extern int32_t menuSelection_8014F1E8;
extern int32_t MenuCallee_8008F4F4(int32_t channel);
extern void MenuCallee_8008F4AC(int32_t channel, int32_t value);
extern SfAddress menuBase_80117688;
extern void MenuCallee_80148520(uint8_t *slider, int32_t value);
extern uint8_t MenuCallee_80090028(void);
extern void MenuCallee_8014A6AC(void);

void MenuFunction_03DBC(int32_t delta)
{
    int32_t channel = menuSelection_8014F1E8 - 2;
    int16_t value = MenuCallee_8008F4F4(channel) + delta;

    if (value <= 0)
        value = 1;
    if (value >= 128)
        value = 127;
    MenuCallee_8008F4AC(channel, value);
    {
        uint8_t *sliders = (uint8_t *)(uintptr_t)menuBase_80117688 + 27764;
        MenuCallee_80148520(sliders + channel * 112, value);
    }
    if (channel == 2 && !MenuCallee_80090028())
        MenuCallee_8014A6AC();
}
