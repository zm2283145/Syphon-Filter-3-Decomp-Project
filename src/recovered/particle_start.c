#include "sf2/recovered.h"

/* SF3 0x8006FB44 (SF2 0x8006D758): ParticleStart (SF2 SYPHON.MAP name). Ported from SF2
   src/recovered/sf2_sweep_round37.c; SF3 layout shift only: the particle list link is at +0x1C
   (SF2 +0xC), as in SF3 ParticleDisplayPolyFlat and ParticleInitEffectTexture. Allocates a particle group
   (freeing up to four idle groups and retrying on failure), seeds each
   particle from the emitter globals and builds its draw primitive. The
   particle colour is a 24-bit bitfield, which reproduces retail's
   read-mask-or store. */
void *ParticleStart(int32_t count, int32_t arg1, int32_t kind)
{
    typedef struct SfPsVec { int32_t x; int32_t y; int32_t z; int32_t pad; } SfPsVec;
    typedef struct SfPsParticle {
        int32_t x; int32_t y; int32_t z; uint8_t pad0c[4]; int32_t vx; int32_t vy; int32_t vz;
        struct SfPsParticle *next; uint32_t rgb : 24; uint32_t code : 8; int16_t angle; int16_t life; int8_t spinDelta; uint8_t pad29;
        int16_t spin; int16_t half; uint8_t pad2e[2]; uint32_t prim[1];
    } SfPsParticle;
    typedef struct SfPsGroup {
        SfPsParticle *head; int32_t delta; uint32_t flags; uint8_t pad0c[24]; int16_t fade; uint16_t floorY;
        uint8_t pad28[2]; uint8_t lifeHalf; uint8_t radius; uint8_t pad2c[8]; int32_t arg1; int32_t kind;
        uint8_t pad3c[0];
    } SfPsGroup;
    typedef struct SfPsPoolEntry { SfPsParticle *head; uint8_t pad04[4]; uint32_t flags; uint8_t pad0c[48]; } SfPsPoolEntry;
    extern int rand(void);
    extern uint8_t sfPs_gMultiPlayerFlag __asm__("gMultiPlayerFlag");
    extern int32_t sfPs_particleInitLife __asm__("particleInitLife");
    extern uint32_t sfPs_particleInitColor __asm__("particleInitColor");
    extern uint32_t sfPs_particleInitColorMask __asm__("particleInitColorMask");
    extern int32_t sfPs_particleInitColorDelta __asm__("particleInitColorDelta");
    extern int32_t sfPs_emitterLineSlope __asm__("emitterLineSlope");
    extern int32_t sfPs_emitterType __asm__("emitterType");
    extern int16_t sfPs_D_8011F784 __asm__("D_8011F784");
    extern int16_t sfPs_D_8011F786 __asm__("D_8011F786");
    extern int32_t sfPs_D_8011F788 __asm__("D_8011F788");
    extern int32_t sfPs_particleInitVelMask __asm__("particleInitVelMask");
    extern int32_t sfPs_particleInitVelShift __asm__("particleInitVelShift");
    extern uint16_t sfPs_particleInitRadius __asm__("particleInitRadius");
    extern uint16_t sfPs_particleFloorY __asm__("particleFloorY");
    extern uint32_t sfPs_particleInitFlag __asm__("particleInitFlag");
    extern uint8_t sfPs_D_8011F7FC __asm__("D_8011F7FC");
    extern SfPsPoolEntry *sfPs_particleGroupPool __asm__("particleGroupPool");
    extern int16_t sfPs_numGroups __asm__("numGroups");
    extern SfPsVec sfPs_emitterMask __asm__("emitterMask");
    extern SfPsVec sfPs_particleInitVel __asm__("particleInitVel");
    extern SfPsVec sfPs_emitterPos1 __asm__("emitterPos1");
    extern SfPsVec sfPs_emitterPos2 __asm__("emitterPos2");
    extern void *sfPs_gHwayTexture __asm__("gHwayTexture_8011468C");
    extern SfPsGroup *sfPs_ParticlePoolAllocate(int32_t count, int32_t a, int32_t flags) __asm__("ParticlePoolAllocate");
    extern void sfPs_ParticleGroupFree(SfPsPoolEntry *group) __asm__("ParticleGroupFree");
    extern void sfPs_EGSDisplayBuildPoly3FT(uint32_t *prim, uint32_t color, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f) __asm__("EGSDisplayBuildPoly3FT");
    extern void sfPs_EGSDisplayBuildPoly3F(uint32_t *prim, uint32_t color, int32_t a, int32_t b, int32_t c) __asm__("EGSDisplayBuildPoly3F");
    extern void sfPs_EGSTextureCreateSprite(void *texture, uint32_t *prim, int32_t w, int32_t h, int32_t u, int32_t v) __asm__("EGSTextureCreateSprite");
    extern void sfPs_EGSDisplayBuildLineF(uint32_t *prim, uint32_t color, int32_t a, int32_t b) __asm__("EGSDisplayBuildLineF");
    extern void sfPs_EGSDisplayBuildLineG(uint32_t *prim, uint32_t color, int32_t a, int32_t b, uint32_t c) __asm__("EGSDisplayBuildLineG");
    extern void sfPs_particleAddPoly(SfPsParticle *p, int32_t sprite) __asm__("particleAddPoly");
    SfPsGroup *group;
    SfPsParticle *p;
    SfPsParticle *q;
    SfPsPoolEntry *entry;
    uint32_t *prim;
    int32_t n = count;
    int32_t shift;
    int32_t flags;
    int32_t tries;
    int32_t i;
    int32_t type;
    int32_t r0;
    int32_t r1;
    uint32_t rgb;
    int16_t spin;

    shift = (rand() & 1) + 2 + (n >> 5);
    flags = 0;
    if (kind < 3) {
        flags = -(sfPs_gMultiPlayerFlag == 0) & 0x4C;
    }
    group = sfPs_ParticlePoolAllocate(n, 0, flags);
    if (group == 0) {
        tries = 4;
        for (i = 0; i < sfPs_numGroups; i++) {
            entry = (SfPsPoolEntry *)(i * 60 + (int32_t)sfPs_particleGroupPool);
            if (!(entry->flags & 0x2000000) && entry->head != 0 && entry->head->life != -0x8000) {
                sfPs_ParticleGroupFree(entry);
                if (--tries <= 0) {
                    break;
                }
            }
        }
        if (tries != 4) {
            group = sfPs_ParticlePoolAllocate(count, 0, flags);
        }
    }
    if (group != 0) {
    if (sfPs_D_8011F7FC != 0) {
        n = 0;
    }
    p = group->head;
    group->radius = sfPs_particleInitRadius;
    group->arg1 = arg1;
    group->kind = kind;
    if (sfPs_gMultiPlayerFlag != 0) {
        sfPs_particleInitFlag |= 0x1000000;
    }
    group->flags = sfPs_particleInitFlag;
    group->lifeHalf = sfPs_particleInitLife >> 1;
    group->delta = sfPs_particleInitColorDelta;
    group->fade = -0x2916;
    group->floorY = sfPs_particleFloorY;
    while (p != 0) {
        q = p;
        if (sfPs_emitterType == 1) {
            p->x = sfPs_emitterPos1.x + (sfPs_emitterMask.x & rand());
            p->y = sfPs_emitterPos1.y + (sfPs_emitterMask.y & rand());
            p->z = sfPs_emitterPos1.z + (sfPs_emitterMask.z & rand());
        } else if (sfPs_emitterType == 0) {
            p->x = sfPs_emitterPos1.x;
            p->y = sfPs_emitterPos1.y;
            p->z = sfPs_emitterPos1.z;
        } else {
            p->x = sfPs_emitterPos1.x + (rand() & sfPs_emitterMask.x) * (sfPs_emitterPos2.x - sfPs_emitterPos1.x) / sfPs_emitterMask.x;
            p->y = sfPs_emitterPos1.y - (sfPs_emitterMask.y & rand());
            p->z = sfPs_emitterPos1.z + (((p->x - sfPs_emitterPos1.x) * sfPs_emitterLineSlope) >> 8);
        }
        if (sfPs_particleInitVelMask != 0) {
            q->vy = (sfPs_particleInitVel.y + ((sfPs_particleInitVelMask & rand()) << 8)) << sfPs_particleInitVelShift;
            q->vx = (sfPs_particleInitVel.x + ((sfPs_particleInitVelMask & rand()) << 8)) / (1 << (12 - sfPs_particleInitVelShift));
            q->vz = (sfPs_particleInitVel.z + ((sfPs_particleInitVelMask & rand()) << 8)) / (1 << (12 - sfPs_particleInitVelShift));
        } else {
            q->vx = sfPs_particleInitVel.x >> (12 - sfPs_particleInitVelShift);
            q->vy = sfPs_particleInitVel.y << sfPs_particleInitVelShift;
            q->vz = sfPs_particleInitVel.z >> (12 - sfPs_particleInitVelShift);
        }
        q->x += q->vx;
        q->y += q->vy >> 12;
        q->z += q->vz;
        if (sfPs_D_8011F7FC == 0) {
            q->life = sfPs_particleInitLife + (n-- >> shift);
        } else {
            n += sfPs_D_8011F7FC;
            q->life = n;
        }
        type = group->kind;
        if ((uint32_t)(type - 2) < 2) {
            prim = q->prim;
            if (sfPs_particleInitColorMask == 0) {
                q->rgb = sfPs_particleInitColor;
            } else {
                r0 = rand();
                r1 = rand();
                rgb = ((r0 & 0xFF) << 16) + ((r1 & 0xFF) << 8) + (rand() & 0xFF);
                q->rgb = sfPs_particleInitColor + (rgb & sfPs_particleInitColorMask);
            }
            q->angle = rand();
            spin = sfPs_D_8011F784 + ((sfPs_D_8011F786 & rand()) - (sfPs_D_8011F786 >> 1));
            q->spin = spin;
            q->half = (spin >> 1) + 0x800;
            q->spinDelta = (sfPs_D_8011F788 & rand()) - (sfPs_D_8011F788 >> 1);
            if (group->flags & 0x10000) {
                sfPs_EGSDisplayBuildPoly3FT(prim, sfPs_particleInitColor, 400, 0, 400, 0, 400, 0);
            } else {
                sfPs_EGSDisplayBuildPoly3F(prim, sfPs_particleInitColor, 400, 400, 400);
            }
            sfPs_particleAddPoly(q, 0);
        } else if (type == 4) {
            sfPs_EGSTextureCreateSprite(sfPs_gHwayTexture, q->prim, 0x80, 0x80, 0, 0);
            q->rgb = sfPs_particleInitColor;
            if (sfPs_gMultiPlayerFlag != 0) {
                sfPs_particleAddPoly(q, 1);
            }
        } else if (type == 0) {
            sfPs_EGSDisplayBuildLineF(q->prim, sfPs_particleInitColor, 400, 400);
            sfPs_particleAddPoly(q, 0);
        } else if (type == 1) {
            q->rgb = sfPs_particleInitColor;
            sfPs_EGSDisplayBuildLineG(q->prim, 0, 400, 400, sfPs_particleInitColor);
            sfPs_particleAddPoly(q, 0);
        }
        p = q->next;
    }
    }
    return group;
}
