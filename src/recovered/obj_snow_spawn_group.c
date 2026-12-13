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
