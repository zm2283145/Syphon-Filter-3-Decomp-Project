#include "sf3/recovered.h"

extern void movieDecodeInput(uint32_t *header, uint16_t buffer_size);

void DecDCTin(uint32_t *header, uint32_t mode)
{
    if (mode & 1)
        *header &= ~0x08000000u;
    else
        *header |= 0x08000000u;

    if (mode & 2)
        *header |= 0x02000000u;
    else
        *header &= ~0x02000000u;

    movieDecodeInput(header, *(uint16_t *)header);
}
