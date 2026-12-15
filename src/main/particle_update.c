/* SF3 unit: sf_func_80076778 | sf_func_80076778 */
#include "sf3/main_names.h"
/* SF3 MAIN 0x80076778: ported from SF2 src/recovered/sf2_sweep_round12.c (sf_func_80074288) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_80114C98->D_80117A00, gHwayTexture_8011468C->gHwayTexture_801173E4. */
#include "sf2/recovered.h"

/* sf_func_80076778: Sets up the highway texture sprite page and transparency. */
void ParticleSetSpriteTexture(uint8_t *particle, int32_t effectIndex)
{
    typedef struct {
        uint8_t pad[8];
        uint8_t transparency, textureIndex;
        uint8_t pad2[2];
    } ParticleEffect;
    typedef struct {
        uint8_t pad[0xC];
        int32_t flags;
        int16_t x, y;
        uint16_t w, h;
        uint8_t pad2[4];
        uint16_t u, v;
        uint8_t pad3[0xC];
    } ParticleTexture;
    typedef struct {
        int32_t code;
        uint8_t pad[4];
        uint16_t w, h;
        int16_t tpage;
        uint8_t u, v;
        uint16_t textureU, textureV;
        uint8_t pad3[4];
        int16_t cx, cy;
    } ParticleSprite;
    extern ParticleEffect D_80117A00[];
    extern ParticleTexture *gHwayTexture_801173E4;
    ParticleEffect *effect = &D_80117A00[effectIndex];
    ParticleSprite *sprite = (ParticleSprite *)(particle + 0x30);
    ParticleTexture *texture;
    int32_t mode, shift, page;

    EGSTextureSetSpriteTransparency(sprite, effect->transparency);
    texture = &gHwayTexture_801173E4[effect->textureIndex];
    mode = texture->flags & 3;
    shift = 2 - mode;
    page = GetTPage(mode, 0, texture->x, texture->y) & 0x1F;
    if (page < 0x10) {
        sprite->u = (texture->x - (page << 6)) << shift;
    } else {
        sprite->u = (texture->x - ((page - 0x10) << 6)) << shift;
    }
    sprite->v = texture->y;
    sprite->tpage = page;
    sprite->w = texture->w << shift;
    sprite->h = texture->h;
    sprite->cx = sprite->w >> 1;
    sprite->cy = sprite->h >> 1;
    sprite->textureU = texture->u;
    sprite->textureV = texture->v;
    sprite->code |= 0x80000000 | (mode << 24);
}

/* SF3 unit: particle_update_explosion | ParticleUpdateExplosion */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* Adapted from Claude's SF2 particle callback port (MIT, see LICENSE).
 * FORCED: register lifetimes, the velocity pointer reload and empty
 * constraints are disclosed in the MAIN manifest. */
void ParticleUpdateExplosion(uint8_t *group)
{
    typedef struct { int32_t x, y, z, pad; } Vector;
    typedef struct {
        uint32_t flags, options, extra;
    } Texture;
    extern Texture D_80117A00[];
    extern uint8_t *fireLightGroup;
    extern int16_t fireLightScale;
    extern Vector fireLightPos;
    extern int32_t particleWind[];
    extern int16_t cosTable[];
    extern void ParticleFree(uint8_t *, uint8_t *, uint8_t *);
    extern int32_t EGSMathFIX_VectorClipToLength(Vector *, int32_t, Vector *);
    extern int rand(void);
    extern void ParticleSetSpriteTexture(uint8_t *, int32_t);
    struct {
        Vector translation, velocity;
        int32_t flicker, pad;
        Vector *velocityPtr;
        uint32_t pad2;
    } frame;
    uint8_t *g = group;
    uint8_t *prev = 0;
    uint8_t *p;
    register uint8_t *next __asm__("$23");
    uint8_t *poly;
    int32_t textureId;
    Texture *table;
    Texture *tex;
    uint32_t rgbMask;
    int32_t count;
    int32_t phaseTimer;
    int32_t timerValue;
    register Vector *velocityBase __asm__("$7");

#define S16(p, n) (*(int16_t *)((p) + (n)))
#define S32(p, n) (*(int32_t *)((p) + (n)))
#define U32(p, n) (*(uint32_t *)((p) + (n)))
#define READ_COLOR() (S32(p, 32) & rgbMask)

    table = D_80117A00;
    frame.flicker = 0;
    textureId = g[50];
    p = *(uint8_t **)g;
    count = S32(g, 4);
    tex = &table[textureId];
    if (count < 0) {
        if (count & 0x00ff0000) {
            textureId = 0;
            timerValue = count - 65536;
            S32(g, 4) = timerValue;
        } else if ((phaseTimer = count & 0xff00)) {
            if (phaseTimer != 0xff00) {
                timerValue = count - 256;
                S32(g, 4) = timerValue;
            }
            if (fireLightGroup == g) {
                fireLightPos = *(Vector *)p;
            } else if ((U32(g, 8) & 0x100000) ||
                       (!fireLightGroup && (U32(g, 8) & 0x08000000))) {
                int32_t lightScale;
                fireLightGroup = g;
                lightScale = g[43];
                /* The PSX load delay separates the byte read from the halfword store. */
                fireLightScale = lightScale;
                fireLightPos = *(Vector *)p;
            }
        } else {
            int32_t low = count & 255;
            textureId = 0;
            if (low != 255) {
                if (count != (int32_t)0x80000000U) {
                    timerValue = count - 1;
                    S32(g, 4) = timerValue;
                }
                if (low < 8) {
                    timerValue = 16 + low * 8;
                    frame.flicker = timerValue;
                }
            }
            if (fireLightGroup == g)
                fireLightGroup = 0;
        }
    }
    if (U32(g, 8) & 0x04000000) {
        frame.translation.x = S16(g, 18);
        frame.translation.y = S16(g, 20);
        frame.translation.z = S16(g, 22);
    }
    if (U32(g, 8) & 0x1000) {
        S16(g, 12) += S16(g, 24);
        S16(g, 14) += S16(g, 26);
        S16(g, 16) += S16(g, 28);
        S16(g, 26) -= S16(g, 20);
    }
    velocityBase = &frame.velocity;
    if (!p)
        goto groupDone;
    frame.velocityPtr = velocityBase;
    rgbMask = 0xffffff;
    do {
        int32_t phase, mode;
        int32_t life = (uint16_t)S16(p, 38);
        next = *(uint8_t **)(p + 28);
        --life;
        S16(p, 38) = life;
        life = (uint32_t)life << 16;
        poly = p + 48;
        if (life <= 0) {
            if (U32(g, 8) & 0x1000) {
                S16(p, 38) = ((uint8_t *)tex)[6];
                S32(p, 0) = S16(g, 12);
                S32(p, 4) = S16(g, 14);
                S32(p, 8) = S16(g, 16);
                if (S32(g, 4) == (int32_t)0x80000000U) {
                    ParticleFree(g, p, prev);
                    __asm__ volatile ("" : : "r"(next) : "memory");
                    goto advance;
                }
            } else if (S16(g, 40) < 0 || S32(g, 4) == (int32_t)0x80000000U) {
                ParticleFree(g, p, prev);
                goto advance;
            }
            if (S16(g, 40) >= 0) {
                int32_t randomMask = 0;
                int32_t skew;
                /* Neither path below frees the current particle; prev is replaced at the loop tail. */
                int32_t halfMask;
                register int32_t vertical __asm__("$2");
                register int32_t emitterY __asm__("$3");
                int32_t initialHalf;
                S16(p, 38) = S16(p, 100);
                S32(p, 0) = S16(g, 12);
                S32(p, 8) = S16(g, 16);
                if (!(U32(g, 8) & 0x80000)) {
                    skew = g[43] * 127;
                    randomMask = skew >> 7;
                    S32(p, 0) += (randomMask & rand()) - (skew >> 8);
                    S32(p, 8) += (randomMask & rand()) - (skew >> 8);
                }
                vertical = randomMask & rand();
                initialHalf = randomMask >> 1;
                randomMask >>= 2;
                emitterY = S16(g, 14);
                vertical -= initialHalf;
                S32(p, 4) = vertical + emitterY;
                vertical = randomMask & rand();
                emitterY = S16(g, 24);
                halfMask = randomMask >> 1;
                emitterY += vertical;
                emitterY -= halfMask;
                frame.velocity.x = emitterY;
                frame.velocity.y = S16(g, 26) + (randomMask & rand()) - halfMask;
                frame.velocity.z = S16(g, 28) + (randomMask & rand()) - halfMask;
                if (U32(g, 8) & 0x4000000) {
                    frame.velocity.x -= frame.translation.x;
                    frame.velocity.y -= frame.translation.y;
                    frame.velocity.z -= frame.translation.z;
                }
                if (U32(g, 8) & 0x8000) {
                    int32_t scale = g[43];
                    int32_t maximum;
                    if (scale > 140)
                        scale = 140;
                    maximum = 140;
                    maximum -= scale;
                    maximum >>= 4;
                    frame.velocity.x += particleWind[0] >> maximum;
                    frame.velocity.z += particleWind[2] >> maximum;
                }
                if (!(U32(g, 8) & 0x10000000)) {
                    int32_t cap = g[43] * ((uint8_t *)tex)[6] / ((uint8_t *)tex)[5];
                    EGSMathFIX_VectorClipToLength(frame.velocityPtr, (uint32_t)cap >> 1,
                                                  *(Vector *volatile *)&frame.velocityPtr);
                }
                S32(p, 16) = frame.velocity.x;
                U32(p, 20) = (uint32_t)frame.velocity.y << 12;
                S32(p, 24) = frame.velocity.z;
                U32(poly, 32) = (uint32_t)rand() << 12;
                if (S16(p, 36) != textureId) {
                    S16(p, 36) = textureId;
                    ParticleSetSpriteTexture(p, textureId);
                }
            }
        }
        phase = (S16(p, 38) * 2048) / S16(p, 100);
        mode = tex->options & 12;
        if (!mode) {
            int32_t color;
            color = READ_COLOR();
            poly[20] = color;
            color = READ_COLOR();
            color >>= 8;
            poly[21] = color;
            color = READ_COLOR();
            color >>= 16;
            poly[22] = color;
        } else {
            int32_t intensity;
            register int32_t flicker __asm__("$7");
            int32_t shade;
            shade = cosTable[((phase + 1024) >> 7) & 31];
            flicker = frame.flicker;
            shade = -shade >> 5;
            intensity = shade + 8;
            if (flicker) {
                shade = intensity + flicker;
                intensity = shade >> 1;
            }
            if (mode == 8) {
                int32_t channel;
                register int32_t product __asm__("$7");
                channel = p[32];
                product = channel * intensity;
                channel = product >> 7;
                poly[20] = channel;
                channel = READ_COLOR();
                __asm__("" : "=r"(channel) : "0"(channel));
                channel >>= 8;
                channel &= 255;
                product = channel * intensity;
                channel = product >> 7;
                poly[21] = channel;
                channel = (uint32_t)READ_COLOR() >> 16;
                product = channel * intensity;
                channel = product >> 7;
                poly[22] = channel;
            } else {
                poly[20] = intensity;
                poly[21] = intensity;
                poly[22] = intensity;
            }
        }
        if (S16(p, 38) != S16(p, 100) && U32(g, 8) & 0x04000000) {
            S32(p, 0) += frame.translation.x;
            S32(p, 4) += frame.translation.y;
            S32(p, 8) += frame.translation.z;
        }
        {
            int32_t x = S32(p, 0);
            int32_t vx = S32(p, 16);
            int32_t dy = S32(p, 20);
            register int32_t yStep __asm__("$3");
            register int32_t z __asm__("$4");
            int32_t vz;
            int32_t bias;
            S32(p, 0) = x + vx;
            if (dy < 0)
                dy += 4095;
            yStep = dy >> 12;
            bias = S16(g, 36);
            z = S32(p, 8);
            vz = S32(p, 24);
            yStep += bias;
            S32(p, 8) = z + vz;
            S32(p, 4) += yStep;
        }
        prev = p;
        if (U32(g, 8) & 16) {
            S32(p, 16) -= (S32(p, 16) + 1) >> 2;
            S32(p, 20) -= (S32(p, 20) + 1) >> 2;
            S32(p, 24) -= (S32(p, 24) + 1) >> 2;
        }
advance:
        p = next;
    } while (p);
groupDone:
    U32(g, 8) &= ~0x04000000U;
#undef READ_COLOR
#undef U32
#undef S32
#undef S16
}

