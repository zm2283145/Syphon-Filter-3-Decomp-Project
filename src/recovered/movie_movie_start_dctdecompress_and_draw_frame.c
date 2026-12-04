/* SF3 retail BIN/MOVIE.OVL +0x8F8. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/movie_overlay_ovlb2.c (MIT). */
#include "sf2/recovered.h"

int32_t movieStartDCTDecompressAndDrawFrame(uint32_t *input, uint32_t size, int32_t mode,
                                            int32_t *index, uint32_t **outputs)
{
    extern void DecDCTReset(int32_t mode);
    extern void DecDCTin(uint32_t *input, int32_t mode);
    extern void DecDCTout(uint32_t *output, uint32_t size);
    DecDCTReset(1);
    DecDCTin(input, mode == 1);
    DecDCTout(outputs[*index], size);
    *index = *index == 0;
    return 0;
}
