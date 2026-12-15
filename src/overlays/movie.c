/* SF3 unit: movie_movie_reset_streaming | movieResetStreaming */
/* SF3 retail BIN/MOVIE.OVL +0x340: movieResetStreaming. Ported from the SF2 recovered
 * src/recovered/movie_overlay_round18.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

int32_t movieResetStreaming(void)
{
    extern SfFileSlot *gMovieFile;
    extern int32_t gEndFrameNumber;
    extern uint8_t gMustStartStreamingFlag;
    extern void StSetMask(int32_t, int32_t, int32_t);
    extern void StClearRing(void);
    extern void MovieClose(void);
    int32_t result = EGSFileRewind(gMovieFile);

    if (result != 0) {
        MovieClose();
        return result;
    }
    StSetMask(1, 1, gEndFrameNumber);
    StClearRing();
    gMustStartStreamingFlag = 1;
    return 0;
}

/* SF3 unit: movie_movie_start_streaming | movieStartStreaming */
/* SF3 retail BIN/MOVIE.OVL +0x3B0: movieStartStreaming. Ported from the SF2 recovered
 * src/recovered/movie_overlay_round17.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

int32_t movieStartStreaming(void)
{
    extern void StClearRing(void);
    extern void StSetMask(int32_t, int32_t, int32_t);
    extern void EGSFileStreamPlay(void *, int32_t, int32_t);
    extern int32_t gEndFrameNumber;
    extern void *gMovieFile;
    extern uint8_t gMustStartStreamingFlag;

    StClearRing();
    StSetMask(0, 1, gEndFrameNumber);
    EGSFileStreamPlay(gMovieFile, 0, 0);
    gMustStartStreamingFlag = 0;
    return 0;
}

/* SF3 unit: movie_just_opened_initialization | movieJustOpenedInitialization */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/sf2_movie_open_buffers.c
 * (blob 920011eb185d26d268fb1d85d1348e48ffb01c2d).
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

#include "movie_status.inc"