/* SF3 unit: particle_shatter | ParticleShatter */
#include "sf3/recovered.h"

/* ParticleShatter: SYPHON.MAP name. Bursts six glass shards from 'src' at 'pos', each with a random horizontal direction from cosTable and a depth-based brightness; records
 * the first shard as glassBreakSoundPos. Returns the particle group. */
uint8_t *ParticleShatter(uint8_t *src, int32_t *pos)
{
    typedef struct { int x; int y; int z; } Vec3;
    extern int16_t numActiveParticles;
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern uint8_t *glassBreakSoundPos;
    extern uint8_t sf_particle_shatter_size_80122588;
    extern int16_t cosTable[];
    extern int32_t rand(void);
    extern void ParticleInitEmitterPoint_l(Vec3 *pos) __asm__("ParticleInitEmitterPoint");
    extern void ParticleInitAngle_l(int a, int b, int c) __asm__("ParticleInitAngle");
    extern void ParticleInitLifeColor_l(int life, int color) __asm__("ParticleInitLifeColor");
    extern void ParticleInitDirection_l(int32_t *direction, int32_t spread, int32_t zero) __asm__("ParticleInitDirection");
    extern void *ParticleStart(int32_t a, int32_t b, int32_t c);
    extern void ParticleTransformWorldToScreen(void *world, Vec3 *screen);
    uint8_t *group = 0;
    uint8_t *p;
    Vec3 emit;
    Vec3 scr;
    int r;
    int flag;
    int c;
    int b;
    int x;

    if (numActiveParticles < 90) {
        emit.x = pos[0];
        emit.y = *(int16_t *)(src + 38);
        emit.z = pos[2];
        ParticleInitEmitterPoint_l(&emit);
        ParticleInitAngle_l(1365, 3, 0);
        ParticleInitLifeColor_l(8, pos[8] & 0xffffff);
        if (*(uint32_t *)(src + 8) & 1) {
            flag = 545;
        } else {
            flag = 544;
        }
        if (*(uint32_t *)(src + 8) & 0x400) {
            flag |= 0x400;
        }
        particleInitFlag = flag;
        ParticleInitDirection_l(pos + 4, 2047, 0);
        particleInitRadius = src[43] >> 1;
        group = ParticleStart(6, 7, 2);
        if (group) {
            p = *(uint8_t **)group;
            group[46] = src[46];
            group[44] = 3;
            *(int16_t *)(group + 36) = 0;
            ParticleTransformWorldToScreen(pos, &scr);
            glassBreakSoundPos = p;
            sf_particle_shatter_size_80122588 = src[43];
            while (p) {
                r = rand();
                x = cosTable[(r >> 7) & 31];
                *(int *)(p + 20) = 0;
                *(int *)(p + 16) = (int8_t)(x >> 8);
                *(int *)(p + 24) = -cosTable[((r + 1024) >> 7) & 31] >> 8;
                c = (scr.z >> 2) - (scr.z >> 4);
                b = *(int8_t *)(group + 46) - 16;
                c += b;
                if (c < 0) {
                    c = 0;
                }
                *(int16_t *)(p + 52) = c;
                p = *(uint8_t **)(p + 28);
            }
        }
    }
    return group;
}



