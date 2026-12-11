#include <stdint.h>

typedef struct {
    uint8_t reserved[9];
    uint8_t state;
    uint8_t padding[14];
    uint32_t timer;
} LightModel;

typedef struct {
    uint8_t flags;
    uint8_t reserved;
    int16_t id;
    uint32_t padding;
    LightModel *model;
    uint8_t reserved2[26];
    uint8_t kind;
} LightObject;

typedef struct {
    uint8_t reserved[48];
    int32_t next;
    uint8_t padding[20];
    int16_t first;
    uint16_t reserved2;
} LightRecord;

extern const LightRecord *gameObjectsInfo;
extern LightObject *const *gGobjArray;

void SF3ObjLitUpdateLinked(const LightObject *object, int32_t enabled)
{
    register int32_t scale __asm__("$2");
    register const LightRecord *records __asm__("$3");
    register int32_t id __asm__("$4");
    register int32_t end __asm__("$6");
    register uint32_t light_type __asm__("$9");
    register uint32_t lit __asm__("$8");
    register uint32_t unlit __asm__("$7");

    /* Split the 76-byte stride around the retail pointer load. */
    scale = object->id * 19;
    __asm__ volatile ("" : "=r"(scale) : "0"(scale) : "memory");
    records = gameObjectsInfo;
    __asm__ ("" : "=r"(records) : "0"(records));
    id = ((const LightRecord *)((uintptr_t)records + 4 * (uintptr_t)scale))->first;
    if (id == -1)
        return;
    __asm__ volatile ("");
    light_type = 8;
    lit = 23;
    unlit = 64;
    end = -1;
    __asm__ ("" : "=r"(light_type), "=r"(lit), "=r"(unlit), "=r"(end)
                : "0"(light_type), "1"(lit), "2"(unlit), "3"(end));
    do {
        LightObject *linked = gGobjArray[id];

        if (!linked)
            return;
        if (linked->kind == light_type && !(linked->flags & 0x20))
            return;
        if (enabled) {
            ((volatile LightObject *)linked)->model->timer = 0;
            ((volatile LightObject *)linked)->model->state = lit;
        } else {
            linked->model->state = unlit;
        }
        id = gameObjectsInfo[id].next;
    } while (id != end);
}
