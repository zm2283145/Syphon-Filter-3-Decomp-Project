#include "sf3/recovered.h"

extern uint16_t menuSourcePair_80121ACC[2];
extern uint16_t menuDestinationPair_8014F6C0[2];
extern void MenuCallee_80147F24(void);

void MenuFunction_021D4(void)
{
    menuDestinationPair_8014F6C0[0] = menuSourcePair_80121ACC[0];
    menuDestinationPair_8014F6C0[1] = menuSourcePair_80121ACC[1];
    MenuCallee_80147F24();
}
