#include "sf3/recovered.h"

int32_t JoystickGobjIsStrafeKeyPressedAndInPureStrafe(const uint8_t *object)
{
    const uint8_t *state = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(object + 0x20);
    register const uint8_t *movement __asm__("$4") =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(state + 0xf4);
    register int32_t result __asm__("$3") = 0;
    if (movement[0x1a]) {
        register uint32_t mode __asm__("$2") =
            *(const uint32_t *)(movement + 0x1f4);
        result = (mode - 2u) < 2u;
    }
    return result;
}
