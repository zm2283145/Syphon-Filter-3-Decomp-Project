/* SF3 unit: obj_snow_dispatch | SF3ObjSnowDispatch */
/* Adapted from SF2 src/recovered/bnr_obj_snow_dispatch.c, OBJ_SNOW_0000.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include <stdint.h>
typedef uint32_t SfAddress;
extern uint8_t *gameObjectsInfo;
extern uint32_t *gGobjArray;
extern uint32_t gExeTick;
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

/* The same object index arrives as a halfword for the configuration and
 * as a full word for events. SF3 omits both SF2 level checks. */
#ifdef SF_PS1_MATCHING
#define SNOW_REGISTER(name) __asm__(name)
#else
#define SNOW_REGISTER(name)
#endif
void SF3ObjSnowDispatch(uint8_t *message)
{
    typedef struct { int32_t x, y, z, pad; } Wind;
    extern uint8_t *sf3SnowParticleGroup;
    extern int16_t sf3SnowEnabled;
    extern int16_t snowObjectID;
    extern uint8_t sf3SnowPrimary;
    extern uint8_t sf3SnowActive;
    extern uint8_t externalWindFlag;
    extern int32_t particleWindX, particleWindY, particleWindZ;
    extern uint8_t snowWindEnabled;
    extern const Wind snowInitialWind;
    extern void SF3ObjSnowUpdateGroup(uint8_t *group);
    extern void SF3ObjSnowUpdateParticles(int32_t id);
    extern void SF3ObjSnowReleaseGroup(void);
    extern void SF3ObjSnowSpawnGroup(void);
    int32_t infoIndex = *(int16_t *)(message + 8);
    int32_t command = *(uint16_t *)message;
    uint8_t *infoBase = gameObjectsInfo;
    uint8_t *info;
    register int32_t objectID SNOW_REGISTER("$3");

    info = infoBase + infoIndex * 76;
#ifdef SF_PS1_MATCHING
    __asm__ volatile ("" : : "r"(info) : "memory");
#endif
    objectID = *(int32_t *)(message + 8);

    if (command == 9) {
        SF3ObjSnowUpdateGroup(sf3SnowParticleGroup);
    } else if (command == 24) {
        int32_t senderID = *(int32_t *)(message + 4);
        SfAddress *senders = (SfAddress *)gGobjArray;
        register uintptr_t senderOffset SNOW_REGISTER("$3");
        uint8_t *sender;
        uint32_t *senderState;

        senderOffset = senderID * sizeof(SfAddress);
        sender = (uint8_t *)(uintptr_t)*(SfAddress *)(senderOffset + (uintptr_t)senders);
        senderState = *(uint32_t **)(sender + 0x1c);

        if ((!senderState || (*senderState & 0x80)) && sf3SnowEnabled &&
            !((gExeTick + objectID) & 31))
            SF3ObjSnowUpdateParticles(senderID);
    } else if (command == 4) {
        SF3ObjSnowReleaseGroup();
        sf3SnowEnabled = 0;
        info[0x24] = 0;
    } else if (command == 39) {
        **(uint32_t **)(message + 12) = info[0x24];
    } else if (command == 40) {
        int32_t signal;
        info[0x24] = **(uint32_t **)(message + 12);
        signal = info[0x24] ? 5 : 4;
        SysPostMessage(signal, 5, *(int32_t *)(message + 8), *(int32_t *)(message + 8), 0, 0, 0, 0);
    } else if (command == 2) {
        snowWindEnabled = infoBase[objectID * 76 + 0x4a] & 1;
        if (!snowWindEnabled) {
            struct { Wind vector; int32_t reserved[2]; } wind;
            wind.vector = snowInitialWind;
            externalWindFlag = 1;
            particleWindX = wind.vector.x;
            particleWindY = wind.vector.y;
            particleWindZ = wind.vector.z;
        }
        snowObjectID = *(int32_t *)(message + 8);
        command = 5;
    }

    if (command == 5) {
        info[0x24] = 1;
        sf3SnowEnabled = 1;
        SF3ObjSnowSpawnGroup();
        if (sf3SnowParticleGroup)
            *(int16_t *)(sf3SnowParticleGroup + 0x28) = snowObjectID;
        command = 25;
    }
    if (command == 25) {
        int32_t first = *(volatile int32_t *)(message + 8);
        uint8_t *settings = *(uint8_t * volatile *)&gameObjectsInfo;
        int32_t second = *(volatile int32_t *)(message + 8);
        uintptr_t scaledFirst;
        uint8_t *firstInfo;
        register int32_t primary SNOW_REGISTER("$3");
        int32_t secondary;
        scaledFirst = first * 19;
        firstInfo = (uint8_t *)((scaledFirst << 2) + (uintptr_t)settings);
        primary = *(uint16_t *)(firstInfo + 0x4a);
        secondary = *(uint16_t *)(settings + second * 76 + 0x4a);
        primary &= 2;
        primary = !primary;
        primary <<= 1;
        secondary &= 2;
        secondary = !secondary;
        secondary <<= 1;
        sf3SnowPrimary = primary;
        sf3SnowActive = secondary;
    }
}

