#include "sf3/recovered.h"

int32_t imovementGobjIsFrozen(const uint8_t *object, const uint8_t *movement)
{
    register const uint8_t *owner __asm__("$6") =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 8);
    const uint8_t *flags =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0x10);
    register int32_t frozen __asm__("$7") = 0;
    if ((*(const uint32_t *)(flags + 0x28) & 0x400000) &&
        (!*(const SfAddress *)(object + 0x0c) || (owner[8] & 0x10) ||
         !*(const SfAddress *)(owner + 0x18))) {
        frozen = 1;
    } else if (*(const uint32_t *)(movement + 0x104) & 0x100) {
        frozen = 1;
    }
    return frozen;
}
