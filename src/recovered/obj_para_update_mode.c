#include <stdint.h>

extern const uint32_t sf3ObjParaModeTable[];

void SF3ObjParaUpdateMode(uint8_t *object, uint32_t mode)
{
    uint32_t bits = mode & 0x7f;
    uint32_t old;
    register uint32_t offset __asm__("$5");
    register uint32_t word __asm__("$2");
    __asm__("" : : "r"(bits));
    old = ((uint8_t *)object)[1];
    __asm__("" : : "r"(old));
    offset = mode * sizeof(uint32_t);
    __asm__("" : : "r"(offset));
    object[1] = (old & 0x80) | bits;
    __asm__ volatile("" : : : "memory");
    word = *(const uint32_t *)((const uint8_t *)sf3ObjParaModeTable + offset);
    __asm__("" : : "r"(word));
    object[0] = word;
}