/* SF3 unit: particle_update_movement | ParticleUpdateMovement */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80077250 (844 bytes). ParticleUpdateMovement: SF2 prototype SYPHON.MAP name (0x80071B2C, unique best
 * opcode-shape twin, ratio 1.000). Own SF3 reconstruction from the retail code. Returns 1 at once while the second-
 * player view updates (player2UpdateFlag); otherwise counts the particle life (+0x26) down unless flag 0x100, returns
 * 0 when it reaches zero, fades the colour by the group step (+4) below the fade life (+0x2A), drags the particle with
 * the owner gobj's frame velocity (flags 0x60000, >> 12 or 13), integrates the velocity (y / 4096), adds the wind
 * (D_80136920/D_80136928 >> 5) under flag 0x8000, applies gravity (+0x24) and spin, damps x/z under flag 0x10, and
 * below the floor (+0x26 of the group) either dies (flag 0x100, ParticleShatter under 0x80), bounces with random
 * spread (flag 0x40, vy > 32) or stops on the floor. The bounce uses abs() (__builtin_abs), which keeps retail's call
 * order. */
int32_t ParticleUpdateMovement(uint8_t *group, uint8_t *p)
{
    extern uint8_t player2UpdateFlag;
    extern int32_t D_80136920;
    extern int32_t D_80136928;
    extern void ParticleShatter(uint8_t *group, uint8_t *p);
    int32_t alive = 1;
    uint32_t flags = *(uint32_t *)(group + 8);
    int32_t life;
    int32_t shift;
    uint8_t *obj;
    int32_t r, half, quarter, v;
    uint32_t c;

    if (player2UpdateFlag)
        return 1;
    if (!(flags & 0x100))
        (*(int16_t *)(p + 0x26))--;
    life = *(int16_t *)(p + 0x26);
    if (life == 0) {
        alive = 0;
    } else {
        if (life < group[0x2A]) {
            c = *(uint32_t *)(p + 0x20);
            *(uint32_t *)(p + 0x20) = (c & 0xFF000000) | (((c & 0xFFFFFF) - *(int32_t *)(group + 4)) & 0xFFFFFF);
        }
        if (*(uint32_t *)(group + 8) & 0x60000) {
            shift = 13;
            if (*(uint32_t *)(group + 8) & 0x40000)
                shift = 12;
            obj = *(uint8_t **)(gGobjArray[*(int16_t *)(group + 0x1E)] + 0xC);
            *(int32_t *)(p + 0) += *(int32_t *)(obj + 0x10) >> shift;
            *(int32_t *)(p + 4) += *(int32_t *)(obj + 0x14) >> shift;
            *(int32_t *)(p + 8) += *(int32_t *)(obj + 0x18) >> shift;
        }
        *(int32_t *)(p + 4) += *(int32_t *)(p + 0x14) / 4096;
        *(int32_t *)(p + 0) += *(int32_t *)(p + 0x10);
        *(int32_t *)(p + 8) += *(int32_t *)(p + 0x18);
        if (*(uint32_t *)(group + 8) & 0x8000) {
            *(int32_t *)(p + 0) += D_80136920 >> 5;
            *(int32_t *)(p + 8) += D_80136928 >> 5;
        }
        *(int32_t *)(p + 0x14) += *(int16_t *)(group + 0x24);
        *(int16_t *)(p + 0x24) += *(int8_t *)(p + 0x28);
        if (flags & 0x10) {
            *(int32_t *)(p + 0x10) -= (*(int32_t *)(p + 0x10) + 1) >> 4;
            *(int32_t *)(p + 0x18) -= (*(int32_t *)(p + 0x18) + 1) >> 4;
        }
        if (flags & 0x20)
            return alive;
        if (*(int32_t *)(p + 4) < *(int16_t *)(group + 0x26)) {
            if (flags & 0x100) {
                alive = 0;
                if (flags & 0x80)
                    ParticleShatter(group, p);
            } else if ((flags & 0x40) && *(int32_t *)(p + 0x14) > 32) {
                r = *(int16_t *)(p + 0x26);
                *(int32_t *)(p + 0x10) = (*(int32_t *)(p + 0x10) >> 1) + (rand() & r) - (r >> 1);
                *(int32_t *)(p + 0x18) = (*(int32_t *)(p + 0x18) >> 1) + (rand() & r) - (r >> 1);
                *(int32_t *)(p + 0x14) = __builtin_abs(*(int32_t *)(p + 0x14) >> ((rand() & 1) + 1)) + (rand() & (r >> 1)) - (r >> 2);
                *(int32_t *)(p + 4) = *(int16_t *)(group + 0x26);
            } else {
                *(int32_t *)(p + 4) = *(int16_t *)(group + 0x26);
                *(int32_t *)(p + 0x10) = 0;
                *(int32_t *)(p + 0x14) = 0;
                *(int32_t *)(p + 0x18) = 0;
            }
        }
    }
    return alive;
}

/* SF3 unit: particle_update_poly_camera2 | particleUpdatePolyCamera2 */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_update_poly_camera2.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void particleUpdatePolyCamera2(unsigned char *particle)
{
    extern char *camera2Particle;
    EGSMiscMemcpy(camera2Particle + particle[0x29] * 96 + 12, particle + 0x38, particle[0x3b] + 1);
}

/* SF3 unit: particle_display_line | ParticleDisplayLine */
#include "sf3/recovered.h"

/* SF3 MAIN 0x800775E4 (856 bytes). ParticleDisplayLine: SF2 prototype SYPHON.MAP name (0x80071EC0, unique best opcode-
 * shape twin, ratio 0.981). Own SF3 reconstruction from the retail code, in the form of the SF3
 * ParticleDisplayPolyFlat (pointer-linked particles, ParticleFree with the previous particle, second-player poly
 * copy). Draws each particle as a LINE_G2 from its screen position to the point one velocity step back (y velocity >>
 * 12): head colour from +0x20 (white on the blink tick, or for blink-counter particles (flag 2) while the +0x24
 * counter is zero, with poly +6 set to 0/3), tail colour halved under flag 0x800; off-screen particles are freed or
 * parked at (1024,1024) under flag 0x1000000. In multiplayer the world position is cached as shorts at
 * +0x5C/+0x60/+0x64 for the second view. The xy1 temporary gives retail's register choice for the colour. */
