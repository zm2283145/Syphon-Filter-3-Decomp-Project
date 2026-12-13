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
    int32_t scale;
    const LightRecord *records;
    int32_t id;
    int32_t end;
    uint32_t light_type;
    uint32_t lit;
    uint32_t unlit;

    /* Split the 76-byte stride around the retail pointer load. */
    scale = object->id * 19;
    records = gameObjectsInfo;
    id = ((const LightRecord *)((uintptr_t)records + 4 * (uintptr_t)scale))->first;
    if (id == -1)
        return;
    light_type = 8;
    lit = 23;
    unlit = 64;
    end = -1;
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
