#include "sf3/script.h"

uint8_t ssGabeIsRunning(uint32_t first, uint32_t second);
uint8_t ssGabeIsCrouching(uint32_t first, uint32_t second);

uint32_t ssGabeIsWalking(void)
{
    return ssGabeIsRunning(0, 0) && ssGabeIsCrouching(0, 0);
}