void ParticleDisplayLine(uint8_t *group)
{
    typedef struct { int32_t x, y, z, pad; } SfLineVec;
    typedef struct { uint32_t tag; int16_t depth; int16_t pad06; uint32_t pad08; uint32_t rgb0; int32_t xy0; uint32_t rgb1; int32_t xy1; } SfLinePoly;
    extern uint8_t player2UpdateFlag;
    extern uint8_t *camera2Particle;
    extern void ParticleTransformWorldToScreen(void *world, SfLineVec *screen);
    extern int32_t ParticleUpdateMovement(uint8_t *group, uint8_t *p);
    extern void ParticleFree(uint8_t *group, uint8_t *p, uint8_t *prev);
    extern void particleUpdatePolyCamera2(uint8_t *p);
    SfLineVec s;
    SfLineVec tail;
    uint8_t *p;
    uint8_t *prev = 0;
    uint8_t *next;
    uint8_t *q;
    SfLinePoly *poly;
    int32_t depth;
    int32_t bias;
    uint32_t color;
    uint32_t flags;
    int32_t c2;
    int32_t xy;

    for (p = *(uint8_t **)group; p != 0; p = next) {
        next = *(uint8_t **)(p + 0x1C);
        q = p;
        if (*(int32_t *)(group + 0x34) == 7 && !ParticleUpdateMovement(group, p)) {
            ParticleFree(group, p, prev);
            continue;
        }
        poly = (SfLinePoly *)(q + 0x30);
        if (player2UpdateFlag) {
            poly = (SfLinePoly *)(camera2Particle + q[0x29] * 96 + 4);
            tail.x = *(int16_t *)(q + 0x5C);
            tail.y = *(int16_t *)(q + 0x60);
            tail.z = *(int16_t *)(q + 0x64);
            ParticleTransformWorldToScreen(&tail, &s);
        } else {
            if (gMultiPlayerFlag) {
                *(int16_t *)(q + 0x5C) = *(int32_t *)(q + 0);
                *(int16_t *)(q + 0x60) = *(int32_t *)(q + 4);
                *(int16_t *)(q + 0x64) = *(int32_t *)(q + 8);
            }
            ParticleTransformWorldToScreen(q, &s);
        }
        if (s.z > 0) {
            poly->xy0 = -(s.y << 16) + (uint16_t)s.x;
            depth = (s.z >> 2) - (s.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16);
            if (depth < 0)
                depth = 0;
            poly->depth = depth;
            tail.x = *(int32_t *)(q + 0) - *(int32_t *)(q + 0x10);
            tail.y = *(int32_t *)(q + 4) - (*(int32_t *)(q + 0x14) >> 12);
            tail.z = *(int32_t *)(q + 8) - *(int32_t *)(q + 0x18);
            ParticleTransformWorldToScreen(&tail, &s);
            if (s.z > 0) {
                color = *(uint32_t *)(q + 0x20) & 0xFFFFFF;
                flags = *(uint32_t *)(group + 8);
                if (flags & 1) {
                    if (flags & 2) {
                        if (*(int16_t *)(q + 0x24) == 0) {
                            color = 0xFFFFFF;
                            poly->pad06 = 0;
                        } else {
                            poly->pad06 = 3;
                        }
                        (*(int16_t *)(q + 0x24))--;
                    } else if (!((gSystemTick[0] + q[0x29]) & 0xF)) {
                        color = 0xFFFFFF;
                    }
                }
                xy = -(s.y << 16) + (uint16_t)s.x;
                poly->rgb0 = color | 0x50000000;
                poly->xy1 = xy;
                if (*(uint32_t *)(group + 8) & 0x800) {
                    c2 = *(int32_t *)(q + 0x20) & 0xFFFFFF;
                    c2 &= 0xFEFEFE;
                    poly->rgb1 = c2 >> 1;
                } else
                    poly->rgb1 = *(uint32_t *)(q + 0x20) & 0xFFFFFF;
                if (*(uint32_t *)(group + 8) & 0x400)
                    ((uint8_t *)poly)[0xF] |= 2;
                prev = p;
            }
        }
        if (s.z <= 0) {
            if (!(*(uint32_t *)(group + 8) & 0x1000000)) {
                ParticleFree(group, q, prev);
            } else {
                poly->xy0 = poly->xy1 = 0x4000400;
                prev = p;
            }
        }
        if (gMultiPlayerFlag && !player2UpdateFlag)
            particleUpdatePolyCamera2(q);
    }
}

/* SF3 unit: particle_display_poly_flat | ParticleDisplayPolyFlat */
#include "sf3/recovered.h"

/* SF3 MAIN 0x8007793C (968 bytes). ParticleDisplayPolyFlat: SF2 prototype SYPHON.MAP name (0x80072218, unique best
 * opcode-shape twin, ratio 0.988). Own SF3 reconstruction following the SF1 decomp's ParticleDisplayPolyFlat
 * (zm2283145 SF1 project branch claude/sf1-match-main, src/recovered/counterpart_matches.c, SF1 0x8005554C, 884
 * bytes). SF3 differences: particles are a pointer-linked list (group +0 first, particle +0x1C next) and ParticleFree
 * takes the previous particle pointer; size/limit bytes +0x2B/+0x2C, movement mode 7 at +0x34, flags at +8 (1 blink,
 * 0x200 no depth, 0x400 semi-trans, 0x1000000 keep off-screen particles parked at (1024,1024)); the shift global
 * D_8012249C = Lzc(size) - 19; corners use the inline 32-entry cosTable (cos and -cos(a+1024)); the blink colour is
 * 0xFF00 when flag 0x10 of D_80123666 is set; the second-player poly copy (camera2Particle, player2UpdateFlag) and
 * particleUpdatePolyCamera2 in multiplayer. Draws each particle as a flat triangle around its screen position. */
void ParticleDisplayPolyFlat(uint8_t *group)
{
    typedef struct { int32_t x, y, z, pad; } SfFlatVec;
    typedef struct { uint32_t tag; int16_t depth; int16_t pad06; uint32_t pad08; uint32_t rgb; int32_t xy0, xy1, xy2; } SfFlatPoly;
    extern int32_t D_8012249C;
    extern uint8_t player2UpdateFlag;
    extern uint8_t *camera2Particle;
    extern int16_t cosTable[];
    extern uint16_t D_80123666;
    extern int32_t Lzc(int32_t v);
    extern void ParticleTransformWorldToScreen(void *world, SfFlatVec *screen);
    extern int32_t ParticleUpdateMovement(uint8_t *group, uint8_t *p);
    extern void ParticleFree(uint8_t *group, uint8_t *p, uint8_t *prev);
    extern void particleUpdatePolyCamera2(uint8_t *p);
    SfFlatVec top;
    SfFlatVec screen;
    SfFlatVec center;
    uint8_t *p = *(uint8_t **)group;
    uint8_t *prev;
    uint8_t *next;
    uint8_t *q;
    SfFlatPoly *poly;
    int32_t size = group[0x2B];
    int32_t angle;
    int32_t depth;
    int32_t bias;
    int32_t x, y;
    uint32_t color;

    ParticleTransformWorldToScreen(p, &screen);
    top.x = *(int32_t *)(p + 0);
    prev = 0;
    top.y = *(int32_t *)(p + 4) + size;
    size = screen.y;
    top.z = *(int32_t *)(p + 8);
    ParticleTransformWorldToScreen(&top, &screen);
    size = screen.y - size;
    if (group[0x2C] < size)
        size = group[0x2C];
    D_8012249C = Lzc(size) - 19;
    while (p != 0) {
        angle = *(int16_t *)(p + 0x24);
        next = *(uint8_t **)(p + 0x1C);
        q = p;
        if (*(int32_t *)(group + 0x34) == 7 && !ParticleUpdateMovement(group, p)) {
            ParticleFree(group, p, prev);
            p = next;
            continue;
        }
        poly = (SfFlatPoly *)(q + 0x30);
        if (player2UpdateFlag)
            poly = (SfFlatPoly *)(camera2Particle + q[0x29] * 96 + 4);
        poly->rgb = (*(uint32_t *)(q + 0x20) & 0xFFFFFF) | 0x20000000;
        if ((*(uint32_t *)(group + 8) & 1) && !((gSystemTick[0] + q[0x29]) & 0xF)) {
            color = 0xFFFFFF;
            if (D_80123666 & 0x10)
                color = 0xFF00;
            poly->rgb = color | 0x20000000;
        }
        ParticleTransformWorldToScreen(q, &center);
        if (center.z <= 0) {
            if (!(*(uint32_t *)(group + 8) & 0x1000000)) {
                ParticleFree(group, q, prev);
            } else {
                poly->xy0 = poly->xy1 = poly->xy2 = 0x4000400;
                prev = p;
            }
        } else {
            if (!(*(uint32_t *)(group + 8) & 0x200)) {
                depth = (center.z >> 2) - (center.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16);
                if (depth < 0)
                    depth = 0;
                poly->depth = depth;
            }
            x = center.x + (cosTable[(angle >> 7) & 31] >> D_8012249C);
            y = center.y + (-cosTable[((angle + 1024) >> 7) & 31] >> D_8012249C);
            poly->xy0 = -(y << 16) + (uint16_t)x;
            x = center.x + (cosTable[((angle + *(int16_t *)(q + 0x2A)) >> 7) & 31] >> D_8012249C);
            y = center.y + (-cosTable[((angle + *(int16_t *)(q + 0x2A) + 1024) >> 7) & 31] >> D_8012249C);
            poly->xy1 = -(y << 16) + (uint16_t)x;
            x = center.x + (cosTable[((angle + *(int16_t *)(q + 0x2C)) >> 7) & 31] >> D_8012249C);
            y = center.y + (-cosTable[((angle + *(int16_t *)(q + 0x2C) + 1024) >> 7) & 31] >> D_8012249C);
            poly->xy2 = -(y << 16) + (uint16_t)x;
            if (*(uint32_t *)(group + 8) & 0x400)
                ((uint8_t *)poly)[0xF] |= 2;
            prev = p;
        }
        if (gMultiPlayerFlag && !player2UpdateFlag)
            particleUpdatePolyCamera2(q);
        p = next;
    }
}

