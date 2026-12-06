/* SF3 INIT +0x3EB8: ported from SF2 src/recovered/overlay_sweep_round8.c (SetupTextures) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_80114678->D_801173D0, D_80158B28->D_8015EB84, D_80158B3C->D_8015EB98, D_80190418->D_8018B338, func_80165FA8->SetupMultiTextures, func_80166100->SpriteCreateFootFx. */
#include "sf2/recovered.h"
#include "sf3/scratchpad.h"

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

/* LevelLoadCallback (INIT +0x3FCC, 356 bytes) and iProgressSetValue (+0x4130, 104 bytes) follow SetupTextures (+0x3EB8, 276 bytes) in this source: the 736-byte .text is exactly the retail allocation 0x3EB8-0x4198. All three rows assemble with --expand-div (LevelLoadCallback's retail divide carries the break 7 trap sequence). */
/* SF3 port of SF2 src/recovered/overlay_sweep_round9.c (LevelLoadCallback, SF2 637040a). SF3 tests interface mode 14 at gInterface+0x68 (SF2: 13 at +0x64). Renamed SF2-address labels: D_8011F668->D_801223B8, D_8016888C->D_8016EB78, D_80168890->D_8016EB7C, D_8016893C->D_8016EC18, D_80169BC0->D_8016FEE0, func_8001413C->func_800142F4, func_800C26D4->func_800C54EC, func_8015CA60->iProgressSetValue. */

/* LevelLoadCallback: January SYPHON.MAP name. Per-frame loading callback: guarded by a re-entry flag, it updates text, animates the interface, draws and advances the loading bar. */
void LevelLoadCallback(void) {
    extern int32_t D_8016EC18;
    extern uint32_t D_8016EB78;
    extern int32_t D_801223B8;
    extern uint8_t *gInterface;
    extern int16_t gSysInfo;
    extern int32_t D_8016EB7C[];
    extern uint8_t D_8016FEE0[];
    extern void TextUpdate(void);
    extern void InterfaceAnimate(int32_t);
    extern void func_800C54EC(void *);
    extern void iProgressSetValue(int32_t);
    extern void func_800142F4(int32_t, int32_t);
    int32_t frames;
    if (D_8016EC18 == 0) {
        D_8016EC18 = 1;
        D_8016EB78++;
        D_801223B8++;
        TextUpdate();
        if (*(int32_t *)(gInterface + 0x68) == 0xE) {
            SF_SCRATCHPAD_CALL(InterfaceAnimate(0));
        }
        func_800C54EC(D_8016FEE0);
        frames = D_8016EB7C[gSysInfo];
        if (D_8016EB78 <= (uint32_t)(frames + 1)) {
            frames = (int32_t)(D_8016EB78 * 100) / frames;
            if (frames < 0x65) {
                iProgressSetValue(frames);
            }
        }
        SF_SCRATCHPAD_CALL(func_800142F4(1, 0x7FFFFFFF));
        D_8016EC18 = 0;
    }
}

/* iProgressSetValue: SF2 SYPHON.MAP name (after LevelLoadCallback, 104 bytes). Own reconstruction from the SF3 retail code. */
typedef struct {
    int32_t xy0;
    int32_t xy1;
    uint8_t unknown_08[16];
} InitProgressLine;

void iProgressSetValue(int32_t value)
{
    extern uint8_t *gInterface;
    extern InitProgressLine InitProgressLines_8016FA48[];
    int32_t i;
    uint16_t x;

    if (*(int32_t *)(gInterface + 104) == 9) {
        x = value - 126;
        for (i = 0; i < 5; i++) {
            InitProgressLines_8016FA48[i].xy0 = ((uint16_t)(i + 79) << 16) | 0xFF82;
            InitProgressLines_8016FA48[i].xy1 = x | ((uint16_t)(i + 79) << 16);
        }
    }
}