int32_t movieJustOpenedInitialization(const uint16_t *movieHeader, int32_t clipX, int32_t clipY,
    uint32_t *memory, int32_t bytesRemaining, int32_t count, int32_t movieMode, void *drawRect,
    void *stripRect, uint32_t **decoded, uint32_t *decodedSize, uint32_t **partial,
    uint32_t *partialWords)
{
    typedef struct { int16_t x, y, width, height; } MovieRect;
    SfAddress environment;
    MovieRect clip;
    register uint32_t *buffer __asm__("$17");
    register int32_t remaining __asm__("$18") = bytesRemaining;
    register int32_t mode __asm__("$22") = movieMode;
    register MovieRect *draw __asm__("$20") = drawRect;
    register MovieRect *strip __asm__("$21") = stripRect;
    register const uint16_t *incomingHeader __asm__("$4") = movieHeader;
    register const uint16_t *header __asm__("$19");
    register uint32_t *decodedWords __asm__("$23") = decodedSize;
    register int32_t available __asm__("$4");
    register int32_t extent __asm__("$3");
    register int32_t component __asm__("$2");
    register uint32_t sliceWords __asm__("$2");
    register int32_t rgb24 __asm__("$2");
    register int32_t x __asm__("$16");
    int32_t i, y;

    __asm__ ("" : "=r"(remaining), "=r"(mode), "=r"(draw), "=r"(strip)
                : "0"(remaining), "1"(mode), "2"(draw), "3"(strip));
    __asm__ ("" : "=r"(incomingHeader) : "0"(incomingHeader), "r"(strip));
    header = incomingHeader;
    __asm__ ("" : "=r"(header) : "0"(header));
    x = clipX;
    y = clipY;
    buffer = memory;
    __asm__ ("" : "=r"(x), "=r"(y), "=r"(buffer) : "0"(x), "1"(y), "2"(buffer));
    EGSDeviceGraphicsGetDrawingEnvironment(&environment);
    __asm__ ("" : "=r"(mode), "=r"(draw), "=r"(strip), "=r"(decodedWords)
                : "0"(mode), "1"(draw), "2"(strip), "3"(decodedWords));
    __asm__ ("" : "=r"(buffer), "=r"(remaining) : "0"(buffer), "1"(remaining));
    clip = *(const MovieRect *)(uintptr_t)environment;
    component = clip.width;
    __asm__ ("" : "=r"(component) : "0"(component));
    available = component - x;
    component = header[8];
    __asm__ ("" : "=r"(component), "=r"(available) : "0"(component), "1"(available));
    extent = component;
    if (available < 0)
        available = 0;
    __asm__ ("" : "=r"(available), "=r"(extent) : "0"(available), "1"(extent));
    if (available < extent)
        extent = available;
    __asm__ ("" : "=r"(extent) : "0"(extent));
    draw->width = extent;
    component = (uint32_t)extent << 16;
    __asm__ ("" : "=r"(component) : "0"(component));
    extent = component >> 16;
    __asm__ ("" : "=r"(extent) : "0"(extent));
    if (mode == 1)
        draw->width = (extent * 24) / 16;
    else
        draw->width = extent;

    {
        register int32_t vertical __asm__("$6");
        component = clip.height;
        __asm__ ("" : "=r"(component) : "0"(component));
        vertical = component - y;
        __asm__ ("" : "=r"(vertical) : "0"(vertical) : "memory");
        component = ((const volatile uint16_t *)header)[9];
        __asm__ ("" : "=r"(component), "=r"(vertical) : "0"(component), "1"(vertical));
        extent = component;
        if (vertical < 0)
            vertical = 0;
        __asm__ ("" : "=r"(vertical), "=r"(extent) : "0"(vertical), "1"(extent));
        if (vertical < extent)
            extent = vertical;
        __asm__ ("" : "=r"(extent) : "0"(extent));
        draw->height = extent;
    }

    extent = 16;
    rgb24 = 1;
    __asm__ ("" : "=r"(extent), "=r"(rgb24) : "0"(extent), "1"(rgb24));
    strip->width = extent;
    if (mode == rgb24)
        strip->width = 24;
    component = draw->height;
    __asm__ ("" : "=r"(component) : "0"(component));
    if (component < 0)
        component += 15;
    component &= 0xfff0;
    __asm__ ("" : "=r"(component) : "0"(component));
    strip->height = component;

    rgb24 = 1;
    __asm__ ("" : "=r"(rgb24) : "0"(rgb24) : "memory");
    extent = ((const volatile uint16_t *)header)[9];
    __asm__ ("" : "=r"(extent), "=r"(rgb24) : "0"(extent), "1"(rgb24));
    if (mode == rgb24) {
        sliceWords = extent * 12;
        goto set_decoded_size;
    }
    if (0) {
exhausted:
        MovieClose();
        return MOVIE_BUFFER_TOO_SMALL;
    }
    sliceWords = extent * 8;
set_decoded_size:
    *decodedWords = sliceWords;
    __asm__ ("" : : : "memory");
    for (i = 0; i < 2; ++i) {
        uint32_t words;
        decoded[i] = buffer;
        words = *decodedWords;
        remaining -= (int32_t)(words * sizeof(*buffer));
        buffer += words;
        if (remaining < 0)
            goto exhausted;
    }

    *partialWords = header[3] * 1710;
    for (i = 0; i < count; ++i) {
        uint32_t words;
        partial[i] = buffer;
        words = *partialWords;
        remaining -= (int32_t)(words * sizeof(*buffer));
        buffer += words;
        if (remaining < 0)
            goto exhausted;
    }
    return 0;
}

/* SF3 unit: movie_movie_get_frame_from_stream | movieGetFrameFromStream */
/* SF3 retail BIN/MOVIE.OVL +0x66C (runtime 0x80146FBC). Name from the SF2
 * SYPHON.MAP counterpart movieGetFrameFromStream (same MOVIE map slot, SF3 is
 * +0x404 from SF2); data names by the SF2 movie.data layout (+0x3E0).
 * Rebuilt from SF3 retail; assembled with --expand-div like the other
 * divide-checking MOVIE routines. */