/* SF3 unit: particle_update_sprite_camera2 | particleUpdateSpriteCamera2 */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_update_sprite_camera2.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void particleUpdateSpriteCamera2(unsigned char *particle)
{
    struct sprite44 { int w[11]; };
    extern char *camera2Particle;
    int *sprite = (int *)(camera2Particle + particle[0x29] * 96 + 4);
    int saved = sprite[10];
    *(struct sprite44 *)sprite = *(struct sprite44 *)(particle + 0x30);
    sprite[10] = saved;
}

/* SF3 unit: particle_process_camera2 | particleProcessCamera2 */
#include "sf3/recovered.h"

void particleProcessCamera2(void)
{
    extern void *camera;
    extern void *camera2;
    extern uint8_t *groupUpdateList;
    extern uint8_t player2UpdateFlag;
    extern void (*drawFunc[])(uint8_t *group);
    extern uint8_t *particleGroupPool;
    extern uint8_t *gPlayerInfo[];
    extern void EGSDisplaySetupTransformWorldToScreen(void *camera);
    extern void ParticleUpdateShell(uint8_t *group);
    int32_t i = 0;
    int32_t index;

    camera = camera2;
    EGSDisplaySetupTransformWorldToScreen(camera2);
    player2UpdateFlag = 1;
    if (groupUpdateList[0] != 255) {
        do {
            index = groupUpdateList[i];
            {
            uint8_t *group = particleGroupPool + index * 60;
            if (group[47] == 0) {
                int32_t type = *(int32_t *)(group + 56);
                if (type != 5 && drawFunc[type] != 0) {
                    if (type != 3)
                        drawFunc[type](group);
                } else if (*(int32_t *)(group + 52) == 5) {
                    ParticleUpdateShell(group);
                }
            }
            }
            if (index == groupUpdateList[i])
                i++;
        } while (groupUpdateList[i] != 255);
    }
    camera = **(void ***)(*(uint8_t **)(gPlayerInfo[0] + 32) + 248);
    player2UpdateFlag = 0;
}
/* SF3 unit: particle_display_poly_flat4 | ParticleDisplayPolyFlat4 */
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
    auto inline int16_t originY(void) { return sfPfPosition[1] - 0x78; }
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


/* SF3 unit: particle_display_poly_world | ParticleDisplayPolyWorld */
typedef int int32_t; typedef short int16_t; typedef unsigned short uint16_t; typedef unsigned char uint8_t; typedef unsigned int uint32_t; typedef signed char int8_t;

/* SF3 MAIN 0x80078564 (1112 bytes + 8 byte alignment pad). ParticleDisplayPolyWorld: SF2 prototype SYPHON.MAP
 * name (0x80072E24, 1112 bytes). Own SF3 reconstruction following the sibling ParticleDisplayPolyFlat
 * (src/recovered/particle_display_poly_flat.c): three world-space corners from the inline 32-entry cosTable,
 * vertical/horizontal orientation from group +0x2D, movement mode 7 at +0x34, fade of the 24-bit colour field,
 * blink colour 0xFFFFFF/0xFF00, depth bias from group +0x2E. Note: the candidate inventory entry 0x80078554 was
 * mis-bounded; its first 16 bytes are the tail of ParticleTransformWorldToScreen (0x800784F4). Byte-exact. */
void ParticleDisplayPolyWorld(uint8_t *group)
{
    typedef struct { int32_t x, y, z, pad; } SfWorldVec;
    typedef struct { uint32_t rgb : 24; uint32_t code : 8; } SfRgb;
    extern uint32_t gSystemTick[];
    extern uint16_t D_80123666;
    extern int16_t cosTable[];
    extern void EGSDisplayTransformWorldToScreen(SfWorldVec *world, SfWorldVec *screen);
    extern int32_t ParticleUpdateMovement(uint8_t *group, uint8_t *p);
    extern void ParticleFree(uint8_t *group, uint8_t *p, uint8_t *prev);
    SfWorldVec world;
    SfWorldVec screen;
    uint8_t *next;
    uint8_t *p;
    uint8_t *prev = 0;
    uint8_t *poly = 0;
    int32_t xy1 = 0;
    int32_t xy2;
    int32_t angle;
    int32_t c, zz, cx;
    int32_t depth;
    int32_t bias;
    uint32_t code;
    uint32_t color;
    int32_t vertical = group[0x2D] == 3;

    for (p = *(uint8_t **)group; p != 0; p = next) {
        next = *(uint8_t **)(p + 0x1C);
        screen.z = 0;
        if (*(int32_t *)(group + 0x34) != 7 || ParticleUpdateMovement(group, p)) {
            angle = *(int16_t *)(p + 0x24);
            c = *(int16_t *)(p + 0x5A) * cosTable[((angle + *(int16_t *)(p + 0x58)) >> 7) & 31];
            poly = p + 0x30;
            world.y = *(int32_t *)(p + 4) + ((*(int16_t *)(p + 0x5A) * -cosTable[((angle + *(int16_t *)(p + 0x58) + 1024) >> 7) & 31]) >> 12);
            cx = c >> 12;
            zz = *(int16_t *)(p + 0x5C);
            if (vertical) {
                world.x = cx;
                world.z = zz;
            } else {
                world.z = cx;
                world.x = zz;
            }
            world.x += *(int32_t *)(p + 0);
            world.z += *(int32_t *)(p + 8);
            EGSDisplayTransformWorldToScreen(&world, &screen);
            if (screen.z > 0) {
                *(int32_t *)(poly + 0x10) = (uint16_t)screen.x - (screen.y << 16);
                c = *(int16_t *)(p + 0x5E) * cosTable[((angle + *(int16_t *)(p + 0x2A)) >> 7) & 31];
                world.y = *(int32_t *)(p + 4) + ((*(int16_t *)(p + 0x5E) * -cosTable[((angle + *(int16_t *)(p + 0x2A) + 1024) >> 7) & 31]) >> 12);
                cx = c >> 12;
                zz = *(int16_t *)(p + 0x60);
                if (vertical) {
                    world.x = cx;
                    world.z = zz;
                } else {
                    world.z = cx;
                    world.x = zz;
                }
                world.x += *(int32_t *)(p + 0);
                world.z += *(int32_t *)(p + 8);
                EGSDisplayTransformWorldToScreen(&world, &screen);
                if (screen.z > 0) {
                    c = *(int16_t *)(p + 0x62) * cosTable[((angle + *(int16_t *)(p + 0x2C)) >> 7) & 31];
                    xy1 = (uint16_t)screen.x - (screen.y << 16);
                    world.y = *(int32_t *)(p + 4) + ((*(int16_t *)(p + 0x62) * -cosTable[((angle + *(int16_t *)(p + 0x2C) + 1024) >> 7) & 31]) >> 12);
                    cx = c >> 12;
                    zz = *(int16_t *)(p + 0x64);
                    if (vertical) {
                        world.x = cx;
                        world.z = zz;
                    } else {
                        world.z = cx;
                        world.x = zz;
                    }
                    world.x += *(int32_t *)(p + 0);
                    world.z += *(int32_t *)(p + 8);
                    EGSDisplayTransformWorldToScreen(&world, &screen);
                }
            }
        }
        if (screen.z > 0) {
            depth = (screen.z >> 2) - (screen.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16);
            xy2 = (uint16_t)screen.x - (screen.y << 16);
            if (depth < 0)
                depth = 0;
            *(int16_t *)(poly + 4) = depth;
            if (*(uint32_t *)(group + 8) & 0x10000) {
                code = 0x24000000;
                *(int32_t *)(poly + 0x18) = xy1;
                *(int32_t *)(poly + 0x20) = xy2;
            } else {
                code = 0x20000000;
                *(int32_t *)(poly + 0x14) = xy1;
                *(int32_t *)(poly + 0x18) = xy2;
            }
            if (*(int16_t *)(p + 0x26) < group[0x2A])
                ((SfRgb *)(p + 0x20))->rgb -= *(uint32_t *)(group + 4);
            color = ((SfRgb *)(p + 0x20))->rgb;
            if ((*(uint32_t *)(group + 8) & 1) && !((gSystemTick[0] + p[0x29]) & 0xF)) {
                color = 0xFFFFFF;
                if (D_80123666 & 0x10)
                    color = 0xFF00;
            }
            *(uint32_t *)(poly + 0xC) = code | color;
            if (*(uint32_t *)(group + 8) & 0x400)
                poly[0xF] |= 2;
            prev = p;
        } else {
            ParticleFree(group, p, prev);
        }
    }
}









