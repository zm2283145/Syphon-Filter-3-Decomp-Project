#include "sf3/recovered.h"

void MovementGobjRegisterCharacterFacing(const uint8_t *object,
                                           const SfOffset4 *direction)
{
    register const SfOffset4 *source __asm__("$7") = direction;
    if (object) {
        register const uint8_t *movement __asm__("$4") =
            (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
        if (movement) {
            register uint8_t *facing __asm__("$6") =
                (uint8_t *)(uintptr_t)*(const SfAddress *)(movement + 0x158);
            if (facing) {
                *(SfOffset4 *)(facing + 0x18) = *source;
                if (*(uint32_t *)(facing + 0x1c)) {
                    *(uint32_t *)(facing + 0x1c) = 0;
                    GTEMath_VectorNormal((uint32_t *)(facing + 0x18),
                                         (uint32_t *)(facing + 0x18));
                }
            }
        }
    }
}
