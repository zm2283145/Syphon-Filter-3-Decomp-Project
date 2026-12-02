#include "sf3/recovered.h"

extern uint8_t sf3_shooting_excite_byte;
extern uint8_t sf3_shooting_excite_clear_entry[];

void SysSoundSetShootingExciteLevel(void)
{
    sf3_shooting_excite_byte = 1;
    EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)sf3_shooting_excite_clear_entry, 10, 0);
}
