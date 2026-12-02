#include "sf3/recovered.h"

extern uint32_t snd_PlayingXA(void);

uint32_t SysSoundIsXAPlaying(void)
{
    return snd_PlayingXA() & 0xffu;
}
