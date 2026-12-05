#include <stdint.h>

extern volatile uint32_t *D_8014B04C;
extern volatile uint32_t *D_8014B050;
extern volatile uint32_t *D_8014B054;
extern volatile uint32_t *D_8014B078;
extern void MovieCallee_01790(void);

/* SF3 MOVIE +0x1670, the backend DecDCTout and DecDCToutCallback link as
 * movieOutputBackend: wait, enable the DMA channels in the control register, then
 * start a transfer of `size` words in 32-word blocks through the pointed registers. */
void movieOutputBackend(uint32_t *buffer, uint32_t size)
{
    MovieCallee_01790();
    *D_8014B078 |= 0x88;
    *D_8014B054 = 0;
    *D_8014B04C = (uint32_t)buffer;
    *D_8014B050 = ((size >> 5) << 16) | 0x20;
    *D_8014B054 = 0x01000200;
}