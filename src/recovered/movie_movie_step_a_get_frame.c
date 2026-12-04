/* SF3 retail BIN/MOVIE.OVL +0xAB0. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/movie_overlay_ovlb2.c (MIT). */
#include "sf2/recovered.h"

int32_t movieStepA_GetFrame(void)
{
    struct MovieRect {
        int16_t x, y, w, h;
    };
    extern uint8_t gEndOfMovieFlag;
    extern uint8_t gMovieJustOpenedFlag;
    extern int32_t gMovieMinXOnScreen;
    extern int32_t gMovieMinYOnScreen;
    extern int32_t gUserSpecifiedBufferRemaining;
    extern int32_t gUserSpecifiedBufferSizeRemaining;
    extern int32_t gNumDecodingBuffers;
    extern int32_t gMovieColorMode;
    extern struct MovieRect gMovieDrawArea;
    extern struct MovieRect gStripOfMovieDrawArea;
    extern uint32_t *gDecodedDataBuffer[];
    extern uint32_t gDecodedDataSize_LongWords;
    extern uint32_t *gPartlyDecodedDataBuffer[];
    extern uint32_t gPartlyDecodedDataSize_LongWords;
    extern int32_t gPartlyDecodedDataBufferIndex;
    extern int32_t movieGetFrameFromStream(uint32_t **frame, uint32_t **header);
    extern int32_t movieJustOpenedInitialization(uint32_t *header, int32_t x, int32_t y,
        int32_t remaining, int32_t sizeRemaining, int32_t buffers, int32_t colorMode,
        struct MovieRect *drawArea, struct MovieRect *stripArea,
        uint32_t **decoded, uint32_t *decodedSize, uint32_t **partly,
        uint32_t *partlySize);
    extern int32_t movieVLCDecodeFrame(uint32_t *frame, uint32_t *output);
    extern void MovieClose(void);
    uint32_t *frame;
    uint32_t *header;
    int32_t result;
    result = movieGetFrameFromStream(&frame, &header);
    if (result)
        goto close;
    if (gEndOfMovieFlag)
        return 0;
    if (gMovieJustOpenedFlag) {
        result = movieJustOpenedInitialization(header, gMovieMinXOnScreen, gMovieMinYOnScreen,
            gUserSpecifiedBufferRemaining, gUserSpecifiedBufferSizeRemaining,
            gNumDecodingBuffers, gMovieColorMode, &gMovieDrawArea, &gStripOfMovieDrawArea,
            gDecodedDataBuffer, &gDecodedDataSize_LongWords, gPartlyDecodedDataBuffer,
            &gPartlyDecodedDataSize_LongWords);
        if (result)
            goto close;
    }
    result = movieVLCDecodeFrame(frame, gPartlyDecodedDataBuffer[gPartlyDecodedDataBufferIndex]);
    if (result == 0)
        return 0;
close:
    MovieClose();
    return result;
}
