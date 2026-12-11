#include <stdint.h>

typedef struct {
    uint8_t reserved[12];
    void *frame;
} BeamAnimation;

typedef struct {
    uint8_t reserved[2];
    int16_t id;
    uint8_t reserved2[4];
    BeamAnimation *animation;
} BeamSource;

extern const uint8_t *gameObjectsInfo;
extern uintptr_t ObjectBeamGetLensFlareSourceObject(int16_t *);
extern void MultiPlayerLensFlare(void *, uint8_t, int32_t, int32_t, uint8_t);

void SF3ObjBeamShowFlare(int16_t *beam)
{
    register BeamSource *source __asm__("$5") = (BeamSource *)ObjectBeamGetLensFlareSourceObject(beam);

    __asm__ ("" : "=r"(source) : "0"(source));
    if (source != 0) {
        register uint32_t bright_type __asm__("$4") = 65;
        const uint8_t *record;
        register uint32_t type __asm__("$2");
        register void *frame __asm__("$3");
        int32_t size;

        __asm__ ("" : "=r"(bright_type) : "0"(bright_type));
        record = (const uint8_t *)((uintptr_t)((int32_t)source->id * 76) + (uintptr_t)gameObjectsInfo);
        type = record[42];
        frame = source->animation->frame;
        __asm__ ("" : "=r"(type), "=r"(frame) : "0"(type), "1"(frame));
        __asm__ volatile ("" : : : "$6");
        size = type == bright_type ? 0xF000 : 0x1000;
        MultiPlayerLensFlare(frame, 1, size, 1, type == 59);
    }
}
