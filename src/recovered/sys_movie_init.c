#include "sf3/recovered.h"

/* SysMovieInit: name from the SF2 prototype SYPHON.MAP (positional between iSysStartMovie and
 * SysPlayMovie). Opens the language's movie file, reads its sector header and builds the start /
 * end sector table (2336-byte XA sectors rounded up to 2048-byte CD sectors), at most 27 movies.
 * Returns 0, the open error, or 41 when no language is set. Language/file-table names are
 * guesses. */
typedef struct {
    int32_t pad0;
    int32_t count;
    int32_t table;
} MovieFileHeader;

extern int8_t gLanguage[];            /* guess */
extern char *gMovieFileNames[];       /* guess */
extern uint8_t gMovieCount;
extern int32_t gMovieStartSector[];
extern int32_t gMovieEndSector[];

int SysMovieInit(void)
{
    uint8_t buffer[2048];
    MovieFileHeader *header = (MovieFileHeader *)buffer;
    SfAddress file;
    int32_t result;
    int32_t base;
    int32_t *offsets;
    int32_t sector;
    int32_t offset;
    int i;

    if (gLanguage[0] < 0)
        return 41;
    result = EGSFileOpen(gMovieFileNames[gLanguage[0]], &file);
    if (result == 0) {
        base = CdPosToInt((const uint8_t *)file) + 1;
        EGSFileReadHogDirectory((SfFileSlot *)file, (SfHogSectorHeaderView *)header);
        gMovieCount = header->count;
        offsets = (int32_t *)((uint8_t *)header + header->table);
        if (gMovieCount >= 28)
            gMovieCount = 27;
        for (i = 0; i < gMovieCount; i++, offsets++) {
            offset = offsets[0];
            sector = base + offset;
            gMovieStartSector[i] = sector;
            gMovieEndSector[i] = sector + ((uint32_t)((offsets[1] - offset) * 2336 + 2047) >> 11);
        }
        EGSFileClose(&file);
    } else {
        gMovieCount = 0;
    }
    return result;
}