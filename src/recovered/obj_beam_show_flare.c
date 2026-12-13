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
    BeamSource *source = (BeamSource *)ObjectBeamGetLensFlareSourceObject(beam);

    if (source != 0) {
        uint32_t bright_type = 65;
        const uint8_t *record;
        uint32_t type;
        void *frame;
        int32_t size;

        record = (const uint8_t *)((uintptr_t)((int32_t)source->id * 76) + (uintptr_t)gameObjectsInfo);
        type = record[42];
        frame = source->animation->frame;
        size = type == bright_type ? 0xF000 : 0x1000;
        MultiPlayerLensFlare(frame, 1, size, 1, type == 59);
    }
}
