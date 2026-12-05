/* SF3 retail BIN/INIT.OVL +0x6D28. Recovered from an m2c draft (bulk sweep near-miss refinement); the name is a
 * placeholder. Object state setup: mode byte 0x10, init callee, set flag bit 3 of the attached record, then for
 * action 0x4E copy the object's gameObjectsInfo half (+0x4A, default 1) into byte +1, or for 0x4F run the
 * 0x80169448 init step. */
#include "sf2/recovered.h"

extern void InitCallee_80161B70(int16_t id, int32_t zero);
extern void InitCallee_80169448(uint8_t *object, int32_t one);

void InitFunction_06D28(uint8_t *object, int32_t action)
{
    int16_t value;
    int8_t count;

    object[0x26] = 0x10;
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    (*(uint8_t **)(object + 8))[8] |= 8;
    if (action == 0x4E) {
        value = *(int16_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 0x4A);
        count = 1;
        if (value)
            count = value;
        object[1] = count;
    } else if (action == 0x4F) {
        InitCallee_80169448(object, 1);
    }
}
