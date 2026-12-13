#include <stdint.h>

typedef struct {
    uint8_t flags;
    uint8_t reserved;
    int16_t object_id;
} TargetObject;

extern int32_t mWaterSndData[];
extern void ParticleFireHide(int16_t);
extern void ObjectSoundBlockLoopStop(int32_t *, uint8_t *);

void SF3ObjTgtHideFire(TargetObject *object)
{
    if (object->flags & 2) {
        object->flags &= (uint8_t)~2;
        ParticleFireHide(object->object_id);
        ObjectSoundBlockLoopStop(mWaterSndData, (uint8_t *)object);
    }
}
