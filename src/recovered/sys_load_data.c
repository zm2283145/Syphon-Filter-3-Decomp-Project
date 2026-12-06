/* SF3 MAIN 0x8002BA50: ported from SF2 src/recovered/sf2_claude_main_r6.c (SysLoadData) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_80109058->D_8010BD6C, D_80109068->D_8010BD7C. */
#include "sf2/recovered.h"

/* SysLoadData: loads a data file: when a load hog is open and no size is given it first tries SysLoadFromLoadHog; otherwise up to six tries copy the name, open it as given, from the common-path format or the current level directory, allocate a buffer of the file size when none is supplied (a negative size is a minimum), read the file and close it. Returns the size read, or 0 after six failures. Ported from the SF1 decomp (SysLoadData, counterpart_matches.c) with SF2's load-hog shortcut and file API */
int32_t SysLoadData(const char *name, void **buf, int32_t size)
{
    extern const char D_8010BD6C[16];
    extern const char D_8010BD7C[12];
    extern char *gLevelNames[];
    extern uint16_t gSysInfo[];
    extern SfAddress gLoadHogFile;
    extern int32_t SysLoadFromLoadHog(const char *name, void **buf, int32_t flag);
#define SF_SLD_SPRINTF1(out, format, a) sprintf(out, format, a)
#define SF_SLD_SPRINTF2(out, format, a, b) sprintf(out, format, a, b)
    char path[56];
    SfAddress file;
    uint32_t len;
    uint32_t nread;
    int32_t err;
    int32_t tries;

    tries = 0;
    if (gLoadHogFile != 0 && size == 0) {
        int32_t loaded = SysLoadFromLoadHog(name, buf, 1);

        if (loaded != 0) {
            return loaded;
        }
    }
retry:
    if (tries++ >= 6) {
        return 0;
    }
    strcpy(path, name);
    if (EGSFileOpen(path, &file) != 0) {
        SF_SLD_SPRINTF1(path, D_8010BD6C, name);
        if (EGSFileOpen(path, &file) != 0) {
            SF_SLD_SPRINTF2(path, D_8010BD7C, gLevelNames[(int16_t)gSysInfo[0]], name);
            if (EGSFileOpen(path, &file) != 0) {
                SysIsPaused();
                goto retry;
            }
        }
    }
    if (size < 0) {
        EGSFileGetBufferSize((const uint8_t *)(uintptr_t)file, &len);
        if (len < (uint32_t)(size < 0 ? -size : size)) {
            len = size < 0 ? -size : size;
        }
        *buf = (void *)EGSMemMalloc(len);
    } else if (size != 0) {
        len = size;
    } else {
        EGSFileGetBufferSize((const uint8_t *)(uintptr_t)file, &len);
        *buf = (void *)EGSMemMalloc(len);
    }
    if (*buf == 0) {
        EGSFileClose(&file);
        goto retry;
    }
    err = EGSFileRead((SfFileSlot *)(uintptr_t)file, *buf, len, &nread);
    EGSFileClose(&file);
    if (err != 0) {
        *buf = 0;
        goto retry;
    }
    return len;
#undef SF_SLD_SPRINTF1
#undef SF_SLD_SPRINTF2
}