/* SF3 unit: obj_snow_update_particles | SF3ObjSnowUpdateParticles */
#include "sf3/recovered.h"

void SF3ObjSnowUpdateParticles(int32_t id)
{
    typedef struct { int32_t x, y, z, pad; } SnowVec;
    typedef struct SnowP { int32_t x; int32_t y; int32_t z; uint32_t pad0c; int32_t vx, vy, vz; struct SnowP *next; uint8_t pad20[6]; int16_t h26; uint8_t pad28[0x3C]; int16_t h64; } SnowP;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Info;
    extern uint32_t particleInitFlag;
    extern int32_t rand(void);
    extern void ParticleInitEmitterPoint(SnowVec *v);
    extern void ParticleInitNegativeDirection(SnowVec *v, int32_t a, int32_t b);
    extern SnowP **ParticleInitEffectTexture(int32_t a, int32_t b, int32_t c);
    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            int32_t shift = bit & 31;
            return bits[word] & (1 << shift);
        }
    }
    uint8_t *obj;
    int32_t *m;
    int16_t *h;
    SnowP **e;
    SnowP *p;
    int32_t set;
    SnowVec a;
    SnowVec b;

    obj = (uint8_t *)gGobjArray[id];
    if ((obj == gPlayerInfo || obj == gPlayer2Info) && *(int32_t *)(*(uint8_t **)(obj + 0x20) + 0x21C) != 0)
        return;
    m = **(int32_t ***)(*(uint8_t **)(obj + 8) + 0x18);
    a.x = m[5];
    a.y = m[6];
    a.z = m[7];
    a.y = -a.y + 11;
    h = **(int16_t ***)(*(uint8_t **)(obj + 8) + 0x18);
    b.x = h[2];
    b.y = h[5];
    b.z = h[8];
    b.y = -b.y;
    ParticleInitLifeColorNoInfrared(8, 0x646464);
    ParticleInitEmitterPoint(&a);
    ParticleInitNegativeDirection(&b, 0, 3);
    particleInitFlag = 0;
    e = ParticleInitEffectTexture(6, 100, -1);
    if (e == 0)
        return;
    p = *e;
    set = testBit(*(uint32_t **)(obj + 0x10), 1) != 0;
    b.x = (p->vx >> 3) + (p->vx >> 5);
    b.y = (p->vy >> 3) + (p->vx >> 5);
    b.z = (p->vz >> 3) + (p->vz >> 5);
    while (p != 0) {
        p->vx += b.x;
        p->vy += b.y;
        p->vz += b.z;
        b.x <<= 1;
        b.y <<= 1;
        b.z <<= 1;
        p->x -= p->vx;
        p->z -= p->vz;
        if (!set)
            p->h64 = p->h64 > 1;
        p->h26 = p->h64 - (rand() & 3);
        p = p->next;
    }
    *((uint8_t *)e + 0x2E) = EGSDisplayHMDSortOffset(gCameraArray, *(uint8_t **)(obj + 8)) + 20;
}

/* SF3 unit: obj_snow_start_particles | SF3ObjSnowStartParticles */
#include <stdint.h>

register const uint8_t *module __asm__("$23");

typedef struct {
    uint32_t v[3];
    uint32_t pad;
} Direction;

typedef struct {
    uint8_t reserved[36];
    int16_t fade;
    uint8_t reserved2[18];
    int32_t kind;
} ParticleGroup;

