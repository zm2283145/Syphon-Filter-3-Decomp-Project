enum { MOVIE_SECTOR_SHIFT = 11 };

typedef struct {
    unsigned char minute, second, sector, track;
} CdlLOC;

typedef struct {
    CdlLOC loc;
    unsigned int sizeBytes;
    int endSector;
    CdlLOC startLoc;
} MovieStream;

extern MovieStream *gMovieFile;
extern int gEndFrameNumber;
