#include <stdint.h>

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} VehicleObject;

typedef struct {
    uint8_t reserved[42];
    uint8_t category;
    uint8_t reserved2[31];
    int16_t subtype;
} VehicleRecord;

extern VehicleRecord *gameObjectsInfo;
extern uint8_t *mSndBankList[];
extern int32_t ObjectGetSong(int32_t, int32_t, int32_t, int32_t *, int32_t *);
extern int32_t snd_IsSoundALooper(uint8_t *, int32_t);
extern void SysStopSong(int32_t, int32_t);

void SF3ObjVehStopLoop(VehicleObject *object)
{
    int32_t bank = -1;
    int32_t song = -1;
    VehicleRecord *record = (VehicleRecord *)((uintptr_t)(object->id * (int32_t)sizeof(*record))
                                              + (uintptr_t)gameObjectsInfo);

    ObjectGetSong(record->category, record->subtype, 2, &bank, &song);
    if (bank != -1 && song != -1 && snd_IsSoundALooper(mSndBankList[bank], song))
        SysStopSong(bank, song);
}
