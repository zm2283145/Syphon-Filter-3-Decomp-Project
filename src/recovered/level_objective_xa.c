#include "sf3/recovered.h"

extern uint8_t sf3_level_objective_delay_byte;
void sf3_level_contact_queue_view(SfAddress entry, uint32_t second,
                                  uint32_t third);
void sf3_level_objective_delay_call_view(uint32_t value);

void iLevelAddingObjectiveMsgDelayedByXA(void)
{
    if (sf3_level_objective_delay_byte) {
        sf3_level_contact_queue_view(
            (SfAddress)(uintptr_t)iLevelAddingObjectiveMsgDelayedByXA, 1, 0);
    } else {
        sf3_level_objective_delay_call_view(0);
    }
}
