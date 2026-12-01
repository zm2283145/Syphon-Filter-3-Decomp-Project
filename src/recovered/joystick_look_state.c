#include "sf3/recovered.h"

void iJoystickUpdateLookState(const uint8_t *object)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    uint8_t *input =
        (uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0xf4);
    *(uint32_t *)(input + 0x1f8) = 0;
}
