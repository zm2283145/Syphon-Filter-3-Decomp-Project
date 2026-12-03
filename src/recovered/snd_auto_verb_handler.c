#include "sf3/recovered.h"

/* snd_AutoVerbHandler: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x800FCCF8); symbols relocated to SF3 addresses. */

int32_t snd_AutoVerbHandler(uint8_t *event)
{
    extern int16_t gReverbDepthL;
    extern int16_t gReverbDepthR;
    int16_t depth;
    if (*(int16_t *)(event + 0x14) == 10)
        depth = gReverbDepthL + *(int16_t *)(event + 0x18);
    else
        depth = gReverbDepthR + *(int16_t *)(event + 0x18);
    if ((*(int16_t *)(event + 0x18) > 0 && (int16_t)depth > *(int16_t *)(event + 0x1e)) ||
        (*(int16_t *)(event + 0x18) < 0 && (int16_t)depth < *(int16_t *)(event + 0x1e)))
        depth = *(uint16_t *)(event + 0x1e);
    if (*(int16_t *)(event + 0x14) == 10)
        snd_SetReverbDepth((int16_t)depth, gReverbDepthR);
    else
        snd_SetReverbDepth(gReverbDepthL, (int16_t)depth);
    return (int16_t)depth == *(int16_t *)(event + 0x1e);
}
