#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round91_candidate.c
 * (2026 Timur Gagiev); see the project LICENSE. This SF3 body is exact. */
void SpriteCreateFootFx(uint8_t *object)
{
    extern int32_t SpriteInitTextureRam(void *object, int32_t effect, void *buffer);
    extern SfAddress Sf3FootEffect0;
    extern SfAddress Sf3FootEffect1;
    extern uint8_t Sf3FootEffectBuffer[];
    SpriteInitTextureRam(object, Sf3FootEffect0, Sf3FootEffectBuffer);
    SpriteInitTextureRam(object, Sf3FootEffect1, Sf3FootEffectBuffer + 44);
}
