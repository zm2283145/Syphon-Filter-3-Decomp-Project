#include "sf3/recovered.h"

/* Capture all components before writing potentially overlapping storage. */
uint32_t *TransMatrix(uint32_t *matrix, const uint32_t *translation)
{
    register uint32_t x __asm__("$8") = translation[0];
    register uint32_t y __asm__("$9") = translation[1];
    register uint32_t z __asm__("$10") = translation[2];
    register uint32_t *target __asm__("$4") = matrix;
    register uint32_t *result __asm__("$2");
    __asm__ volatile ("" : : "r"(x), "r"(y), "r"(z) : "memory");
    target[5] = x;
    target[6] = y;
    target[7] = z;
    __asm__ volatile ("" : "=r"(target) : "0"(target) : "memory");
    result = target;
    __asm__ volatile ("" : : "r"(result) : "memory");
    return result;
}
