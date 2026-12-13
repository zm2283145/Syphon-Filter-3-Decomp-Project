/* SF3 retail BIN/MOVIE.OVL +0x66C (runtime 0x80146FBC). Name from the SF2
 * SYPHON.MAP counterpart movieGetFrameFromStream (same MOVIE map slot, SF3 is
 * +0x404 from SF2); data names by the SF2 movie.data layout (+0x3E0).
 * Rebuilt from SF3 retail; assembled with --expand-div like the other
 * divide-checking MOVIE routines. */
typedef struct {
    unsigned short id;
    unsigned short type;
    unsigned short secCount;
    unsigned short nSectors;
    unsigned long frameCount;
} StHeader;

typedef struct {
    unsigned char loc[4];
    unsigned int size;
    int end;
    unsigned char startLoc[4];
} MovieStream;

extern MovieStream *gMovieFile;
extern int gEndFrameNumber;
extern unsigned int gMovieFrameNumber;
extern unsigned char gMovieJustOpenedFlag;
extern unsigned char gEndOfMovieFlag;
extern unsigned int D_8014AF24;
extern unsigned int D_8014AF28;
extern int StGetNext(unsigned long **addr, StHeader **header);

int movieGetFrameFromStream(unsigned long **addr, StHeader **header)
{
    unsigned int i;
    int r;
    unsigned int frame;
    unsigned int limit = 300000;

    if (D_8014AF28 == D_8014AF24 && gMovieJustOpenedFlag == 0)
        gEndOfMovieFlag = 1;
    if (gEndOfMovieFlag == 0) {
        r = 1;
        i = 0;
        while (r == 1) {
            if (i++ >= limit)
                break;
            r = StGetNext(addr, header);
        }
        if (r == 1 || (*header)->type != 0x8001 || (*header)->secCount != 0)
            gEndOfMovieFlag = 1;
        if (gEndOfMovieFlag == 0) {
            if (gMovieJustOpenedFlag == 0) {
                frame = (*header)->frameCount;
                if (D_8014AF24 < frame || D_8014AF28 >= frame)
                    gEndOfMovieFlag = 1;
            } else if (gEndFrameNumber > 0) {
                D_8014AF24 = gEndFrameNumber;
            } else {
                D_8014AF24 = gMovieFile->size / ((*header)->nSectors << 11);
            }
        }
    }
    if (gEndOfMovieFlag == 0)
        frame = (*header)->frameCount;
    else
        frame = 0;
    D_8014AF28 = frame;
    gMovieFrameNumber = frame;
    return 0;
}
