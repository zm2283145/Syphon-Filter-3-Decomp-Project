#include "sf3/recovered.h"

/* gDifficultyHard is the SF2 prototype SYPHON.MAP counterpart name. */
extern uint8_t gDifficultyHard;

uint8_t ssHARD(void)
{
    return gDifficultyHard;
}
