/* SF3 unit: particle_display_poly_flat4 | ParticleDisplayPolyFlat4 */
/* PAL adaptation of src/recovered/particle_display_poly_flat4.c. Address notes below refer to US. */
/* SF3 MAIN 0x80077ED0: ported from SF2 src/recovered/sf2_sweep_round33.c (ParticleDisplayPolyFlat4) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 keeps the particle list link at +0x1C (SF2: +0xC), as in SF3 ParticleUpdateShell.
 * Renamed SF2-address labels: D_80114C98->D_80117A00. */
#include "sf2/recovered.h"

/* Bulk sweep round 33: MAIN routines authored from the retail control flow. Each is compiled with
 * gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest records any
 * assembler flags. */

/* ParticleDisplayPolyFlat4: Projects a flat four-point particle group to the screen, derives a
 * screen-space scale from the group's height above its origin, then sizes, fogs and depth-sorts
 * each particle sprite (fading it over its life by the group's mode) and adds or removes the polys
 * when the group comes into or leaves view.
 * Register hints: retail keeps the scale in $s3 and the first projected top in $v0; the two local
 * register-variable hints (scale -> $19, top -> $2) reproduce that allocation and emit no
 * instructions. */
void ParticleDisplayPolyFlat4(uint8_t *group)
{
    typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } SfPfVec;
    typedef struct { int16_t m[3][3]; int32_t t[3]; } SfPfMatrix;
    typedef struct { uint32_t tag; int16_t x; int16_t y; uint8_t pad08[12]; uint8_t r; uint8_t g; uint8_t b; uint8_t pad17[5]; int16_t w; int16_t h; uint8_t pad20[4]; int32_t depth; } SfPfSprite;
    typedef struct SfPfParticle { uint8_t pad00[28]; struct SfPfParticle *next; uint8_t pad20[6]; int16_t age; uint8_t pad28[1]; uint8_t cam; uint8_t pad2a[6]; SfPfSprite sprite; uint8_t pad58[12]; int16_t life; } SfPfParticle;
    typedef struct { uint8_t pad00[4]; uint32_t mode; uint8_t pad08[2]; uint8_t size; uint8_t pad0b; } SfPfDef;
    typedef struct { int16_t *matrix; uint8_t pad04[2]; uint8_t flags; } SfPfCamera;
    extern SfPfCamera *sfPfCamera __asm__("camera");
    extern SfPfDef sfPfDefs[] __asm__("D_80117A00");
    extern uint8_t sfPfP2Flag __asm__("player2UpdateFlag");
    extern uint8_t *sfPfCam2 __asm__("camera2Particle");
    extern int16_t sfPfPosition[] __asm__("POSITION");
    extern int16_t sfPfCos[] __asm__("cosTable");
    extern void ParticleTransformWorldToScreen(void *world, SfPfVec *screen);
    extern void particleDeletePoly(SfPfParticle *p, int32_t mode);
    extern void particleAddPoly(SfPfParticle *p, int32_t mode);
    extern void ParticleFree(uint8_t *group, SfPfParticle *p, SfPfParticle *prev);
    extern void EGSDisplayFogSprite(SfPfSprite *sprite, int32_t z);
    extern void particleUpdateSpriteCamera2(SfPfParticle *p);
    auto inline int16_t originX(void) { return sfPfPosition[0] - 0xC0; }
    auto inline int16_t originY(void) { return sfPfPosition[1] - 0x7f; }
    auto inline int16_t screenY(int32_t y) { y = -y; return y - originY(); }
    SfPfVec screen;
    SfPfVec pos;
    SfPfVec up;
    SfPfMatrix m;
    SfPfParticle *p;
    SfPfParticle *prev;
    SfPfSprite *sprite;
    SfPfDef *def;
    int16_t *mat;
    int32_t height;
    uint8_t infrared;
    int32_t added;
    register int32_t scale __asm__("$19");
    int32_t size;
    int32_t fog;
    int32_t depth;
    uint32_t idx;
    int32_t bias;
    int32_t sum;
    uint32_t mode;
    register int32_t top __asm__("$2");

    p = *(SfPfParticle **)group;
    idx = group[0x32];
    height = group[0x2B];
    mat = sfPfCamera->matrix;
    infrared = sfPfCamera->flags & 0x10;
    m.m[0][0] = mat[0];
    m.m[0][1] = -mat[1];
    m.m[0][2] = mat[2];
    m.m[1][0] = -mat[3];
    m.m[1][1] = mat[4];
    m.m[1][2] = -mat[5];
    m.m[2][0] = mat[6];
    m.m[2][1] = -mat[7];
    m.m[2][2] = mat[8];
    prev = 0;
    added = 0;
    up.x = m.m[0][1];
    up.y = m.m[1][1];
    up.z = m.m[2][1];
    pos.x = *(int16_t *)(group + 0xC) + ((up.x * height) >> 8);
    pos.y = *(int16_t *)(group + 0xE) + ((up.y * height) >> 8);
    pos.z = *(int16_t *)(group + 0x10) + ((up.z * height) >> 8);
    def = &sfPfDefs[idx];
    ParticleTransformWorldToScreen(&pos, &screen);
    scale = 0;
    if (screen.z > 0 && ((uint32_t)(screen.x + 0xFF) < 0x1FF || (*(uint32_t *)(group + 8) & 0x80000))) {
        scale = screen.y;
        pos.x = *(int16_t *)(group + 0xC);
        pos.y = *(int16_t *)(group + 0xE);
        pos.z = *(int16_t *)(group + 0x10);
        ParticleTransformWorldToScreen(&pos, &screen);
        if (screen.y >= scale) {
            scale = 0;
        } else {
            top = scale - screen.y;
            scale = top << 6;
            if (scale > 0x7FFF)
                scale = 0x7FFF;
        }
    }
    if (group[0x2D] == 0) {
        if (scale != 0) {
            added = 1;
            group[0x2D] = 1;
        }
    } else if (scale == 0 && !gMultiPlayerFlag) {
        for (p = *(SfPfParticle **)group; p != 0; p = p->next)
            particleDeletePoly(p, 1);
        group[0x2D] = 0;
        return;
    }
    for (; p != 0; p = p->next) {
        sprite = &p->sprite;
        if (sfPfP2Flag)
            sprite = (SfPfSprite *)(sfPfCam2 + p->cam * 96 + 4);
        sprite->tag |= 0x80000000;
        if (scale != 0) {
            ParticleTransformWorldToScreen(p, &screen);
            if (screen.z < 0x1F) {
                if (*(int16_t *)(group + 0x28) < 0 && !(*(uint32_t *)(group + 8) & 0x1000000)) {
                    ParticleFree(group, p, prev);
                    goto next;
                }
            } else {
                size = (scale * def->size) >> 4;
                sprite->x = screen.x - originX();
                sprite->y = screenY(screen.y);
                mode = def->mode & 3;
                fog = 0;
                if (mode == 2)
                    size = ((size * -sfPfCos[((((p->life - p->age) << 11) / p->life + 0x400) >> 7) & 0x1F]) >> 12) + (scale >> 2);
                else if (mode == 0)
                    size = size * (p->life - p->age) / p->life + (scale >> 1);
                else if (mode == 1)
                    size = size * (p->age + 1) / p->life;
                sprite->w = size;
                sprite->h = size;
                if (screen.z < 0x200)
                    fog = 16 - (screen.z >> 5);
                depth = ((screen.z >> 2) - (screen.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16)) + fog;
                if (depth < 0)
                    depth = 0;
                sprite->depth = depth;
                sprite->tag &= 0x7FFFFFFF;
                if (infrared) {
                    sum = sprite->r + sprite->g + sprite->b;
                    sprite->r = 0;
                    sprite->b = 0;
                    sprite->g = sum >> 2;
                }
                if (*(uint32_t *)(group + 8) & 0x400000)
                    EGSDisplayFogSprite(sprite, screen.z);
            }
        }
        prev = p;
    next:
        if (gMultiPlayerFlag && !sfPfP2Flag)
            particleUpdateSpriteCamera2(p);
    }
    if (added && !gMultiPlayerFlag) {
        for (p = *(SfPfParticle **)group; p != 0; p = p->next)
            particleAddPoly(p, 1);
    }
}

/* EGSDisplayCalculateHMDTerrainLighting: Averages the colour of every terrain light box that
 * contains the object's frame position (X/Z inside the box bounds, light flag 0x1000000 set) and
 * writes the average, scaled by 16, to the output triple; writes zero when no light contributes. */
int32_t EGSDisplayCalculateHMDTerrainLighting(uint8_t *node, uint8_t *obj, int16_t *out);


/* iMovementGobjGetIntendedXZMoveDir: Copies the gobj's intended move direction from its movement
 * controller (+0x158 -> +0x28); when that is zero, falls back to the frame's facing column with Y
 * negated. A direction with a vertical component is flattened to the XZ plane and renormalised. */
void iMovementGobjGetIntendedXZMoveDir(uint8_t *obj, uint8_t *ctl, int32_t *v);