#include "movie_stream.inc"

enum { MOVIE_VIDEO_SECTOR = 0x8001, MOVIE_POLL_LIMIT = 300000 };

#ifdef SF_PS1_MATCHING
#define movieFrameLimit D_8014AF24
#define moviePreviousFrame D_8014AF28
#endif

typedef struct {
    unsigned short id;
    unsigned short type;
    unsigned short secCount;
    unsigned short nSectors;
    unsigned long frameCount;
} StHeader;

extern unsigned int gMovieFrameNumber;
extern unsigned char gMovieJustOpenedFlag;
extern unsigned char gEndOfMovieFlag;
extern unsigned int movieFrameLimit;
extern unsigned int moviePreviousFrame;
extern int StGetNext(unsigned long **addr, StHeader **header);

int movieGetFrameFromStream(unsigned long **addr, StHeader **header)
{
    unsigned int polls;
    int status;
    unsigned int frame;
    unsigned int limit = MOVIE_POLL_LIMIT;

    /* The limit is inclusive. Stop before polling for the following frame. */
    if (moviePreviousFrame == movieFrameLimit && gMovieJustOpenedFlag == 0)
        gEndOfMovieFlag = 1;
    if (gEndOfMovieFlag == 0) {
        status = 1;
        polls = 0;
        while (status == 1) {
            if (polls++ >= limit)
                break;
            status = StGetNext(addr, header);
        }
        if (status == 1 || (*header)->type != MOVIE_VIDEO_SECTOR || (*header)->secCount != 0)
            gEndOfMovieFlag = 1;
        if (gEndOfMovieFlag == 0) {
            if (gMovieJustOpenedFlag == 0) {
                frame = (*header)->frameCount;
                if (movieFrameLimit < frame || moviePreviousFrame >= frame)
                    gEndOfMovieFlag = 1;
            } else if (gEndFrameNumber > 0) {
                movieFrameLimit = gEndFrameNumber;
            } else {
                movieFrameLimit = gMovieFile->sizeBytes / ((*header)->nSectors << MOVIE_SECTOR_SHIFT);
            }
        }
    }
    if (gEndOfMovieFlag == 0)
        frame = (*header)->frameCount;
    else
        frame = 0;
    /* The caller checks gEndOfMovieFlag, not the return value, for EOF. */
    moviePreviousFrame = frame;
    gMovieFrameNumber = frame;
    return 0;
}

/* SF3 unit: movie_movie_vlcdecode_frame | movieVLCDecodeFrame */
/* SF3 retail BIN/MOVIE.OVL +0x87C. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/movie_overlay_ovlb2.c (MIT). */
#include "sf2/recovered.h"

#include "movie_status.inc"

int32_t movieVLCDecodeFrame(uint32_t *frame, uint32_t *output)
{
    extern uint32_t gPartlyDecodedDataSize_LongWords;
    extern uint32_t DecDCTBufSize(uint32_t *frame);
    extern int32_t StFreeRing(uint32_t *frame);
    extern void DecDCTvlc3(uint32_t *frame, uint32_t *output);
    if (gPartlyDecodedDataSize_LongWords < DecDCTBufSize(frame)) {
        StFreeRing(frame);
        return MOVIE_BUFFER_TOO_SMALL;
    }
    DecDCTvlc3(frame, output);
    return StFreeRing(frame) == 1 ? MOVIE_RING_RELEASE_FAILED : 0;
}

/* SF3 unit: movie_movie_start_dctdecompress_and_draw_frame | movieStartDCTDecompressAndDrawFrame */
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

