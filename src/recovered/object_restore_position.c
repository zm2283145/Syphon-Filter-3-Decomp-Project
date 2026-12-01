#include "sf3/recovered.h"

int32_t iObjectRestorePosition(uint32_t unused, const uint8_t *saved,
                                int32_t *output)
{
    int16_t position[3];
    register uint32_t first __asm__("$3") =
        *(const uint16_t *)(uintptr_t)
        *(const volatile SfAddress *)(saved + 0x0c);
    position[0] = first;
    __asm__ volatile ("" : : "r" (first), "m" (position[0]) : "memory");
    position[1] = *(const int16_t *)((uintptr_t)
        *(const volatile SfAddress *)(saved + 0x0c) + 2);
    __asm__ volatile ("" : : "r" (first), "m" (position[1]) : "memory");
    position[2] = *(const int16_t *)(uintptr_t)
        *(const SfAddress *)(saved + 0x10);
    output[0] = (int16_t)first;
    __asm__ volatile ("" : : : "memory");
    output[1] = position[1];
    output[2] = position[2];
    return position[1] != -32768;
}