extern uint16_t particleInitRadius;
extern void ParticleInitAngle(uint32_t, uint32_t, uint32_t);
extern void ParticleInitLifeColor(uint32_t, uint32_t);
extern void ParticleInitDirection(const Direction *, int32_t, uint32_t);
extern void *ParticleStart(int32_t, int32_t, int32_t);

ParticleGroup *SF3ObjSnowStartParticles(int32_t count)
{
    register const uint8_t *cursor __asm__("$5");
    register uint16_t radius __asm__("$2");
    Direction direction;
    ParticleGroup *group;

    /* Preserve the native frame save and S7-relative vector copy order. */
    __asm__ volatile ("" : "=r"(count) : "0"(count) : "$31");
    cursor = module;
    __asm__ ("" : "=r"(cursor) : "0"(cursor));
    cursor += 0xE00;
    __asm__ ("" : "=r"(cursor) : "0"(cursor));
    direction.v[0] = ((const Direction *)cursor)->v[0];
    direction.v[1] = ((const Direction *)cursor)->v[1];
    direction.v[2] = ((const Direction *)cursor)->v[2];
    __asm__ volatile ("" : : : "memory");
    direction.pad = ((const volatile Direction *)cursor)->pad;
    __asm__ volatile ("" : : "m"(direction));

    ParticleInitAngle(1365, 1023, 255);
    ParticleInitLifeColor(3, 0);
    ParticleInitDirection(&direction, 0, 0);
    radius = 8;
    __asm__ ("" : "=r"(radius) : "0"(radius));
    particleInitRadius = radius;
    group = ParticleStart(count, 2, 2);
    if (group != 0) {
        group->kind = 5;
        group->fade = -2630;
    }
    return group;
}

/* SF3 unit: obj_snow_spawn_group | SF3ObjSnowSpawnGroup */
#include <stdint.h>

register const uint8_t *module __asm__("$23");

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} SnowPlayer;

typedef struct {
    int32_t axes[4];
} SnowVector;

extern const SnowPlayer *gPlayerInfo;
extern void *sf3SnowParticleGroup;
extern uint8_t sf3SnowActive;
extern uint32_t particleInitFlag;
extern void ObjectIDGetPosition(int16_t id, int32_t *position);
extern void ParticleInitEmitterMask(const SnowVector *position, const SnowVector *mask);
extern void *SF3ObjSnowStartParticles(int32_t count);

void SF3ObjSnowSpawnGroup(void)
{
    struct {
        SnowVector mask;
        SnowVector position;
    } frame;
    void *group = sf3SnowParticleGroup;

    sf3SnowActive = 2;
    if (!group) {
        register const uint8_t *base __asm__("$6");
        register const SnowVector *source __asm__("$6");
        register SnowVector *position __asm__("$16") = &frame.position;
        register int32_t x __asm__("$3");
        register int32_t y __asm__("$4");
        register int32_t z __asm__("$5");
        register const SnowVector *emitter_position __asm__("$4");
        register const SnowVector *emitter_mask __asm__("$5");
        int32_t scale_x, scale_y, scale_z;
        void *created;

        /* Keep the vector copy and subsequent scaling in the retail load/store order. */
        __asm__ volatile ("" : "=r"(position) : "0"(position));
        base = module;
        __asm__ ("" : "=r"(base) : "0"(base));
        source = (const SnowVector *)(base + 0xE10);
        __asm__ ("" : "=r"(source) : "0"(source));
        x = source->axes[0];
        y = source->axes[1];
        z = source->axes[2];
        __asm__ volatile ("" : : "r"(x), "r"(y), "r"(z) : "memory");
        frame.mask.axes[0] = x;
        frame.mask.axes[1] = y;
        frame.mask.axes[2] = z;
        __asm__ volatile ("" : : : "memory");
        x = source->axes[3];
        __asm__ ("" : "=r"(x) : "0"(x));
        frame.mask.axes[3] = x;
        __asm__ volatile ("" : : : "memory");
        ObjectIDGetPosition(gPlayerInfo->id, position->axes);
        x = 0x02000400;
        emitter_position = position;
        scale_x = frame.position.axes[0];
        __asm__ volatile ("" : "=r"(scale_x) : "0"(scale_x), "r"(emitter_position));
        emitter_mask = &frame.mask;
        __asm__ volatile ("" : "=r"(x), "=r"(scale_x), "=r"(emitter_position), "=r"(emitter_mask)
                              : "0"(x), "1"(scale_x), "2"(emitter_position), "3"(emitter_mask) : "memory");
        particleInitFlag = x;
        scale_z = frame.position.axes[2];
        frame.position.axes[0] = (uint32_t)scale_x << 4;
        scale_y = frame.position.axes[1];
        __asm__ volatile ("" : "=r"(scale_y) : "0"(scale_y), "r"(scale_z) : "memory");
        frame.position.axes[2] = (uint32_t)scale_z << 4;
        __asm__ volatile ("" : "=r"(scale_y) : "0"(scale_y) : "memory");
        frame.position.axes[1] = (uint32_t)scale_y << 4;
        ParticleInitEmitterMask(emitter_position, emitter_mask);
        created = SF3ObjSnowStartParticles(70);
        if (created)
            sf3SnowParticleGroup = created;
    }
}