/* SF3 unit: movie_movie_draw_decoded_strip_of_movie_frame | movieDrawDecodedStripOfMovieFrame */
/* SF3 retail BIN/MOVIE.OVL +0x994 (runtime 0x801472E4). Name from the SF2
 * SYPHON.MAP counterpart movieDrawDecodedStripOfMovieFrame (MOVIE map slot,
 * SF3 +0x404 from SF2), the DecDCTout callback installed by MovieOpen.
 * Rebuilt from SF3 retail; D_8014619C lies outside the MOVIE data block. */
#include "movie_rect.inc"
extern int gMovieColorMode;
extern int D_8014619C;
extern MovieRect gMovieDrawArea;
extern MovieRect gStripOfMovieDrawArea[];
extern unsigned int *gDecodedDataBuffer[];
extern int gDecodedDataBufferIndex;
extern unsigned int gDecodedDataSize_LongWords;
extern unsigned char gEndOfFrameFlag;
extern void StCdInterrupt(void);
extern void DecDCTout(unsigned int *output, unsigned int size);
extern int DrawSync(int mode);
extern int LoadImage(MovieRect *rect, unsigned int *p);

void movieDrawDecodedStripOfMovieFrame(void)
{
    if (gMovieColorMode == 1 && D_8014619C == gMovieColorMode) {
        StCdInterrupt();
        D_8014619C = 0;
    }
    if (gStripOfMovieDrawArea->x + gStripOfMovieDrawArea->w * 2 <= gMovieDrawArea.x + gMovieDrawArea.w) {
        DecDCTout(gDecodedDataBuffer[gDecodedDataBufferIndex], gDecodedDataSize_LongWords);
    } else {
        DrawSync(0);
        gEndOfFrameFlag = 1;
    }
    /* Upload the completed strip while the decoder fills the other buffer. */
    gDecodedDataBufferIndex = gDecodedDataBufferIndex == 0;
    LoadImage(gStripOfMovieDrawArea, gDecodedDataBuffer[gDecodedDataBufferIndex]);
    gStripOfMovieDrawArea->x += gStripOfMovieDrawArea->w;
}

/* SF3 unit: movie_movie_step_a_get_frame | movieStepA_GetFrame */
/* SF3 retail BIN/MOVIE.OVL +0xAB0. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/movie_overlay_ovlb2.c (MIT). */
#include "sf2/recovered.h"

#include "movie_rect.inc"

