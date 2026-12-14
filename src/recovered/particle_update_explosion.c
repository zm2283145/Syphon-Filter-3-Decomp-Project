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
    extern void sf_func_80076778(uint8_t *, int32_t);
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
                    sf_func_80076778(p, textureId);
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
