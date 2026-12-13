/* SF3 retail BIN/MOVIE.OVL +0xD10 (runtime 0x80147660). Named MovieOpen by
 * the existing SF3 caller symbol tables (config); SF2 MovieOpen is a 624-byte
 * relative, so this body is rebuilt from SF3 retail rather than ported.
 * Data names follow the SF2 movie.data layout (+0x3E0). */
typedef struct { unsigned char minute, second, sector, track; } CdlLOC;

typedef struct {
    CdlLOC loc;
    int size;
    int end;
    CdlLOC startLoc;
} MovieStream;

extern MovieStream gMovieFileFake;
extern MovieStream *gMovieFile;
extern int gMovieMinXOnScreen, gMovieMinYOnScreen, gEndFrameNumber;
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
    int r;
    int pos;

    gMovieFile = &gMovieFileFake;
    CdIntToPos(startSector, &gMovieFileFake.loc);
    CdIntToPos(startSector, &gMovieFileFake.startLoc);
    gMovieFileFake.end = endSector;
    gMovieFileFake.size = (endSector - startSector) << 11;
    if (minX < 0 || minY < 0)
        return 1;
    if (gMovieOpenFlag != 0) {
        r = MovieClose();
        if (r != 0) {
            MovieClose();
            return r;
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
    pos = gUserSpecifiedBufferRemaining;
    gRingBuffer = pos;
    gUserSpecifiedBufferRemaining = pos + (gRingBufferNumSectors << 11);
    gUserSpecifiedBufferSizeRemaining -= gRingBufferNumSectors << 11;
    if (gUserSpecifiedBufferSizeRemaining < 0) {
        MovieClose();
        return 0x1F;
    }
    StSetRing(pos, gRingBufferNumSectors);
    StClearRing();
    StSetStream(gMovieColorMode == 1, 1, gEndFrameNumber, 0, 0);
    DecDCTReset(0);
    DecDCToutCallback(movieDrawDecodedStripOfMovieFrame);
    gMovieOpenFlag = 1;
    return 0;
}