int32_t movieStepA_GetFrame(void)
{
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

/* SF3 unit: movie_movie_step_b_draw_frame | movieStepB_DrawFrame */
/* SF3 retail BIN/MOVIE.OVL +0xBE8. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/movie_overlay_ovlb2.c (MIT). */
#include "sf2/recovered.h"

#include "movie_rect.inc"

int32_t movieStepB_DrawFrame(void)
{
    MovieRect clip;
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

/* SF3 unit: movie_double_decode_buffers | MovieSetDoubleDecodeBuffers */
#include "sf3/recovered.h"

extern int32_t gNumDecodingBuffers;

int32_t MovieSetDoubleDecodeBuffers(uint8_t requested)
{
    if (requested == 1)
        gNumDecodingBuffers = 2;
    else
        gNumDecodingBuffers = 1;
    return 1;
}

/* SF3 unit: movie_stream_buffer | MovieSetStreamBufferNumSectors */
#include "sf3/recovered.h"

extern int32_t movieStreamBufferSectorCount;

int32_t MovieSetStreamBufferNumSectors(int32_t sector_count)
{
    movieStreamBufferSectorCount = sector_count;
    return 0;
}

/* SF3 unit: movie_open | MovieOpen */
/* SF3 retail BIN/MOVIE.OVL +0xD10 (runtime 0x80147660). Named MovieOpen by
 * the existing SF3 caller symbol tables (config); SF2 MovieOpen is a 624-byte
 * relative, so this body is rebuilt from SF3 retail rather than ported.
 * Data names follow the SF2 movie.data layout (+0x3E0). */
#include "movie_stream.inc"

#include "movie_status.inc"

extern MovieStream gMovieFileFake;
extern int gMovieMinXOnScreen, gMovieMinYOnScreen;
extern int gEndOfMovieCallbackFunction, gUserSpecifiedBufferRemaining;
extern int gUserSpecifiedBufferSizeRemaining;
extern int gRingBuffer, gRingBufferNumSectors, gPartlyDecodedDataBufferIndex;
extern unsigned char gMovieOpenFlag;
extern char gMovieJustOpenedFlag, gStartOfMovieFlag, gEndOfFrameFlag;
extern char gEndOfMovieFlag, gPauseFlag, gMustStartStreamingFlag;
extern int gMovieColorMode;

extern void CdIntToPos(int i, CdlLOC *p);
extern int MovieClose(void);
extern void StClearRing(void);
extern void DecDCTReset(int mode);
extern void DecDCToutCallback(void (*fn)());
extern void movieDrawDecodedStripOfMovieFrame();
extern void DecDCTvlcBuild3(void);
extern void EGSDeviceGraphicsGetColorMode(int *mode);
extern void StSetStream(int mode, int start, int end, int func1, int func2);
extern void StSetRing(int buffer, int sectors);

int MovieOpen(int startSector, int endSector, int minX, int minY, int endFrame,
    int callback, int buffer, int bufferSize)
{
    int closeResult;
    int bufferStart;

    gMovieFile = &gMovieFileFake;
    CdIntToPos(startSector, &gMovieFileFake.loc);
    CdIntToPos(startSector, &gMovieFileFake.startLoc);
    gMovieFileFake.endSector = endSector;
    gMovieFileFake.sizeBytes = (endSector - startSector) << MOVIE_SECTOR_SHIFT;
    if (minX < 0 || minY < 0)
        return 1;
    if (gMovieOpenFlag != 0) {
        closeResult = MovieClose();
        if (closeResult != 0) {
            MovieClose();
            return closeResult;
        }
    }
    gMovieMinXOnScreen = minX;
    gMovieMinYOnScreen = minY;
    gEndFrameNumber = endFrame;
    if (endFrame <= 0)
        gEndFrameNumber = -1;
    gEndOfMovieCallbackFunction = callback;
    gUserSpecifiedBufferRemaining = buffer;
    gUserSpecifiedBufferSizeRemaining = bufferSize;
    gPartlyDecodedDataBufferIndex = 0;
    gMovieJustOpenedFlag = 1;
    gStartOfMovieFlag = 1;
    gEndOfFrameFlag = 1;
    gEndOfMovieFlag = 0;
    gPauseFlag = 0;
    gMustStartStreamingFlag = 1;
    EGSDeviceGraphicsGetColorMode(&gMovieColorMode);
    DecDCTvlcBuild3();
    bufferStart = gUserSpecifiedBufferRemaining;
    gRingBuffer = bufferStart;
    gUserSpecifiedBufferRemaining = bufferStart + (gRingBufferNumSectors << MOVIE_SECTOR_SHIFT);
    gUserSpecifiedBufferSizeRemaining -= gRingBufferNumSectors << MOVIE_SECTOR_SHIFT;
    if (gUserSpecifiedBufferSizeRemaining < 0) {
        MovieClose();
        return MOVIE_BUFFER_TOO_SMALL;
    }
    StSetRing(bufferStart, gRingBufferNumSectors);
    StClearRing();
    StSetStream(gMovieColorMode == 1, 1, gEndFrameNumber, 0, 0);
    DecDCTReset(0);
    DecDCToutCallback(movieDrawDecodedStripOfMovieFrame);
    gMovieOpenFlag = 1;
    return 0;
}

/* SF3 unit: movie_resync | MovieResync */
#include "sf3/recovered.h"

/* Target name is descriptive; its JAL address is decoded from retail bytes. */
extern void movieResyncStream(void);

void MovieResync(void)
{
    movieResyncStream();
}

/* SF3 unit: movie_rewind | MovieRewind */
#include "sf3/recovered.h"
#include "movie_status.inc"

/* MovieOpen initializes these same flags. Retain the rewind object's
 * relocation names in both US and PAL builds. */
#ifdef SF_PS1_MATCHING
#define gStartOfMovieFlag movieFlag19
#define gEndOfFrameFlag movieFlag1A
#define gEndOfMovieFlag movieFlag1B
#define gPauseFlag movieFlag1C
#define gMustStartStreamingFlag movieFlag1E
#define MovieClose movieRewindComplete
#endif

extern uint8_t movieOpenFlag;
extern uint32_t movieStateWord;
extern uint8_t gStartOfMovieFlag;
extern uint8_t gEndOfFrameFlag;
extern uint8_t gEndOfMovieFlag;
extern uint8_t gPauseFlag;
extern uint8_t gMustStartStreamingFlag;
extern int32_t movieRewindStream(uint32_t state);
extern void movieClearDecoder(uint32_t mode);
extern int32_t MovieClose(void);

int32_t MovieRewind(void)
{
    int32_t result;
    if (!movieOpenFlag)
        return MOVIE_NOT_OPEN;

    gStartOfMovieFlag = 1;
    gEndOfFrameFlag = 1;
    gEndOfMovieFlag = 0;
    gPauseFlag = 0;
    gMustStartStreamingFlag = 1;
    result = movieRewindStream(movieStateWord);
    if (result) {
        MovieClose();
        return result;
    }
    movieClearDecoder(0);
    return 0;
}

/* SF3 unit: movie_movie_play_next_frame | MoviePlayNextFrame */
/* SF3 retail BIN/MOVIE.OVL +0x1010. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/movie_overlay_ovlb5.c (MIT). */
#include "sf2/recovered.h"

#include "movie_status.inc"

int32_t MoviePlayNextFrame(void)
{
    enum { MOVIE_START_ATTEMPTS = 10 };
    struct MovieCdErrorText {
        char text[7];
    };
    extern uint8_t gMovieOpenFlag;
    extern uint8_t gMustStartStreamingFlag;
    extern uint8_t gPauseFlag;
    extern uint8_t gStartOfMovieFlag;
    extern uint8_t gEndOfMovieFlag;
    extern uint8_t gMovieJustOpenedFlag;
    extern uint8_t gLoopFlag;
    extern SfAddress gEndOfMovieCallbackFunction;
    extern SfAddress gMovieFile;
    extern const struct MovieCdErrorText movieCdErrorText;
    extern int32_t movieStartStreaming(void);
    extern int32_t movieResetStreaming(SfAddress file);
    extern int32_t movieStepA_GetFrame(void);
    extern int32_t movieStepB_DrawFrame(void);
    extern int32_t MovieWaitTillFinishDrawFrame(void);
    extern int32_t MovieRewind(void);
    extern int32_t MoviePause(void);
    extern void MovieClose(void);
    extern void SysStopMovie(void);
    int32_t result;
    int32_t tries;
    if (!gMovieOpenFlag)
        return MOVIE_NOT_OPEN;
    if (gMustStartStreamingFlag && !gPauseFlag) {
        result = movieStartStreaming();
        if (result)
            goto close;
        gMustStartStreamingFlag = 0;
    }
    if (gStartOfMovieFlag && !gPauseFlag) {
        for (tries = 0; tries < MOVIE_START_ATTEMPTS; tries++) {
            gEndOfMovieFlag = 0;
            result = movieStepA_GetFrame();
            if (result)
                goto close;
            if (!gEndOfMovieFlag)
                goto started;
            result = movieResetStreaming(gMovieFile);
            if (result)
                goto close;
            result = movieStartStreaming();
            if (result)
                goto close;
            if (!gEndOfMovieFlag)
                goto started;
        }
        MovieClose();
        SysStopMovie();
        *(struct MovieCdErrorText *)cdError = movieCdErrorText;
        /* Retail still clears the startup flags and enters the draw step. */
started:
        gStartOfMovieFlag = 0;
        gMovieJustOpenedFlag = 0;
    }
    result = movieStepB_DrawFrame();
    if (result)
        goto close;
    if (!gPauseFlag) {
        result = movieStepA_GetFrame();
        if (result)
            goto close;
    }
    result = MovieWaitTillFinishDrawFrame();
    if (result)
        goto close;
    if (!gEndOfMovieFlag)
        return 0;
    result = MovieWaitTillFinishDrawFrame();
    if (result)
        goto close;
    result = MovieRewind();
    if (result)
        goto close;
    if (!gLoopFlag) {
        result = MoviePause();
        if (result)
            goto close;
    }
    gEndOfMovieFlag = 0;
    if (gEndOfMovieCallbackFunction && !gLoopFlag) {
        gEndOfMovieCallbackFunction = 0;
        MovieClose();
    }
    return 0;
close:
    MovieClose();
    return result;
}

/* SF3 unit: movie_wait_till_finish_draw_frame | MovieWaitTillFinishDrawFrame */
#include "sf3/recovered.h"

#include "movie_status.inc"

/* SF2 SYPHON.MAP name by position and size, immediately before MoviePause.
 * Retail MOVIE +0x129C checks the flag again after the delay, not inside it. */

extern uint8_t movieOpenFlag;
extern uint8_t gEndOfFrameFlag;

int32_t MovieWaitTillFinishDrawFrame(void)
{
    uint32_t count = 0;
    uint32_t limit;
    int32_t done;

    if (movieOpenFlag == 0)
        return MOVIE_NOT_OPEN;
    if (gEndOfFrameFlag == 0) {
        limit = 1000000;
        done = 0;
        while (!done) {
            if (count++ > limit)
                break;
        }
        if (gEndOfFrameFlag == 0)
            gEndOfFrameFlag = 1;
    }
    return 0;
}

/* SF3 unit: movie_pause | MoviePause */
#include "sf3/recovered.h"
#include "movie_status.inc"

#ifdef SF_PS1_MATCHING
#define gEndFrameNumber movieStreamWord
#define EGSFileStreamPause moviePauseDisplay
#define StSetMask moviePauseStream
#define StClearRing movieSyncStream
#endif

extern uint8_t movieOpenFlag;
extern uint8_t moviePausedFlag;
extern int32_t gEndFrameNumber;
extern int32_t EGSFileStreamPause(int32_t mode);
extern void StSetMask(int32_t mode, int32_t start, int32_t endFrame);
extern void StClearRing(void);

int32_t MoviePause(void)
{
    if (!movieOpenFlag)
        return MOVIE_NOT_OPEN;
    if (moviePausedFlag)
        return 0;
    EGSFileStreamPause(1);
    StSetMask(1, 0, gEndFrameNumber);
    StClearRing();
    moviePausedFlag = 1;
    return 0;
}

/* SF3 unit: movie_close | MovieClose */
#include "sf3/recovered.h"

extern uint8_t movieOpenFlag;
extern uint8_t movieState[];
extern void movieStopInput(void);
extern void movieStopStream(void);
extern void movieClearDecoder(uint32_t mode);
extern void movieClearOutput(uint32_t mode);
extern void movieFreeState(uint8_t *state);

int32_t MovieClose(void)
{
    if (movieOpenFlag) {
        movieStopInput();
        movieStopStream();
        movieClearDecoder(0);
        movieClearOutput(0);
        movieFreeState(movieState);
        movieOpenFlag = 0;
    }
    return 0;
}

/* SF3 unit: movie_movie_get_pointed_word_guess | movieGetPointedWordGuess */
/* SF3 retail BIN/MOVIE.OVL +0x1824, verified SDK LIBPRESS text +0x5F4.
 * This C view describes the unnamed status helper. USA progress attributes
 * its bytes to the retained SDK export span. The function label is authored. */
#include "sf2/recovered.h"

extern int32_t *moviePointer_8014B074;

int32_t movieGetPointedWordGuess(void)
{
    return *moviePointer_8014B074;
}

