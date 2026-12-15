/* SF3 retail BIN/INIT.OVL +0xAEC8. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_c.c (MIT). */
#include "sf2/recovered.h"

int32_t CollisionDetectorCreate(SfAddress *detector, const void *params, void *gobj, uint8_t *buffer)
{
    extern int32_t CollisionDetectorInitParams(void *detector, const void *params, void *gobj);
    int32_t i;
    if (detector == 0 || (*detector = EGSMemMalloc(368)) == 0) {
        return 0;
    }
    *(SfAddress *)(uintptr_t)(*detector + 360) = EGSMemMalloc(72);
    for (i = 0; i < 18; i++) {
        if (buffer == 0) {
            ((SfAddress *)(uintptr_t)*(SfAddress *)(uintptr_t)(*detector + 360))[i] = EGSMemMalloc(168);
        } else {
            ((SfAddress *)(uintptr_t)*(SfAddress *)(uintptr_t)(*detector + 360))[i] =
                (SfAddress)(uintptr_t)(buffer + i * 168);
        }
    }
    CollisionDetectorInitParams((void *)(uintptr_t)*detector, params, gobj);
    return 1;
}