/* SF3 unit: obj_snow_release_group | SF3ObjSnowReleaseGroup */
#include <stdint.h>

extern int32_t sf3SnowParticleGroup;
extern uint8_t sf3SnowActive;
extern void ParticleGroupFree(int32_t);

void SF3ObjSnowReleaseGroup(void)
{
    int32_t group = sf3SnowParticleGroup;

    sf3SnowActive = 0;
    if (group != 0) {
        ParticleGroupFree(group);
        sf3SnowParticleGroup = 0;
    }
}

/* SF3 unit: obj_snow_update_group | SF3ObjSnowUpdateGroup */
/* Adapted from SF2 src/recovered/bnr_obj_snow_update.c, OBJ_SNOW_07B4.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include <stdint.h>

#ifdef SF_PS1_MATCHING
#define SNOW_REG(reg) __asm__(reg)
#else
#define SNOW_REG(reg)
#endif

/* OBJ_SNOW.BNR +0x78C, called by BAL at +0x58.
 * Wrap snow particles around the camera and update their triangle packets. */
void SF3ObjSnowUpdateGroup(uint8_t *group)
{
    typedef struct {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct {
        uint32_t tag;
        int16_t depth, type;
        uint32_t data, color, xy0, xy1, xy2;
    } Packet;
    typedef struct SnowParticle {
        int32_t x, y, z;
        uint8_t pad[16];
        struct SnowParticle *next;
        union {
            struct { unsigned wrapped:24, flags:8; } bits;
            uint32_t word;
        } state;
        int16_t angle;
        int16_t unused;
        int8_t rotation;
        uint8_t speed;
        int16_t angle1, angle2, pad2;
        Packet packet;
    } Particle;
    extern uint8_t *gPlayerInfo;
    extern int32_t particleWeatherZOffset(int32_t *, int32_t *);
    extern int32_t targetDistanceLimit;
    extern int32_t particleInHotboxCounter;
    extern uint8_t snowWindEnabled;
    extern int32_t particleWind[];
    extern void EGSDisplayTransformWorldToScreen(Vec *, Vec *);
    extern int16_t cosTable[];
    Vec center, dir, pos, screen;
    uint8_t *player = gPlayerInfo;
    uint8_t **camera = *(uint8_t ***)(*(uint8_t **)(*(uint8_t **)(player + 32) + 248));
    Particle *current = *(Particle **)group;
    int32_t fall = *(int16_t *)(group + 36) >> 5;
    int32_t offset, floor;
    uint8_t *frame, *dirFrame, *posFrame;

    frame = *camera;
    center.x = *(int32_t *)(frame + 20);
    center.y = *(int32_t *)(frame + 24);
    center.z = *(int32_t *)(frame + 28);
    center.y = -center.y;
    dirFrame = *camera;
    dir.x = *(int16_t *)(dirFrame + 4);
    dir.y = *(int16_t *)(dirFrame + 10);
    dir.z = *(int16_t *)(dirFrame + 16);
    dir.y = -dir.y;
    center.x += (dir.x >> 2) - (dir.x >> 4);
    center.y += (dir.y >> 2) - (dir.y >> 4);
    center.z += (dir.z >> 2) - (dir.z >> 4);
    posFrame = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(player + 8) + 24) + 52);
    pos.x = *(int32_t *)(posFrame + 20);
    pos.y = *(int32_t *)(posFrame + 24);
    pos.z = *(int32_t *)(posFrame + 28);
    pos.y = -pos.y;
    offset = particleWeatherZOffset(&pos.x, &dir.x) + 1;
    if (offset > targetDistanceLimit * 2 / 3 && particleInHotboxCounter >= 20)
        offset = -1;
    floor = (center.y - 160) * 16;

    while (current) {
        Particle *p = current;
        int32_t wrapped = p->state.bits.wrapped;
        int32_t angle, light, x, y;
        uint32_t color, command;
        int32_t zsum, depth, bias;
        register Packet *packet SNOW_REG("$17");

        if (p->x < (center.x - 511) * 16) {
            if (wrapped) p->x += 16368;
            wrapped = 1;
        }
        if (p->x > (center.x + 511) * 16) {
            if (wrapped) p->x -= 16368;
            wrapped = 1;
        }
        if (p->y < floor) {
            if (wrapped) p->y += 8000;
            wrapped = 1;
        }
        if (p->y > floor + 8000) {
            if (wrapped) p->y -= 8000;
            wrapped = 1;
        }
        if (p->z < (center.z - 511) * 16) {
            if (wrapped) p->z += 16368;
            wrapped = 1;
        }
        if (p->z > (center.z + 511) * 16) {
            if (wrapped) p->z -= 16368;
            wrapped = 1;
        }
        if (wrapped) {
            if (!offset) p->state.word |= 0x08000000;
            p->state.bits.wrapped = !p->state.bits.wrapped;
        }

        if (snowWindEnabled) {
            p->x += 40 + (particleWind[0] * 2 - p->speed);
            p->y += fall - ((p->speed - 40) >> 1);
            p->z += 40 + (particleWind[2] * 2 - p->speed);
        } else {
            p->x += 40 - p->speed;
            p->y += fall - ((p->speed - 40) >> 2);
            p->z += 40 - p->speed;
        }

        p->angle += p->rotation;
        angle = p->angle;
        screen.x = p->x >> 4;
        screen.y = p->y >> 4;
        screen.z = p->z >> 4;
        EGSDisplayTransformWorldToScreen(&screen, &screen);

        packet = &p->packet;
        if (screen.z <= 0 || offset < 0 || (p->state.word & 0x08000000)) {
            packet->xy0 = packet->xy1 = packet->xy2 = 0x04000400;
            if (offset > 0) p->state.word &= ~0x08000000;
        } else {
            zsum = screen.z + offset;
            depth = (zsum >> 2) - (zsum >> 4);
            bias = *(int8_t *)(group + 46) - 16;
            depth += bias;
            if (depth < 0) depth = 0;
            p->packet.depth = depth;
            light = screen.z + (offset >> 1);
            if (light > 1400) light = 1400;
            light = ((1400 - light) >> 3) + 60;
            if (light > 255) light = 255;
            if (wrapped) light >>= 1;

            x = screen.x + (cosTable[(angle >> 7) & 31] >> 11);
            y = screen.y + (-cosTable[((angle + 1024) >> 7) & 31] >> 11);
            p->packet.xy0 = ((uint32_t)-y << 16) + (x & 65535);

            x = screen.x + (cosTable[((angle + p->angle1) >> 7) & 31] >> 11);
            y = screen.y + (-cosTable[(((angle + p->angle1) + 1024) >> 7) & 31] >> 11);
            p->packet.xy1 = ((uint32_t)-y << 16) + (x & 65535);
            color = (light << 16) + (light << 8) + light;

            /* Keep the final corner's temporaries live across the color update. */
            {
                register int32_t sine SNOW_REG("$5");
                int32_t rot;
                register int32_t cy SNOW_REG("$8");
                register int32_t cx SNOW_REG("$7");

                rot = angle + p->angle2;
                cx = screen.x;
                cy = screen.y;
                x = cx + (cosTable[(rot >> 7) & 31] >> 11);
                sine = -cosTable[((rot + 1024) >> 7) & 31];
                y = cy + (sine >> 11);
                p->packet.xy2 = ((uint32_t)-y << 16) + (x & 65535);
            }
            command = 0x22000000;
            p->packet.color = color | command;
            p->packet.type = 3;
        }
        current = p->next;
    }
}

