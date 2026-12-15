/* SF3 retail BIN/INIT.OVL +0x8CB8. Recovered from an m2c draft; the name is a placeholder.
 * Path-following object init: path setup and initial point, then either an attached
 * flashlight (mode 0x41), a hidden object (other modes) or the 0x72 variant. */
#include "sf2/recovered.h"

extern void InitCallee_80161B70(int16_t id, int32_t zero);
extern void InitCallee_80169448(uint8_t *object, int32_t one);
extern void InitCallee_8003AB20(uint8_t *object, int32_t point, int32_t *position);
extern void InitCallee_8002DA48(SfAddress frame, int32_t zero);
extern void InitCallee_80017A80(uint8_t *light);
extern void InitCallee_80017AD4(uint32_t *light, SfAddress frame, uint8_t enabled);
extern void InitCallee_80017AE8(uint32_t *light, uint32_t red, uint32_t green, uint32_t blue);
extern void InitCallee_8004E24C(uint8_t *object, void *source, int32_t zero);
extern uint8_t InitGlobal_8012FB0C;

void InitFunction_08CB8(uint8_t *object, int32_t mode)
{
    uint8_t *light;
    SfAddress path;
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    *(int32_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0x18) = 0;
    *(int8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 9) = 0x1C;
    object[0] = (object[0] | 2) & 0x3F;
    InitCallee_80169448(object, 1);
    path = *(SfAddress *)(object + 0xC);
    if (path != 0) {
        InitCallee_8003AB20(object, 0, (int32_t *)path);
        *(int32_t *)(uintptr_t)(*(SfAddress *)(object + 0xC) + 4) = -*(int32_t *)(uintptr_t)(*(SfAddress *)(object + 0xC) + 4);
    }
    InitCallee_8002DA48(*(SfAddress *)(object + 8) + 0xC, 0);
    if (mode != 0x72) {
        if (mode == 0x41) {
            object[0x26] = 0xB;
            light = (uint8_t *)(uintptr_t)EGSMemMalloc(0x50);
            *(uint8_t **)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 0x24) = light;
            InitCallee_80017A80(light);
            InitCallee_80017AD4((uint32_t *)light, *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC), 0);
            InitCallee_80017AE8((uint32_t *)light, 0x96, 0xC, 6);
            *(int32_t *)(light + 4) |= 2;
        } else {
            object[0x26] = 0;
            object[0x24] |= 0x80;
        }
        object[1] = (object[1] & 0x80) | 0xC;
    } else {
        object[0x26] = 0x12;
        object[0] = (object[0] & 0x5F) | 0x10;
        object[0x24] |= 0x80;
        object[0x27] |= 0x30;
    }
    InitCallee_8004E24C(object, &InitGlobal_8012FB0C, 0);
    *(SfAddress *)(object + 0x10) = 0;
}
