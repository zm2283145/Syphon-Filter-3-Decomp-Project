#include "sf3/recovered.h"

// SYM menuIndex_8014F47C=0x8014F47C
// SYM menuTable_8014F8F8=0x8014F8F8
// SYM MenuCallee_8014E74C=0x8014E74C
// SYM MenuCallee_8002D364=0x8002D364
// SYM MenuCallee_8002ACBC=0x8002ACBC
extern uint8_t menuIndex_8014F47C;
typedef struct MenuPair { uint8_t first; uint8_t second; } MenuPair;
extern MenuPair menuTable_8014F8F8[];
extern void MenuCallee_8014E74C(void);
extern void MenuCallee_8002D364(void);
extern void MenuCallee_8002ACBC(int32_t value, int32_t a, int32_t b);

void MenuFunction_06990(void)
{
    int32_t value = menuTable_8014F8F8[menuIndex_8014F47C - 1].second;
    MenuCallee_8014E74C();
    MenuCallee_8002D364();
    MenuCallee_8002ACBC(value, 1, 1);
}
