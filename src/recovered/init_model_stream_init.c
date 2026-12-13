/* SF3 INIT +0xE858: ported from SF2 src/recovered/overlay_sweep_round32.c (ModelStreamInit) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8011F328->D_80122070, D_8011F9E8->D_80122744, D_8013BF10->D_80140710, D_8013BF04->D_80140704, D_80158D54->D_8015EDB0. */
#include "sf2/recovered.h"

/* Bulk sweep round 32: INIT overlay routine. Compiled with gcc-2.7.2-psx and checked against its retail
 * INIT.OVL offset and SHA-256. */

/* ModelStreamInit: Opens the level model hog for streaming, reads its directory, allocates the HMD cache and records each model block header. */
void ModelStreamInit(int32_t count) {
    extern int32_t D_80140710;
    extern SfHogSectorHeaderView *gModelStreamHeader;
    extern SfHog D_80122744;
    extern char D_8015EDB0[];
    extern int16_t gSysInfo;
    extern char *gLevelNames[];
    extern SfAddress D_80122070;
    extern SfAddress gModelHogs[];
    extern uint8_t gModelHeaders[][0x28];
    extern int32_t D_80140704;
    extern void EGSAnimCreateHMDCache(void *, int32_t *, int32_t);
    char name[40];
    SfAddress block;
    SfHogSectorHeaderView *dir;
    int32_t i;
    int32_t n;
    SfAddress *file;
    if ((int16_t)gHMDVertTriplets < 100) gHMDVertTriplets = 100;
    D_80140710 = 0;
    D_80122744.header = (SfAddress)(gModelStreamHeader = (SfHogSectorHeaderView *)EGSMemMalloc(0x80));
    dir = (SfHogSectorHeaderView *)EGSMemMalloc(0x800);
    sprintf(name, D_8015EDB0, gLevelNames[gSysInfo]);
    file = &D_80122070;
    EGSFileOpen(name, file);
    EGSFileReadHogDirectory((SfFileSlot *)D_80122070, dir);
    EGSFileClose(file);
    EGSMiscMemcpy(gModelStreamHeader, dir, 0x20);
    OpenHogForStreaming(name, gModelStreamHeader);
    EGSMemFree((SfAddress)dir);
    for (i = 0; i < count; i++) {
        gModelHogs[i] = EGSMemMalloc(0x4000);
        EGSAnimCreateHMDCache(gModelHeaders[i], &D_80140704, 5);
    }
    n = EGSHogGetBlockCount(&D_80122744);
    for (i = 0; i < n; i++) {
        EGSHogGetBlockName(&D_80122744, i, &block);
    }
}
