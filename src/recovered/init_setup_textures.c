/* SF3 INIT +0x3EB8: ported from SF2 src/recovered/overlay_sweep_round8.c (SetupTextures) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_80114678->D_801173D0, D_80158B28->D_8015EB84, D_80158B3C->D_8015EB98, D_80190418->D_8018B338, func_80165FA8->SetupMultiTextures, func_80166100->SpriteCreateFootFx. */
#include "sf2/recovered.h"

/* SetupTextures: January SYPHON.MAP name. Picks the interface hog (gINTRFACEHog when name[8] is 0x49), creates and
 * loads every texture block, then runs the interface sprite setup or the two-step hog setup by level name. */
void SetupTextures(char *name) {
    extern uint8_t gINTRFACEHog[];
    extern uint8_t D_8018B338[];
    extern char D_8015EB84[];
    extern char D_8015EB98[];
    extern uint8_t D_801173D0[];
    extern void EGSTextureCreate(void *);
    extern void EGSTextureLoad(void *);
    extern void SpriteSetupInterface(SfHog *);
    extern void SetupMultiTextures(SfHog *, int32_t, void *);
    extern void SpriteCreateFootFx(SfHog *);
    uint8_t pad[0x20];
    uint32_t tex[12];
    SfHog hog;

    int32_t n, i;
    SfHog *hp;
    if ((uint8_t)name[8] == 0x49) {
        (hog).header = (SfAddress)gINTRFACEHog;
    } else {
        (hog).header = (SfAddress)D_8018B338;
    }
    hp = &hog;
    n = EGSHogGetBlockCount(hp);
    for (i = 0; i < n; i++) {
        EGSHogGetBlock(hp, i, (SfAddress *)&tex);
        EGSTextureCreate(&tex);
        EGSTextureLoad(&tex);
    }
    if (strcmp(name, D_8015EB84) == 0) {
        SpriteSetupInterface(hp);
    } else if (strcmp(name, D_8015EB98) == 0) {
        SetupMultiTextures(hp, 3, D_801173D0);
        SpriteCreateFootFx(hp);
    }
}