/* SF3 unit: particle_update_tracer | ParticleUpdateTracer */
#include "sf3/recovered.h"

/* ParticleUpdateTracer: SF2 SYPHON.MAP name (SF3 position and SF2 retail match). Ported from SF2 main-a with the SF3 field offset. Ages each tracer particle of the group (freeing expired ones), projects its
 * head and tail to screen space to build the line endpoints and depth-based brightness, then advances both by the
 * particle velocity. Clears tracerGroup once the group is empty. */
void ParticleUpdateTracer(uint8_t *group)
{
    typedef struct { int x; int y; int z; } Vec3;
    extern uint8_t *tracerGroup;
    extern void ParticleFree(uint8_t *group, uint8_t *particle, uint8_t *prev);
    extern void ParticleTransformWorldToScreen(void *world, Vec3 *screen);
    uint8_t *p;
    uint8_t *prev;
    uint8_t *next;
    uint8_t *t;
    Vec3 scr;
    Vec3 tail;
    int z;
    int c;
    int b;

    p = *(uint8_t **)group;
    prev = 0;
    while (p) {
        next = *(uint8_t **)(p + 28);
        t = p;
        if (--*(int16_t *)(p + 38) == 0) {
            ParticleFree(group, p, prev);
        } else {
            *(int *)(p + 72) = 0x04000400;
            *(int *)(p + 64) = 0x04000400;
            tail.x = *(int16_t *)(p + 88);
            tail.y = *(int16_t *)(p + 42);
            tail.z = *(int16_t *)(p + 44);
            ParticleTransformWorldToScreen(p, &scr);
            if (scr.z > 0) {
                *(int *)(p + 72) = (uint16_t)scr.x - (scr.y << 16);
                z = scr.z;
                ParticleTransformWorldToScreen(&tail, &scr);
                if (scr.z > 0) {
                    *(int *)(p + 64) = (uint16_t)scr.x - (scr.y << 16);
                    z = (z + scr.z) / 2;
                    c = (z >> 2) - (z >> 4);
                    b = *(int8_t *)(group + 46) - 16;
                    c += b;
                    if (c < 0) {
                        c = 0;
                    }
                    *(int16_t *)(p + 52) = c;
                }
            }
            *(int *)(t + 0) += *(int *)(t + 16);
            *(int16_t *)(t + 88) += *(int *)(t + 16);
            c = *(int *)(t + 20) / 4096;
            *(int *)(t + 4) += c;
            *(int16_t *)(t + 42) += c;
            *(int *)(t + 8) += *(int *)(t + 24);
            *(int16_t *)(t + 44) += *(int *)(t + 24);
            prev = p;
        }
        p = next;
    }
    if (*(uint8_t **)group == 0) {
        tracerGroup = 0;
    }
}


/* SF3 unit: particle_update_shell | ParticleUpdateShell */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80078B94 (768 bytes). ParticleUpdateShell: SF2 prototype SYPHON.MAP name (0x80073450, unique best opcode-
 * shape twin, ratio 1.000). Own SF3 reconstruction from the retail code. Ejected shell casings: counts down each
 * particle's life (not on the second-player pass) and frees it at zero; projects the particle and a tail point offset
 * along its spin angle (inline cosTable sin/cos) into the line poly (the second player's poly copy when
 * player2UpdateFlag is set) with a depth from the group bias; off-screen particles are freed in single player or
 * parked at 0x4000400 in multiplayer; otherwise spins, moves, applies gravity to vy and frees the particle
 * (remembering it in D_801224B8) once it falls below the group floor. Clears D_8012252C when the group ends up empty. */
typedef struct {
    uint8_t *first;
    int32_t step;
    uint32_t flags;
    uint8_t pad0c[0x24 - 0x0C];
    int16_t gravity;
    int16_t floor;
    uint8_t pad28[6];
    int8_t bias;
} SfShellGroup;
typedef struct SfShellParticle {
    int32_t x, y, z, w;
    int32_t vx, vy, vz;
    struct SfShellParticle *next;
    uint32_t colour;
    int16_t angle;
    int16_t life;
    int8_t spin;
    uint8_t index;
    uint8_t pad2a[6];
    uint8_t poly[0x44];
} SfShellParticle;
void ParticleUpdateShell(SfShellGroup *group)
{
    typedef struct { int32_t x, y, z, pad; } SfShellVec;
    extern uint8_t player2UpdateFlag;
    extern uint8_t *camera2Particle;
    extern int16_t cosTable[];
    extern SfShellParticle *D_801224B8;
    extern int32_t D_8012252C;
    extern void EGSDisplayTransformWorldToScreen(void *world, SfShellVec *screen);
    extern void ParticleFree(SfShellGroup *group, SfShellParticle *p, SfShellParticle *prev);
    extern void particleUpdatePolyCamera2(SfShellParticle *p);
    SfShellVec s;
    SfShellVec tail;
    SfShellParticle *p;
    SfShellParticle *prev = 0;
    SfShellParticle *next;
    SfShellParticle *q;
    uint8_t *poly;
    int32_t depth;
    int32_t bias;

    for (p = (SfShellParticle *)group->first; p != 0; p = next) {
        next = p->next;
        q = p;
        if (!player2UpdateFlag)
            p->life--;
        if (p->life == 0) {
            ParticleFree(group, p, prev);
            continue;
        }
        poly = p->poly;
        tail.x = p->x + (cosTable[(p->angle >> 7) & 31] >> 10);
        tail.y = p->y;
        tail.z = p->z + (-cosTable[((p->angle + 1024) >> 7) & 31] >> 10);
        if (player2UpdateFlag)
            poly = camera2Particle + p->index * 96 + 4;
        EGSDisplayTransformWorldToScreen(p, &s);
        if (s.z > 0) {
            *(int32_t *)(poly + 0x14) = -(s.y << 16) + (uint16_t)s.x;
            EGSDisplayTransformWorldToScreen(&tail, &s);
            if (s.z > 0) {
                *(int32_t *)(poly + 0x10) = -(s.y << 16) + (uint16_t)s.x;
                depth = (s.z >> 2) - (s.z >> 4) + (bias = group->bias - 16);
                if (depth < 0)
                    depth = 0;
                *(int16_t *)(poly + 4) = depth;
            }
        }
        if (s.z <= 0) {
            if (!gMultiPlayerFlag) {
                ParticleFree(group, q, prev);
            } else {
                *(int32_t *)(poly + 0x10) = *(int32_t *)(poly + 0x14) = 0x4000400;
                prev = p;
            }
        } else if (!player2UpdateFlag) {
            p->angle += p->spin;
            p->x += p->vx;
            p->vy += group->gravity;
            p->y += p->vy >> 12;
            p->z += p->vz;
            if (p->y < group->floor) {
                ParticleFree(group, p, prev);
                D_801224B8 = p;
            } else {
                prev = p;
            }
        }
        if (gMultiPlayerFlag && !player2UpdateFlag)
            particleUpdatePolyCamera2(q);
    }
    if (group->first == 0)
        D_8012252C = 0;
}

/* SF3 unit: ss_update_and_display | ssUpdateAndDisplay */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_ss_update_and_display.c; names from the SF2 SYPHON.MAP. */

