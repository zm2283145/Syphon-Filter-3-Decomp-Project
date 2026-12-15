/* SF3 unit: fog_africa1_gated_call | SF3FOG_Africa1GatedCall */
#include "sf3/recovered.h"

extern uint32_t sf3_fog_africa1_gate_word;
extern SfAddress sf3_fog_africa1_actor_slot;
extern void sf3_fog_africa1_native_call(int32_t index, uint32_t mode);

void SF3FOG_Africa1GatedCall(int32_t mode)
{
    (void)mode;
    if (!sf3_fog_africa1_gate_word)
        sf3_fog_africa1_native_call(
            *(const int16_t *)(uintptr_t)(sf3_fog_africa1_actor_slot + 2), 114);
}

