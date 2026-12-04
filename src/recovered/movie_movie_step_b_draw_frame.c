/* SF3 retail BIN/MOVIE.OVL +0xBE8. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/movie_overlay_ovlb2.c (MIT). */
#include "sf2/recovered.h"

int32_t movieStepB_DrawFrame(void)
{
    struct MovieRect {
        int16_t x, y, w, h;
    } clip;
    extern int32_t gMovieMinXOnScreen;
    extern int32_t gMovieMinYOnScreen;
    extern struct MovieRect gMovieDrawArea;
    extern struct MovieRect gStripOfMovieDrawArea;
    extern uint32_t *gPartlyDecodedDataBuffer[];
    extern int32_t gPartlyDecodedDataBufferIndex;
    extern uint32_t gDecodedDataSize_LongWords;
    extern int32_t gMovieColorMode;
    extern int32_t gDecodedDataBufferIndex;
    extern uint32_t *gDecodedDataBuffer[];
    extern uint8_t gEndOfFrameFlag;
    extern int32_t movieStartDCTDecompressAndDrawFrame(uint32_t *input, uint32_t size,
        int32_t mode, int32_t *index, uint32_t **outputs);
    extern void MovieClose(void);
    SfAddress environment;
    int32_t result;
    EGSDeviceGraphicsGetDrawingEnvironment(&environment);
    clip = *(struct MovieRect *)environment;
    gStripOfMovieDrawArea.x = gMovieDrawArea.x = clip.x + gMovieMinXOnScreen;
    gStripOfMovieDrawArea.y = gMovieDrawArea.y = clip.y + gMovieMinYOnScreen;
    gEndOfFrameFlag = 0;
    result = movieStartDCTDecompressAndDrawFrame(
        gPartlyDecodedDataBuffer[gPartlyDecodedDataBufferIndex], gDecodedDataSize_LongWords,
        gMovieColorMode, &gDecodedDataBufferIndex, gDecodedDataBuffer);
    if (result) {
        MovieClose();
        return result;
    }
    return 0;
}
