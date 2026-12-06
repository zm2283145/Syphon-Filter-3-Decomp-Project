/* SF3 MAIN 0x80074394: ported from SF2 src/recovered/sf2_sweep_round10.c (ParticleSparkShower) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 raises the burst origin on level 4 only (SF2: levels 15-17); the point-source light record is relinked to 0x80136974.
 * Renamed SF2-address labels: D_8010A850->D_8010D550, D_80133374->D_80136998, D_80133350->D_80136974. */
#include "sf2/recovered.h"

/* ParticleSparkShower: Emits a spark shower burst with a fading point-source light at the impact position. */
uint8_t *ParticleSparkShower(uint8_t *gobj, int32_t mask, int32_t color) {
    typedef struct { int32_t w[4]; } SfDir;
    typedef struct { int32_t on; uint8_t pad04[0x28]; SfFrame *frame; } SfPtSrc;
    extern SfDir D_8010D550;
    extern int16_t gSysInfo[];
    extern int16_t gTaserGobjID[];
    extern int32_t particleInitFlag;
    extern int32_t D_80136998[];
    extern int32_t mPointSrcLights[];
    extern SfPtSrc D_80136974;
    extern int32_t ParticleFindFloor();
    extern void ParticleInitEmitterMask();
    extern void ParticleInitEmitterPoint();
    extern void ParticleInitLifeColorFade();
    extern void ParticleInitDirection();
    extern uint8_t *ParticleStart();
    SfDir dir;
    int32_t n;
    int32_t floor;
    uint8_t *p;

    dir = D_8010D550;
    n = (rand() & 7) + 1;
    if (gSysInfo[0] == 4) {
        floor = ParticleFindFloor(*(int32_t *)(gobj + 4) - 320);
    } else {
        floor = ParticleFindFloor(*(int32_t *)(gobj + 4));
    }
    if (mask != 0) {
        ParticleInitEmitterMask(gobj, mask);
    } else {
        ParticleInitEmitterPoint(gobj);
    }
    ParticleInitLifeColorFade((rand() & 7) + 6, color);
    particleInitFlag = 0x850;
    ParticleInitDirection(&dir, ((rand() & 3) << 15) | 0x7FFF, 0);
    p = ParticleStart(n, 7, 1);
    if (gTaserGobjID[0] < 0) {
        EGSFrameSetPosition(D_80136974.frame, 0, (const uint32_t *)gobj);
        if (D_80136974.on == 0 || D_80136998[0] < n * 32) {
            D_80136998[0] = n * 32;
            EGSDisplayPointSourceParams((uint8_t *)&D_80136974, 500, (((n * 32) << 16) + ((n * 16) << 8)) + (n * 16));
            if (D_80136974.on == 0) {
                EGSDisplayPointSourceOn((uint32_t *)&D_80136974);
                mPointSrcLights[0] = 1;
            }
        }
    }
    if (p != 0) {
        p[0x2E] = 20;
        *(int16_t *)(p + 0x26) = floor;
    }
    return p;
}
