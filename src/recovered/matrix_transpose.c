#include "sf3/recovered.h"

/* Keep packed overwrites, in-place behavior, and the final signed load. */
uint8_t *TransposeMatrix(const uint8_t *source, uint8_t *output)
{
    register uint8_t *result __asm__("$2") = output;
    register uint32_t first __asm__("$9");
    register int32_t second __asm__("$10");
    register uint32_t third __asm__("$11");
    __asm__ volatile ("" : "=r"(result) : "0"(result));
    first = *(const uint32_t *)source;
    second = *(const int32_t *)(source + 4);
    *(volatile uint32_t *)(output + 4) = first;
    *(volatile uint32_t *)output = (uint32_t)second;
    *(volatile uint16_t *)output = (uint16_t)first;
    third = *(const uint32_t *)(source + 8);
    first = *(const uint32_t *)(source + 12);
    *(volatile uint32_t *)(output + 12) = third;
    *(volatile uint32_t *)(output + 8) = first;
    *(volatile uint16_t *)(output + 12) = (uint16_t)second;
    *(volatile uint16_t *)(output + 8) = (uint16_t)third;
    second = *(const int16_t *)(source + 16);
    __asm__ volatile ("" : : "r"(second));
    *(volatile uint16_t *)(output + 4) = (uint16_t)first;
    *(uint16_t *)(output + 16) = (uint16_t)second;
    return result;
}
