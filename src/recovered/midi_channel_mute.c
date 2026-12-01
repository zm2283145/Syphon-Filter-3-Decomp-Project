#include "sf3/recovered.h"

/* R3000 variable shifts mask the count; host C needs an explicit mask. */
void snd_MuteMIDIChannel(uint8_t *state, uint32_t channel)
{
#ifndef SF_PS1_MATCHING
    channel &= 31;
#endif
    *(uint16_t *)(state + 0x40) |= 1u << channel;
}

void snd_UnmuteMIDIChannel(uint8_t *state, uint32_t channel)
{
#ifndef SF_PS1_MATCHING
    channel &= 31;
#endif
    *(uint16_t *)(state + 0x40) &= ~(1u << channel);
}
