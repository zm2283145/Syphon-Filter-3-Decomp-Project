#include "sf3/recovered.h"

/* SF2's mapped callees identify the two graphics roles. */
extern void sf3_flashlight_init_role(SfAddress object);
extern void sf3_flashlight_params_role(uint8_t *object, uint32_t a,
                                       uint32_t b, uint32_t c);

void iLightRotatingFlashlightSetup(SfAddress unused, uint8_t *object,
                                   uint32_t value)
{
    sf3_flashlight_init_role((SfAddress)object);
    sf3_flashlight_params_role(object, 100, 14, 4);
    *(uint32_t *)(object + 0x1c) = value;
}
