#include <stdint.h>

typedef struct {
    uint8_t flags;
    uint8_t reserved;
    int16_t id;
} VehicleObject;

extern int32_t SF3ObjVehReadMode(const VehicleObject *, int32_t);
extern void ParticleFireHide(int16_t);

int32_t SF3ObjVehDisableFire(VehicleObject *object, int32_t raw)
{
    int32_t count;
    int32_t index;
    uint32_t flags;

    flags = object->flags;
    if (flags & 16) {
        object->flags = flags & ~16;
        count = SF3ObjVehReadMode(object, raw);
        if (count) {
            index = 1;
            while (index <= count) {
                uint32_t id = (uint16_t)object->id;
                uint32_t slot = index++ & 15;
                ParticleFireHide((int16_t)((id & 0xFFF) | (slot << 12)));
            }
        } else {
            ParticleFireHide(object->id);
        }
        return 1;
    }
    return 0;
}
