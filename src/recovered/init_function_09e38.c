/* SF3 INIT +0x9E38: ported from SF2 src/recovered/overlay_sweep_round11.c (init_09CB0) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8011F1E0->D_80121F14, D_80136BB4->D_8013A748, D_80158BB0->D_8015EC24, D_80158BC4->D_8015EC38, D_80158BC8->D_8015EC3C, sf_func_800A3B90->InitStreamRequests. */
#include "sf2/recovered.h"

/* InitFunction_09E38: Clears the texture page map and, for each of the two level texture files found on CD, fills the VRAM map with their sector positions. */
void InitFunction_09E38(void)
{
    extern int16_t D_80121F14;
    extern void InitStreamRequests(void);
    extern int sprintf(char *, const char *, ...);
    extern SfCdFileInfo *EGSFileSearchCD(SfCdFileInfo *entry, const char *name);
    extern int32_t CdPosToInt(const uint8_t *position);
    extern uint8_t *CdIntToPos(int32_t sector, uint8_t *position);
    extern char *gLevelNames[];
    extern int16_t gSysInfo;
    extern uint8_t gTexturePageMap[2][32];
    extern uint8_t gVRAMMap[2][33][16];
    extern char D_8013A748[];
    extern char D_8015EC24[];
    extern char D_8015EC38[];
    extern char D_8015EC3C[];
    SfCdFileInfo file;
    int32_t row, i, sector;
    SfCdFileInfo *found;
    char *suffix;

    D_80121F14 = 0;
    InitStreamRequests();
    for (row = 0; row < 2; row++) {
        for (i = 31; i >= 0; i--)
            gTexturePageMap[row][i] = 0;
        sprintf(D_8013A748, D_8015EC24, gLevelNames[gSysInfo], row ? D_8015EC38 : D_8015EC3C);
        found = EGSFileSearchCD(&file, D_8013A748);
        if (found) {
            D_80121F14++;
            sector = CdPosToInt((const uint8_t *)found) + 1;
            for (i = 0; i < 33; i++) {
                int32_t s = sector + i * 16;
                uint8_t *e = gVRAMMap[row][i];
                *(int32_t *)e = 0;
                CdIntToPos(s, e + 4);
                e[9] = i;
                e[10] = i;
            }
        }
    }
}
