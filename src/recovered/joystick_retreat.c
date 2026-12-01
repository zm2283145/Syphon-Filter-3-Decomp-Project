#include "sf3/recovered.h"

extern SfAddress sf3_joystick_actor_0;
extern SfAddress sf3_joystick_actor_1;

int32_t JoystickGobjIsInRetreat(const uint8_t *object)
{
    register int32_t result __asm__("$2");
    if ((SfAddress)(uintptr_t)object == sf3_joystick_actor_0 ||
        (SfAddress)(uintptr_t)object == sf3_joystick_actor_1) {
        const uint8_t *owner = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(object + 0x20);
        const uint8_t *input = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(owner + 0xf4);
        result = *(const uint32_t *)(input + 0x1ec) >= 2u;
    } else {
        result = 0;
    }
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}

int32_t JoystickGobjIsInFullRetreat(const uint8_t *object)
{
    register int32_t result __asm__("$2");
    if ((SfAddress)(uintptr_t)object == sf3_joystick_actor_0 ||
        (SfAddress)(uintptr_t)object == sf3_joystick_actor_1) {
        const uint8_t *owner = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(object + 0x20);
        const uint8_t *input = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(owner + 0xf4);
        result = *(const uint32_t *)(input + 0x1ec) >= 2u;
    } else {
        result = 0;
    }
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}
