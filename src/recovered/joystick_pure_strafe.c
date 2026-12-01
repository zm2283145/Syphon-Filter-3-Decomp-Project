#include "sf3/recovered.h"

uint32_t JoystickGobjIsInPureStrafeAndDefaultCASModeAndNotCollidingWithWall(
    const uint8_t *object)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    register const uint8_t *input __asm__("$5") =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0xf4);
    register uint32_t matched __asm__("$6") = 0;
    if (*(const uint32_t *)(input + 8) != 5 &&
        *(const uint32_t *)(input + 0x1f4) - 2u < 2u) {
        const uint8_t *action =
            (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x10);
        uint8_t state = action[0x0c];
        if (state == 1 || state == 2 || state == 9) {
            const uint8_t *movement =
                (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
            if (!(*(const uint32_t *)(movement + 0x154) & 0x04000000)) {
                matched = 1;
            }
        }
    }
    return matched;
}
