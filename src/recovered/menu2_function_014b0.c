#include "sf3/recovered.h"

// SYM menuIndex_8014F47C=0x8014F47C
// SYM menuTable_8014F8F8=0x8014F8F8
// SYM menuWord_8014F478=0x8014F478
// SYM menuSelection_8014F1E8=0x8014F1E8
// SYM MenuCallee_80147B18=0x80147B18
typedef struct MenuPair { uint8_t first; uint8_t second; } MenuPair;
extern uint8_t menuIndex_8014F47C;
extern MenuPair menuTable_8014F8F8[];
extern int32_t menuWord_8014F478;
extern int32_t menuSelection_8014F1E8;
extern void MenuCallee_80147B18(int32_t value);

void MenuFunction_014B0(int32_t value)
{
    int32_t i;

    while (menuIndex_8014F47C >= 10) {
        for (i = 0; i < 10; i++) {
            menuTable_8014F8F8[i].first = menuTable_8014F8F8[i + 1].first;
            menuTable_8014F8F8[i].second = menuTable_8014F8F8[i + 1].second;
        }
        menuIndex_8014F47C--;
    }
    menuTable_8014F8F8[menuIndex_8014F47C].first = menuWord_8014F478;
    menuTable_8014F8F8[menuIndex_8014F47C].second = menuSelection_8014F1E8;
    menuIndex_8014F47C++;
    MenuCallee_80147B18(value);
}
