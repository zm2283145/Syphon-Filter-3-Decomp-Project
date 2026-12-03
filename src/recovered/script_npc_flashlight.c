#include "sf3/script.h"

/* recovered.h declares NPCFlashlightToggle(void); this call site passes the
 * object and the low byte of the requested state. */
typedef void (*SfNpcFlashlightToggleFn)(SfAddress gobj, uint8_t on);

void ssNpcFlashlight(int16_t index, uint8_t on)
{
    ((SfNpcFlashlightToggleFn)NPCFlashlightToggle)(SS_GOBJ(index), on);
}
