/* SF3 retail BIN/MOVIE.OVL +0x87C. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/movie_overlay_ovlb2.c (MIT). */
#include "sf2/recovered.h"

int32_t movieVLCDecodeFrame(uint32_t *frame, uint32_t *output)
{
    extern uint32_t gPartlyDecodedDataSize_LongWords;
    extern uint32_t DecDCTBufSize(uint32_t *frame);
    extern int32_t StFreeRing(uint32_t *frame);
    extern void DecDCTvlc3(uint32_t *frame, uint32_t *output);
    if (gPartlyDecodedDataSize_LongWords < DecDCTBufSize(frame)) {
        StFreeRing(frame);
        return 31;
    }
    DecDCTvlc3(frame, output);
    return StFreeRing(frame) == 1 ? 38 : 0;
}
