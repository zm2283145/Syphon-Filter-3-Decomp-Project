#include <stdint.h>

extern void MultiPlayerLensFlare(uint32_t, uint8_t, uint16_t, int32_t, int32_t);

void SF3ObjLitUpdateFlare(const uint8_t *object, uint32_t model, int32_t kind, uint32_t mode)
{
    register uint32_t flags __asm__("$2");
    register uint32_t size __asm__("$2");
    register uint32_t source __asm__("$4");

    __asm__ volatile ("" : : : "memory");
    flags = object[0] & 0x80;
    __asm__ ("" : "=r"(flags) : "0"(flags));
    if (flags)
        size = 8192;
    else if (kind == 98) {
        /* Preserve the separate kind branch and its delay-slot assignment. */
        __asm__ volatile ("");
        size = 8192;
    } else {
        size = kind == 63 ? 778 : 0;
    }
    __asm__ ("" : "=r"(size) : "0"(size));
    if ((uint16_t)size != 0) {
        source = model;
        __asm__ ("" : "=r"(source) : "0"(source));
        __asm__ volatile ("" : : : "memory");
        MultiPlayerLensFlare(source, (uint8_t)mode, (uint16_t)size, 0, 0);
    }
}
