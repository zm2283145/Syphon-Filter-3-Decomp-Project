#include "sf3/recovered.h"

extern SfAddress InitGlobal_80121BFC;
extern int32_t sf3_fog_jungle3_first_object;
extern int32_t sf3_fog_jungle3_second_object;
extern uint8_t sf3_fog_jungle3_event_flag;
extern uint8_t sf3_fog_jungle3_first_hook[];

void SF3FOG_Jungle3ObjectEvent(const uint8_t *object, int32_t event)
{
    int32_t index;

    if (event == 1) {
        index = *(const int16_t *)(object + 2);
        if (*(const int16_t *)(uintptr_t)(InitGlobal_80121BFC + index * 76 + 0x4A) == 17) {
            SfAddress first = (SfAddress)(uintptr_t)sf3_fog_jungle3_first_hook;
            SfAddress third = (SfAddress)(uintptr_t)SF3FOG_Jungle3GatedVectorCall;
            uint8_t *state;

            sf3_fog_jungle3_first_object = index;
            npcSetupHooks(index, first, 0, third);
            sf3_fog_jungle3_event_flag = 0;
            state = (uint8_t *)(uintptr_t)*(const SfAddress *)(object + 24);
            *(int16_t *)(state + 8) = 32767;
            npcCrouchRelease(object);
            return;
        }
    }

    if (event == 35) {
        index = *(const int16_t *)(object + 2);
        if (*(const int16_t *)(uintptr_t)(InitGlobal_80121BFC + index * 76 + 0x4A) == 16)
            sf3_fog_jungle3_second_object = index;
    }
}
