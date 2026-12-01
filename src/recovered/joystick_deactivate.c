#include "sf3/recovered.h"

void JoystickDirInputDeactivate(const uint8_t *object, uint32_t value,
                                  uint8_t state)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    uint8_t *input =
        (uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0xf4);
    *(uint32_t *)(input + 0x1fc) = value;
    input[0x200] = state;
}
