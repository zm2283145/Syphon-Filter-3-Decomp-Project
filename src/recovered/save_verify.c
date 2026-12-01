#include "sf3/recovered.h"

uint32_t SaveVerifyData(const uint32_t *data)
{
    register uint32_t sum __asm__("$6") = 0;
    register uint32_t checksum __asm__("$5");
    const uint32_t *end = data + 0xf5e;
    register uint32_t expected __asm__("$3");
    register uint32_t result __asm__("$2");
    __asm__("" : "=r"(sum) : "0"(sum));
    checksum = 0;
    while (data < end) {
        uint32_t value = *data++;
        sum += value;
        checksum ^= value;
    }
    expected = *data++;
    result = 0;
    if (expected == checksum) {
        result = *data == sum;
    }
    return result;
}
