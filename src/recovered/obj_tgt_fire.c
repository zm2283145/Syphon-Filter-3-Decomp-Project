#include <stdint.h>

typedef struct {
    uint8_t reserved[20];
    int32_t position[3];
} TargetTransform;

typedef struct {
    uint8_t reserved[12];
    TargetTransform *transform;
} TargetDetail;

typedef struct {
    uint8_t flags;
    uint8_t reserved;
    int16_t object_id;
    uint8_t reserved2[4];
    TargetDetail *detail;
} TargetObject;

extern void ParticleFireShow(int16_t, int32_t *, int32_t, int32_t);

void SF3ObjTgtShowFire(TargetObject *object)
{
    int32_t position[3];

    if (!(object->flags & 2)) {
        TargetTransform *transform;
        object->flags |= 2;
        transform = object->detail->transform;
        position[0] = transform->position[0];
        position[1] = transform->position[1];
        position[2] = transform->position[2];
        position[1] = -position[1];
        ParticleFireShow(object->object_id, position, 1024, 0);
    }
}