void ssUpdateAndDisplay(void)
{
    extern uint8_t *groupUpdateList;
    extern uint8_t *particleGroupPool;
    extern void (*updateFunc[])(uint8_t *);
    extern void (*drawFunc[])(uint8_t *);
    int i = 0;

    while (groupUpdateList[i] != 255) {
        int id = groupUpdateList[i];
        uint8_t *group = particleGroupPool + id * 60;
        if (group[47]) {
            group[47]--;
        } else {
            int state = *(int *)(group + 52);
            if (state != 7) {
                if ((unsigned int)(state - 1) < 2) {
                    SysPostMessage(9, 5, 0, *(short *)(group + 40), 0, 0, 0, 0);
                } else {
                    updateFunc[state](group);
                }
            }
            if (*(int *)(group + 56) != 5 && drawFunc[*(int *)(group + 56)]) {
                drawFunc[*(int *)(group + 56)](group);
            }
        }
        if (id == groupUpdateList[i]) {
            i++;
        }
    }
}

/* SF3 unit: particle_update_fire_light | ParticleUpdateFireLight */
#include "sf3/recovered.h"

void ParticleUpdateFireLight(void)
{
    extern uint8_t *fireLightGroup;
    extern uint8_t *prevFireLightGroup;
    extern int16_t fireLightScale;
    extern int32_t fireLightPos[];
    extern uint8_t mPointSrcLights[];
    extern uint8_t gMultiPlayerFlag_l[] __asm__("gMultiPlayerFlag");
    extern uint8_t sf_particle_update_fire_light_fader_8011f750;
    extern uint8_t sf_particle_update_fire_light_blast_mark_flag_8011f751;
    extern int rand(void);
    extern void EGSDisplayPointSourceParams_l(uint8_t *light, int32_t radius, uint32_t color) __asm__("EGSDisplayPointSourceParams");
#define fader sf_particle_update_fire_light_fader_8011f750
#define blastMarkFlag sf_particle_update_fire_light_blast_mark_flag_8011f751
    int32_t v;
    uint32_t color;

    if (fireLightGroup != prevFireLightGroup) {
        blastMarkFlag = 0;
        if (fireLightGroup != 0) {
            if (prevFireLightGroup == 0) {
                if (*(int32_t *)(mPointSrcLights + 56) == 0)
                    EGSDisplayPointSourceOn((uint32_t *)(mPointSrcLights + 56));
                fader = 4;
            }
        } else {
            fader = 16;
        }
        prevFireLightGroup = fireLightGroup;
    }
    if (fireLightGroup != 0) {
        if (fader != 0)
            fader--;
        v = ((4 - fader) << 5) + (rand() & 0x1F);
        color = (((v >> 1) + (rand() & 0x1F)) << 8) + v;
        fader = 4;
        if (*(uint32_t *)(fireLightGroup + 8) & 0x100000) {
            if (gMultiPlayerFlag_l[0] == 0)
                color |= 0x80000000;
            *(uint32_t *)(fireLightGroup + 8) &= ~0x100000;
            blastMarkFlag = 1;
        }
        EGSDisplayPointSourceParams_l(mPointSrcLights + 56, fireLightScale * 2 + 100, color);
        EGSFrameSetPosition(*(SfFrame **)(mPointSrcLights + 100), 0, (uint32_t *)fireLightPos);
    } else {
        if (fader != 0) {
            v = fader * 8 + 15;
            fader--;
            EGSDisplayPointSourceParams_l(mPointSrcLights + 56, fireLightScale * 2 + 100, ((v >> 1) << 8) + v);
        }
        if (fader == 0 && *(int32_t *)(mPointSrcLights + 56) != 0) {
            EGSDisplayPointSourceOff((uint32_t *)(mPointSrcLights + 56));
            prevFireLightGroup = 0;
        }
    }
#undef fader
#undef blastMarkFlag
}

/* SF3 unit: particle_update | ParticleUpdate */
typedef int int32_t; typedef short int16_t; typedef unsigned short uint16_t; typedef unsigned char uint8_t; typedef unsigned int uint32_t; typedef signed char int8_t;
#include "sf3/scratchpad.h"

/* SF3 MAIN 0x800791AC (1648 bytes). ParticleUpdate: SF2 prototype SYPHON.MAP name (0x80073A68). Own SF3
 * reconstruction from the retail disassembly; no SF1/SF2 source exists. Per-frame particle system update:
 * camera/target object caching, hit-reaction sound gate, retirement of finished mode-6 particles (sound stop,
 * impact effect), the aim-vector block written to D_80133250, the ambient loop-sound fade, HUD message
 * counters, and the scratchpad-stack call of func_80078E94 through the established sf3/scratchpad.h macro
 * (inline asm, allowed by user decision). The two small helpers are GNU nested inline functions, the form
 * that reproduces gcc 2.7.2's inlining of file-local helpers. Byte-exact. */
