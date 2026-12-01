#include "sf3/recovered.h"

void iAnimateFrameSaveOffLocalMatrix(const uint8_t *frame, uint8_t *output)
{
    const uint8_t *source = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(frame + 0x20);
    uint16_t *rotation = (uint16_t *)output;
    register uint32_t current __asm__("$2");
    register uint32_t even __asm__("$3");
    register uint32_t translation_x __asm__("$4");
    *(SfOffset4 *)output = *(const SfOffset4 *)source;
    *(SfOffset4 *)(output + 0x10) = *(const SfOffset4 *)(source + 0x10);
    __asm__ volatile ("" : : : "memory");
    current = rotation[0];
    even = rotation[2];
    translation_x = *(const uint32_t *)(output + 0x14);
    *(volatile uint16_t *)(output + 0) = current;
    current = rotation[1];
    *(volatile uint16_t *)(output + 4) = even;
    even = rotation[4];
    current = 0u - current;
    *(volatile uint16_t *)(output + 2) = current;
    current = rotation[3];
    *(volatile uint16_t *)(output + 8) = even;
    even = rotation[6];
    current = 0u - current;
    *(volatile uint16_t *)(output + 6) = current;
    current = rotation[5];
    *(volatile uint16_t *)(output + 0x0c) = even;
    even = rotation[8];
    current = 0u - current;
    *(volatile uint16_t *)(output + 0x0a) = current;
    current = rotation[7];
    *(volatile uint16_t *)(output + 0x10) = even;
    even = *(const uint32_t *)(output + 0x1c);
    current = 0u - current;
    *(volatile uint16_t *)(output + 0x0e) = current;
    current = *(const uint32_t *)(output + 0x18);
    *(volatile uint32_t *)(output + 0x14) = translation_x;
    *(volatile uint32_t *)(output + 0x1c) = even;
    current = 0u - current;
    *(uint32_t *)(output + 0x18) = current;
}
