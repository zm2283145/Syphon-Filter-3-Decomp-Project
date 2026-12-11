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
    register VehicleObject *vehicle __asm__("$18") = object;
    int32_t count;
    int32_t index;
    uint32_t flags;

    __asm__ ("" : "=r"(vehicle) : "0"(vehicle));
    flags = vehicle->flags;
    if (flags & 16) {
        vehicle->flags = flags & ~16;
        count = SF3ObjVehReadMode(object, raw);
        if (count) {
            index = 1;
            while (index <= count) {
                uint32_t id = (uint16_t)vehicle->id;
                uint32_t slot = index++ & 15;
                ParticleFireHide((int16_t)((id & 0xFFF) | (slot << 12)));
            }
        } else {
            ParticleFireHide(vehicle->id);
        }
        return 1;
    }
    return 0;
}
