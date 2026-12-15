#include "sf2/recovered.h"

void iSysStartMovie(void)
{
    extern uint8_t sf3_heap_origin[];
    extern int32_t gSystemStateWord __asm__("gSystemState");
    extern struct {
        uint8_t index;
        uint8_t unknown_01;
        uint8_t color24;
        uint8_t playing;
        uint8_t unknown_04[4];
        int16_t width;
        int16_t height;
        uint8_t unknown_0c[8];
        int32_t frame_size;
    } gMovieInfo;
    extern uint8_t gMovieCount;
    extern int32_t gMovieStartSector[];
    extern int32_t gMovieEndSector[];
    extern int32_t MovieSetStreamBufferNumSectors(int32_t sectors);
    extern int32_t MovieSetDoubleDecodeBuffers(uint8_t enable);
    extern int32_t MovieOpen(int32_t start, int32_t end, int32_t min_x, int32_t min_y,
                             int32_t end_frame, int32_t callback, int32_t buffer, int32_t buffer_size);
    extern void SysPlayMovieCB(void);
    uint8_t *buffer = sf3_heap_origin;
    int32_t result;

    if (gSystemStateWord == 9)
        SysStatePop();
    MovieSetStreamBufferNumSectors(25);
    MovieSetDoubleDecodeBuffers(0);
    if (gMovieInfo.color24)
        EGSDeviceGraphicsSetColorMode(1);
    if (gMovieInfo.height)
        gMovieInfo.frame_size = 0x20f58;
    else
        gMovieInfo.frame_size = 0x25d78;
    if (gMovieInfo.index >= gMovieCount)
        result = 5;
    else
        result = MovieOpen(gMovieStartSector[gMovieInfo.index], gMovieEndSector[gMovieInfo.index],
                           gMovieInfo.width, gMovieInfo.height, -1, (int32_t)(uintptr_t)SysStopMovie,
                           (int32_t)(uintptr_t)buffer,
                           gMovieInfo.frame_size);
    if (result == 0) {
        SysPlayMovieCB();
    } else {
        gMovieInfo.playing = 0;
        if (gSystemStateWord == 3)
            SysStatePop();
        SysStopMovie();
    }
}


