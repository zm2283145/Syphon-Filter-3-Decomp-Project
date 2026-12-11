#include <stdint.h>

typedef struct {
    uint8_t flags;
    uint8_t reserved;
    int16_t id;
} InteractionObject;

extern int32_t UseStringAlreadyInList(int32_t, int32_t);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjIntrPostUse(InteractionObject *source, InteractionObject *target)
{
    if ((uint8_t)UseStringAlreadyInList(source->id, target->id) && !(target->flags & 32))
        SysPostMessage(17, 5, source->id, target->id, source->id, 0, 0, 0);
}
