#include "sf3/recovered.h"

/* The global is only identified by its observed load; its original name is unknown. */
extern uint32_t sf3_prob_timer_word;

void ResetProbTimers(void *state)
{
    uint32_t last = sf3_prob_timer_word;
    uint8_t *p = (uint8_t *)state;
    *(uint16_t *)(p + 0x3E) = 0;
    *(uint32_t *)(p + 0xDC) = 0;
    *(uint32_t *)(p + 0xE0) = 0x80000000;
    *(uint32_t *)(p + 0xE4) = last;
}
