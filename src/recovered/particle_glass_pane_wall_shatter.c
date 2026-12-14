/* Adapted from the MIT SF2 team source src/recovered/sf2_particle_glass_pane_wall_shatter.c.
 * FORCED: register bindings, typed aliases, volatile accesses, shaped locals and
 * empty compiler constraints preserve the PS1 allocation and scheduling. */
#include "sf3/recovered.h"

void *ParticleGlassPaneWallShatter(int32_t shooter, uint8_t *object, int32_t *low, int32_t *high,
                                   const int32_t *volatile direction)
{
    typedef struct {
        int32_t x, y, z, pad;
    } Vector;
    typedef struct {
        int16_t x, y, width, height, clutX, clutY, pad[2];
    } Texture;
    typedef struct Particle {
        int32_t x, y, z;
        int32_t pad0;
        int32_t dx, dy, dz;
        struct Particle *next;
        int32_t pad;
        uint16_t random;
        uint16_t pad2;
        uint8_t shade;
        uint8_t pad3;
        uint16_t angle, rotation;
        uint8_t pad4[2];
        uint8_t polygon[40];
        uint16_t colors[7];
    } Particle;
    typedef struct {
        Particle *first;
        uint8_t pad[32];
        int16_t angle;
        uint8_t pad2[6];
        uint8_t size, plane, special;
    } Group;
    extern uint8_t *gameObjectsInfo;
    extern uint8_t **glassObjects __asm__("gGobjArray");
    extern int16_t *gPlayerInfo, *gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern int16_t glassLevel;
    extern int16_t D_80122502, D_80122504, D_80122506, D_80122508;
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern void particleGlassVRamSetup(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern int32_t EGSDisplayGetGMDTextureInfo(int32_t, Texture *);
    extern int32_t particleMakeMask(int32_t);
    extern void ParticleInitDirectionZero(void);
    extern void ParticleInitEmitterMask(Vector *, Vector *);
    extern Group *glassParticleStart(int32_t, int32_t, int32_t) __asm__("ParticleStart");
    extern void particleGlassTexture(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    struct {
        Vector center, size, normal;
        Texture texture;
    } frame;
    register int32_t plane __asm__("$22") = shooter;
    register int32_t *corner __asm__("$20") = low;
    register int32_t *other __asm__("$19") = high;
    register uint32_t textured __asm__("$23") = 0;
    int32_t shift = 1;
    int32_t special;
    register int size __asm__("$18");
    register int level __asm__("$21");
    register int16_t *current __asm__("$20");
    register int32_t extentX __asm__("$17");
    register int32_t extentY __asm__("$21");
    register int32_t extentZ __asm__("$16");
    register int32_t push __asm__("$19");
    register Group *group __asm__("$17");
    register volatile Particle *shard __asm__("$16");
    register int kind __asm__("$4");
    register uint8_t *info __asm__("$2");
    int glassKind;
    register int flags __asm__("$2");
    register int specialValue __asm__("$9");

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define PTR(base, offset) (*(uint8_t **)((base) + (offset)))
#define S16(base, offset) (*(int16_t *)((base) + (offset)))
#define TEX_BOUNDS(x, y, w, h)                                                                               \
    do {                                                                                                     \
        register int32_t textureX __asm__("$2") = (x);                                                       \
        register int32_t textureY __asm__("$3") = (y);                                                       \
        __asm__("" : "=r"(textureX), "=r"(textureY) : "0"(textureX), "1"(textureY));                         \
        *(volatile int16_t *)&D_80122506 = (w);                                                              \
        *(volatile int16_t *)&D_80122508 = (h);                                                              \
        *(volatile int16_t *)&D_80122502 = textureX;                                                         \
        *(volatile int16_t *)&D_80122504 = textureY;                                                         \
    } while (0)
    KEEP(plane);
    KEEP(corner);
    KEEP(other);
    KEEP(textured);
    KEEP(shift);
    __asm__("" : : "m"(frame));
    special = 0;
    __asm__("" : : "m"(special));
    info = (uint8_t *)(S16(object, 2) * 76 + (uintptr_t)gameObjectsInfo);
    kind = info[42];
    glassKind = 97;
    size = 6;
    if (kind == glassKind) {
        __asm__("" : : "r"(info));
        textured = 0x10000;
        shift = 2;
        specialValue = 16;
        special = specialValue;
    } else {
        int otherKind = 125;
        if (kind == otherKind && glassLevel == 40) {
            particleGlassVRamSetup(624, 448, 32, 64, 768, 508, 0);
            textured = 0x10000;
        } else if (object) {
            uint8_t *model = PTR(PTR(object, 8), 16);
            if ((*(uint32_t *)(model + 40) & 0x4000000U) &&
                EGSDisplayGetGMDTextureInfo(*(int32_t *)(model + 32), &frame.texture) == 0) {
                textured = 0x10000;
                particleGlassVRamSetup(frame.texture.x, frame.texture.y, frame.texture.width,
                                       frame.texture.height, frame.texture.clutX, frame.texture.clutY, 1);
            }
        }
    }

    {
        register int32_t maxX __asm__("$2") = other[0];
        register int32_t minX __asm__("$3") = corner[0];
        register int32_t minZ __asm__("$5") = corner[2];
        register int32_t maxY __asm__("$3");
        register int32_t minY __asm__("$2");
        register int32_t maxZ __asm__("$2");
        __asm__("" : "=r"(maxX), "=r"(minX), "=r"(minZ) : "0"(maxX), "1"(minX), "2"(minZ));
        maxX -= minX;
        KEEP(maxX);
        extentX = maxX;
        if (maxX < 0)
            extentX = -extentX;
        KEEP(extentX);
        maxY = other[1];
        minY = corner[1];
        __asm__("" : "=r"(maxY), "=r"(minY) : "0"(maxY), "1"(minY));
        maxY -= minY;
        KEEP(maxY);
        maxZ = other[2];
        KEEP(maxZ);
        extentY = maxY;
        if (maxY < 0)
            extentY = -extentY;
        KEEP(extentY);
        maxZ -= minZ;
        KEEP(maxZ);
        extentZ = maxZ;
        if (maxZ < 0)
            extentZ = -extentZ;
        KEEP(extentZ);
    }
    frame.size.x = particleMakeMask(extentX);
    frame.size.y = particleMakeMask(extentY);
    frame.size.z = particleMakeMask(extentZ);
    frame.center.x = (corner[0] + other[0]) >> 1;
    frame.center.y = (corner[1] + other[1]) >> 1;
    frame.center.z = (corner[2] + other[2]) >> 1;
    if (plane >= 0) {
        uint8_t *actor = glassObjects[plane];
        uint8_t *matrix;
        if (plane == gPlayerInfo[1] || (gMultiPlayerFlag && plane == gPlayer2Info[1]))
            matrix = PTR(PTR(PTR(PTR(actor, 32), 248), 0), 0);
        else
            matrix = PTR(PTR(actor, 8), 12);
        frame.normal.x = S16(matrix, 4);
        frame.normal.y = S16(matrix, 10);
        __asm__("" : : "m"(frame.normal.y));
        frame.normal.z = S16(matrix, 16);
        frame.normal.y = -frame.normal.y;
    } else {
        register const Vector *dir __asm__("$9") = (const Vector *)direction;
        KEEP(dir);
        frame.normal = *dir;
    }
    /* Level 28 overrides the texture and shard size before choosing the pane axis. */
    if (glassLevel == 28) {
        shift = 3;
        particleGlassVRamSetup(256, 225, 32, 128, 768, 508, 1);
        textured = 0x10000;
        size = 16;
    }
    if (extentZ < extentX && extentZ < extentY) {
        plane = 3;
        push = frame.normal.z < 0 ? -16 : 16;
        extentZ = extentY;
        if (textured) {
            TEX_BOUNDS(corner[0], corner[1], extentX, extentY);
            __asm__ volatile("" : : : "memory");
        }
    } else if (extentX < extentZ && extentX < extentY) {
        plane = 6;
        push = frame.normal.x < 0 ? -16 : 16;
        extentX = extentZ;
        if (textured)
            TEX_BOUNDS(corner[2], corner[1], extentZ, extentY);
        extentZ = extentY;
    } else {
        plane = 5;
        push = frame.normal.y < 0 ? -16 : 16;
        if (textured)
            TEX_BOUNDS(corner[0], corner[2], extentX, extentZ);
    }
    ParticleInitDirectionZero();
    ParticleInitEmitterMask(&frame.center, &frame.size);
    ParticleInitAngle(0x555, 0, 0);
    {
        register int life __asm__("$4") = 4;
        register int color __asm__("$5");
        if (textured) {
            KEEP(life);
            color = 0x3f3f3f;
        } else {
            KEEP(life);
            color = 0xbf9f9f;
        }
        level = 28;
        ParticleInitLifeColor(life, color);
    }
    KEEP(level);
    flags = textured | 32;
    KEEP(flags);
    particleInitFlag = flags;
    current = &glassLevel;
    KEEP(current);
    {
        register int now __asm__("$2") = *current;
        KEEP(now);
        particleInitRadius = size;
        if (now == level) {
            ParticleInitLifeColor(12, 0x3f3f3f);
            extentZ = 120;
            extentX = 120;
        }
    }
    group = glassParticleStart((extentX + extentZ) >> 2, 7, 3);
    KEEP(group);
    if (group) {
        register int32_t upShift __asm__("$20");
        group->plane = plane;
        specialValue = *(volatile uint8_t *)&special;
        KEEP(specialValue);
        group->special = specialValue;
        group->angle = 0;
        shard = group->first;
        if (*current == level)
            group->angle = -10518;
        group->size = size;
        if (!shard)
            goto done;
        {
            register int32_t wordBits __asm__("$2") = 12;
            KEEP(wordBits);
            upShift = wordBits - shift;
        }
        KEEP(upShift);
        do {
            register int32_t tx __asm__("$7");
            register int32_t ty __asm__("$8");
            register int32_t xVelocity __asm__("$2");
            if (plane == 3) {
                register int32_t x __asm__("$2");
                register int32_t y __asm__("$3");
                register int32_t center __asm__("$3");
                tx = shard->x;
                x = shard->x;
                center = frame.center.x;
                ty = shard->y;
                x -= center;
                KEEP(x);
                y = shard->y;
                shard->dx = x >> shift;
                x = frame.center.y;
                shard->dz = push;
                y -= x;
                xVelocity = shard->dx;
                ((Particle *)shard)->dy = (uint32_t)y << upShift;
            } else if (plane == 6) {
                register int32_t coord __asm__("$2") = shard->y;
                register int32_t center __asm__("$3");
                shard->dx = push;
                center = frame.center.y;
                tx = shard->z;
                shard->dy = (uint32_t)(coord - center) << upShift;
                coord = shard->z;
                center = frame.center.z;
                ty = shard->y;
                xVelocity = (coord - center) >> shift;
                ((Particle *)shard)->dz = xVelocity;
            } else {
                register int32_t vertical __asm__("$2") = (uint32_t)push << 12;
                register int32_t coord __asm__("$3");
                register int32_t center __asm__("$4");
                KEEP(vertical);
                tx = shard->x;
                coord = shard->x;
                center = frame.center.x;
                shard->dy = vertical;
                shard->dx = (coord - center) >> shift;
                coord = shard->z;
                vertical = frame.center.z;
                ty = shard->z;
                coord -= vertical;
                KEEP(coord);
                xVelocity = shard->dx;
                shard->dz = coord >> shift;
            }
            KEEP(xVelocity);
            xVelocity = -xVelocity;
            KEEP(xVelocity);
            shard->shade = xVelocity * 2;
            shard->angle = 0x555;
            shard->colors[0] = 0;
            shard->colors[1] = size;
            shard->colors[2] = 0;
            shard->colors[3] = size;
            shard->colors[4] = 0;
            shard->rotation = 0xaaa;
            shard->colors[5] = size;
            ((Particle *)shard)->colors[6] = 0;
            if (textured) {
                register uint8_t *poly __asm__("$4") = (uint8_t *)shard->polygon;
                register int32_t left __asm__("$5"), top __asm__("$6"), bottom __asm__("$2");
                KEEP(poly);
                left = tx - size;
                KEEP(left);
                top = ty - size;
                KEEP(top);
                tx += size;
                KEEP(tx);
                bottom = ty + size;
                KEEP(bottom);
                particleGlassTexture(poly, left, top, tx, top, left, bottom);
            }
            shard->random = rand();
            shard = shard->next;
        } while (shard);
    }
done:
    return group;
#undef TEX_BOUNDS
#undef S16
#undef PTR
#undef KEEP
}