void ParticleUpdate(void)
{
    typedef struct { int32_t x, y, z; } SfVec;
    extern uint8_t *D_8012D79C;
    extern uint8_t *D_8012DD30;
    extern uint8_t D_80122374;
    extern int32_t D_80122354;
    extern uint8_t D_80122548;
    extern uint8_t **D_801224C0;
    extern uint8_t *D_801224C4;
    extern int32_t D_801224B8;
    extern int32_t D_801224BC;
    extern int16_t D_8012258C;
    extern uint8_t *D_80122554;
    extern int16_t D_8012253C;
    extern uint8_t D_80122538;
    extern uint8_t *D_80122540;
    extern uint8_t *D_8012255C;
    extern int16_t D_80122514;
    extern int16_t D_80122520;
    extern uint8_t D_80122530;
    extern uint8_t D_80122588;
    extern int32_t D_80122524;
    extern SfVec D_80133250;
    extern int32_t D_80133260[];
    extern struct { int32_t on; int32_t snd[9]; } D_80136970;
    extern int32_t D_80136998;
    extern int32_t D_801369A0;
    extern void func_8002B608(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern void func_8008A1D0(void);
    extern void func_80078FD0(void);
    extern void func_80072680(void);
    extern void func_8006EFBC(uint8_t *p, int32_t a, int32_t b);
    extern void func_80017A38(int32_t *s);
    extern void func_8008EBFC(int32_t id, SfVec *pos, int32_t mode);
    extern void func_80073250(int32_t id);
    extern void func_8006F28C(uint8_t *p);
    extern void func_8008F114(int32_t id, SfVec *pos, int32_t a, int32_t b);
    extern void func_80073B74(uint8_t *p);
    extern void func_80065980(uint8_t *obj, SfVec *pos);
    extern void func_800258D4(int32_t a, int32_t b, int32_t *c);
    extern void func_800179D4(int32_t *s, int32_t a, int32_t c);
    extern void func_80013AF0(uint8_t **cam);
    extern void func_80078E94(void);
    extern void func_8008FA58(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void func_80077D7C(void);
    auto inline uint8_t isHit(int32_t e);
    auto inline void getPos(uint8_t *o, SfVec *v);
    uint8_t *player = D_8012D79C;
    uint8_t *p;
    int32_t i;
    int32_t e;
    int32_t h;
    int32_t id;
    int32_t kind;
    int32_t vol;
    SfVec pos;
    SfVec a;
    SfVec b;
    auto inline void getPos(uint8_t *o, SfVec *v)
    {
        v->x = *(int32_t *)(o + 0x14);
        v->y = *(int32_t *)(o + 0x18);
        v->z = *(int32_t *)(o + 0x1C);
        v->y = -v->y;
    }
    auto inline uint8_t isHit(int32_t e)
    {
        int32_t r = 0;
        if (e == 22 || e == 20 || e == 21 || e == 11 || e == 38)
            r = 1;
        return r;
    }

    D_801224C0 = **(uint8_t ****)(*(uint8_t **)(player + 0x20) + 0xF8);
    D_80122548 = 0;
    if (D_80122374)
        D_801224C4 = **(uint8_t ***)(*(uint8_t **)(D_8012DD30 + 0x20) + 0xF8);
    D_801224B8 = 0;
    D_801224BC = 0;
    if (D_8012258C && D_80122554 && *(int16_t *)(*(uint8_t **)(player + 0x18) + 8) > 0) {
        if (*(int32_t *)(*(uint8_t **)(player + 0x20) + 0x21C)) {
            if (isHit(*(int32_t *)(*(uint8_t **)(player + 0x20) + 0xE4)))
                goto skip;
        }
        func_8002B608(0x18, 4, *(int16_t *)(player + 2), *(int16_t *)(D_80122554 + 0x28), 0, 0, 0, 0);
    }
skip:
    func_8008A1D0();
    func_80078FD0();
    if (D_8012253C > 0) {
        if (!D_80122538)
            func_80072680();
        for (i = 0; D_80122540[i] != 0xFF; i++) {
            p = D_8012255C + D_80122540[i] * 0x3C;
            if (*(int32_t *)p != 0) {
                if (p[0x2F] == 0) {
                    if (*(int16_t *)(p + 0x20) != 0) {
                        if (*(int32_t *)(p + 0x34) == 6) {
                            id = *(int16_t *)(p + 0x22);
                            kind = *(int16_t *)(p + 0x28);
                            pos.x = *(int16_t *)(p + 0xC);
                            pos.y = *(int16_t *)(p + 0xE);
                            pos.z = *(int16_t *)(p + 0x10);
                            func_8006EFBC(p, *(int32_t *)p, 0);
                            i--;
                            if (D_80136970.snd[0]) {
                                func_80017A38(D_80136970.snd);
                            }
                            if (kind) {
                                e = 1;
                                if (D_80122374)
                                    e = 3;
                                func_8008EBFC(id, &pos, e);
                            } else {
                                func_80073250(*(int16_t *)(p + 0x1E));
                                func_8006F28C(p);
                                func_8008F114(id, &pos, 0, 0x1B);
                            }
                        }
                        *(int16_t *)(p + 0x20) = 0;
                    }
                } else if (*(int32_t *)(p + 0x34) == 6) {
                    func_80073B74(p);
                }
            }
        }
        if (D_80122514) {
            if (*(int32_t *)(*(uint8_t **)(player + 0x20) + 0x21C) == 0) {
                func_80065980(player, &D_80133250);
            } else {
                getPos(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(player + 8) + 0x18) + 0x2C), &D_80133250);
                getPos(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(player + 8) + 0x18) + 0x14), &a);
                D_80133250.x += D_80133250.x - a.x;
                D_80133250.y -= 64;
                D_80133250.z += D_80133250.z - a.z;
                getPos(*D_801224C0, &b);
                getPos(**(uint8_t ***)(*(uint8_t **)(player + 8) + 0x18), &a);
                D_80133250.x += b.x - a.x;
                D_80133250.z += b.z - a.z;
            }
            func_800258D4(D_801369A0, 0, D_80133260);
        } else if (D_80136970.on && D_80136970.snd[0]) {
            vol = D_80136998 - (D_80136998 >> 3);
            func_800179D4(D_80136970.snd, 300, (vol << 16) + ((vol >> 1) << 8) + (vol >> 1));
            D_80136998 = vol;
            if (vol < 16)
                func_80017A38(D_80136970.snd);
        }
        h = *(int16_t *)(*(uint8_t **)(player + 0xC) + 0x10A);
        if (h >= -31999)
            D_80122520 = h;
        func_80013AF0(D_801224C0);
        SF_SCRATCHPAD_CALL(func_80078E94());
        if (D_801224B8)
            func_8008FA58(2, 0x17, 0, D_801224B8);
        if (D_801224BC && !(D_80122354 & 1) && D_80122530 < 2) {
            if (D_80122588 >= 9)
                func_8008FA58(0, 0xF, 0, D_801224BC);
            else
                func_8008FA58(0, 0xE, 0, D_801224BC);
            D_80122530++;
            D_80122524 = D_80122354;
        }
        if (D_80122530 && (uint32_t)(D_80122354 - D_80122524) > 20)
            D_80122530 = 0;
        if (D_80122374)
            func_80077D7C();
    }
    func_8002B608(0xE, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}

/* SF3 unit: particle_hotbox | ParticleHotbox */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_hotbox.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ParticleHotbox(int *box, int flag)
{
    struct vec4 { int w[4]; };
    extern unsigned char particleHotboxFlag;
    extern struct vec4 particleHotboxPos;
    extern int particleHotboxDepth;
    extern int particleHotboxWidth;
    particleHotboxFlag = flag;
    if (flag) {
        particleHotboxPos = *(struct vec4 *)(box + 1);
        if (box[13] > box[15]) {
            particleHotboxDepth = box[13];
            particleHotboxWidth = box[15];
        } else {
            particleHotboxDepth = box[15];
            particleHotboxWidth = box[13];
        }
    }
}


/* SF3 unit: particle_weather_z_offset | particleWeatherZOffset */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_weather_zoffset.c; names from the SF2 SYPHON.MAP. */

int particleWeatherZOffset(int *pos, int *dir)
{
    extern unsigned char particleHotboxFlag;
    extern int particleHotboxPos[];
    extern int particleHotboxDepth;
    extern int particleInHotboxCounter;
    extern int sf_weather_z_offset_8011f16c;
    extern int SquareRoot0(int);
    int target;
    if (particleHotboxFlag) {
        int dx = pos[0] - particleHotboxPos[0];
        int dz = pos[2] - particleHotboxPos[2];
        if (dir[0] * dx + dir[2] * dz <= 0)
            target = particleHotboxDepth;
        else {
            target = (particleHotboxDepth >> 1) - SquareRoot0(dx * dx + dz * dz);
            if (target < 0)
                target = 0;
            target += 1000;
        }
        if (sf_weather_z_offset_8011f16c < target)
            sf_weather_z_offset_8011f16c += 200;
        else
            sf_weather_z_offset_8011f16c = target;
        if (particleInHotboxCounter < 255)
            particleInHotboxCounter++;
    } else {
        sf_weather_z_offset_8011f16c -= 200;
        if (sf_weather_z_offset_8011f16c < 0)
            sf_weather_z_offset_8011f16c = 0;
        particleInHotboxCounter = 0;
    }
    return sf_weather_z_offset_8011f16c;
}

/* SF3 unit: particle_floor_obj_dispatch | ParticleFloorObjDispatch */
#include "sf3/recovered.h"

/* ParticleFloorObjDispatch 0x800799A8 (324 bytes): SF2 prototype SYPHON.MAP name. Fresh C from the SF3
 * disassembly (copilot round 9), following VIRTUALObjDispatch. Handles messages 16/17 (sets/clears the
 * particle floor height from the object), 39, 40 and 2, then forwards to the object handler. Keys:
 * built with -G8; gameObjectsInfo is an unsized array alias so retail's lui addressing is kept. */
typedef struct {
    uint16_t type;
    uint16_t pad2;
    int32_t sender;
    int32_t id;
    int32_t data;
    uint8_t *gobj;
} PfoMsg;

extern int32_t gParticleFloorY;
extern uint8_t *objectsInfo[] __asm__("gameObjectsInfo");
extern void func_80168288(uint8_t *info, int32_t id, int32_t cls);

void ParticleFloorObjDispatch(PfoMsg *msg)
{
    uint8_t *base = objectsInfo[0];
    int16_t sid = msg->id;
    uint8_t *info = base + sid * 76;
    uint8_t *obj = info;
    int32_t id = msg->id;
    int32_t cls = base[msg->id * 76 + 42];

    if (msg->type == 16) {
        if (!(info[36] & 4)) {
            gParticleFloorY = *(int32_t *)(msg->gobj + 8) - (*(int32_t *)(msg->gobj + 56) >> 1);
            info[36] |= 4;
        }
    } else if (msg->type == 17) {
        if (info[36] & 4) {
            gParticleFloorY = 0x80000001;
            info[36] &= ~4;
        }
    } else if (msg->type == 39) {
        *(int32_t *)msg->data = info[36];
    } else if (msg->type == 40) {
        int32_t v = *(int32_t *)msg->data;

        info[36] = v;
        if (v & 4)
            info[36] = v & ~4;
    } else if (msg->type == 2) {
        func_80168288(obj, id, cls);
    }
}

