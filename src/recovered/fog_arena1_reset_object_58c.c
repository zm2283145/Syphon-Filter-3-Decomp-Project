#include "sf3/recovered.h"

extern uint8_t *sf3_fog_arena1_actor_slot;
extern uint8_t *sf3_fog_arena1_second_actor_slot;
extern void sf3_fog_arena1_native_call_920DC(uint8_t *object, int32_t value);

void SF3FOG_Arena1ResetObject_58C(uint8_t *object)
{
    uint8_t *view;
    if (object == 0) {
        return;
    }
    view = *(uint8_t **)(object + 12);
    if (view != 0 && *(int32_t *)(view + 0x160) != 0) {
        sf3_fog_arena1_native_call_920DC(object, 1);
    }
    if (object == sf3_fog_arena1_actor_slot || object == sf3_fog_arena1_second_actor_slot) {
        uint8_t *data = *(uint8_t **)(object + 0x20);
        *(int32_t *)(data + 0x568) = -1;
        *(int32_t *)(data + 0x56C) = -1;
        *(int32_t *)(data + 0x570) = -1;
    }
}
