#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_fog_flashlight_off.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void FogFlashlightOff(void)
{
    extern uint32_t gFogFlashlight[];
    extern uint32_t EGSDisplayFlashlightOff(uint32_t *light);
    EGSDisplayFlashlightOff(gFogFlashlight);
}
