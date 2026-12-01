#include "sf3/recovered.h"

uint8_t *iGameCameraFindFixedCamListEntry(const uint8_t *camera, uint32_t mode,
                                          const uint8_t *frame, SfAddress wanted)
{
    register uint8_t *entry __asm__("$9") =
        (uint8_t *)(uintptr_t)*(const volatile SfAddress *)(camera + 0x14ec);
    if (!frame && !wanted) {
        return 0;
    }
    while (entry) {
        SfAddress candidate = *(const SfAddress *)entry;
        if (candidate == wanted) {
            return entry;
        }
        if (!wanted && *(const uint32_t *)(uintptr_t)candidate == mode) {
            register uint32_t same __asm__("$8") =
                *(const uint32_t *)((uintptr_t)candidate + 0x18) ==
                    *(const uint32_t *)(frame + 0x14) &&
                *(const uint32_t *)((uintptr_t)candidate + 0x1c) ==
                    *(const uint32_t *)(frame + 0x18) &&
                *(const uint32_t *)((uintptr_t)candidate + 0x20) ==
                    *(const uint32_t *)(frame + 0x1c);
            register uint32_t comparison __asm__("$2") = same;
            /* Retain equality materialization and delay-slot copies. */
            __asm__("" : "=r"(comparison) : "0"(comparison), "r"(same));
            if (comparison) {
                return entry;
            }
        }
        entry = (uint8_t *)(uintptr_t)*(const SfAddress *)(entry + 8);
    }
    return entry;
}
