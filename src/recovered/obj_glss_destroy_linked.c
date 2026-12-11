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

void SF3ObjGlssDestroyLinked(const GlassObject *glass)
{
    register const GlassRecord *records __asm__("$5");
    register int32_t glass_id __asm__("$2");
    register const GlassRecord *record __asm__("$3");
    int32_t id;

    /* Empty constraints keep GCC 2.7.2's frame save and record loads in native order. */
    __asm__ volatile ("" : "=r"(glass) : "0"(glass) : "$31", "memory");
    glass_id = glass->id;
    records = gameObjectsInfo;
    __asm__ ("" : "=r"(glass_id), "=r"(records) : "0"(glass_id), "1"(records));
    record = (const GlassRecord *)((uintptr_t)(glass_id * (int32_t)sizeof(*record)) + (uintptr_t)records);
    __asm__ ("" : "=r"(record) : "0"(record));
    id = record->linked_id;
    if (id != -1 && records[id].type == 64)
        DamageGOBJDestroy(gGobjArray[id], 0, 18);
}
