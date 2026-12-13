#include <stdint.h>

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} GlassObject;

typedef struct {
    uint8_t reserved[42];
    uint8_t type;
    uint8_t reserved2[29];
    int16_t linked_id;
    uint8_t reserved3[2];
} GlassRecord;

extern const GlassRecord *gameObjectsInfo;
extern GlassObject **gGobjArray;
extern void DamageGOBJDestroy(void *, void *, int16_t);

void SF3ObjGlssDestroyLinked(uint8_t *glass)
{
    const GlassRecord *records;
    int32_t glass_id;
    const GlassRecord *record;
    int32_t id;

    glass_id = *(int16_t *)(glass + 2);
    records = gameObjectsInfo;
    record = (const GlassRecord *)((uintptr_t)(glass_id * (int32_t)sizeof(*record)) + (uintptr_t)records);
    id = record->linked_id;
    if (id != -1 && records[id].type == 64)
        DamageGOBJDestroy(gGobjArray[id], 0, 18);
}
