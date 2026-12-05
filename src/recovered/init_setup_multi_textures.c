/* SetupMultiTextures: ported from SF2 src/recovered/overlay_sweep_round10.c (SF2 INIT 0x80165FA8, 344 bytes; SF2 main 666d24b)
 * onto its normalized-shape SF3 INIT +0xD9AC twin; body unchanged. */
#include "sf2/recovered.h"

/* SetupMultiTextures: Loads the bullet, particle and lens-flare multi-texture sets into texture RAM and records their sprite records. */
uint8_t SetupMultiTextures(void *archive, int16_t count, void *list)
{
    typedef struct SfSpriteRecord44 { uint8_t bytes[44]; } SfSpriteRecord44;
    typedef struct TextureSet { int16_t count; int16_t pad; uint8_t **names; SfSpriteRecord44 *sprites; } TextureSet;
    extern TextureSet gMultiTextures[];
    extern int32_t SpriteInitTextureRam(uint32_t archive, uint32_t name, SfSpriteRecord44 *sprite);
    extern int32_t EGSTextureLoad(uint8_t *sprite);
    extern uint8_t *gBulletTextureFnames[];
    extern uint8_t *gParticleTextureFnames[];
    extern uint8_t *gLensFlareTextureFnames[];
    TextureSet *set = (TextureSet *)list;
    uint8_t ok = 1;
    int32_t i, j, n;

    gMultiTextures[0].names = gBulletTextureFnames;
    gMultiTextures[1].names = gParticleTextureFnames;
    gMultiTextures[2].names = gLensFlareTextureFnames;
    for (j = 0; j < count; j++) {
        n = set[j].count;
        for (i = 0; i < n; i++) {
            TextureSet *entry = &set[j];
            if (*entry->names[i] != 0) {
                ok = (uint8_t)SpriteInitTextureRam((uint32_t)(uintptr_t)archive, (uint32_t)(uintptr_t)entry->names[i], &entry->sprites[i]);
                if (ok) {
                    if (EGSTextureLoad((uint8_t *)&entry->sprites[i]))
                        ok = 0;
                }
            }
        }
    }
    return ok;
}
