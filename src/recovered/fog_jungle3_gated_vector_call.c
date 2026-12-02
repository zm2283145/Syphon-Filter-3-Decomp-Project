#include "sf3/recovered.h"

extern uint32_t sf3_fog_jungle3_gate;
extern SfAddress sf3_joystick_actor_0;
void sf3_fog_jungle3_vector_call(uint8_t *input, const SfOffset4 *vector,
                               uint32_t mode);

void SF3FOG_Jungle3GatedVectorCall(uint8_t *input)
{
    const uint8_t *state = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(input + 24);

    if (*(const int16_t *)(state + 14) == 18 &&
        sf3_fog_jungle3_gate - 16u < 2u) {
        const uint8_t *actor = (const uint8_t *)(uintptr_t)sf3_joystick_actor_0;
        const SfOffset4 *source = (const SfOffset4 *)(uintptr_t)
            *(const SfAddress *)(actor + 12);
        SfOffset4 local = *source;

        sf3_fog_jungle3_vector_call(input, &local, 1);
    }
}
