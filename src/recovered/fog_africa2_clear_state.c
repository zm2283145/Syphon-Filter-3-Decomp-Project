#include "sf3/recovered.h"

extern uint32_t sf3_fog_africa2_word_a;
extern uint32_t sf3_fog_africa2_word_b;
extern uint8_t sf3_fog_africa2_byte;

void SF3FOG_Africa2ClearState(int32_t mode)
{
    (void)mode;
    sf3_fog_africa2_word_a = 0;
    sf3_fog_africa2_word_b = 0;
    sf3_fog_africa2_byte = 0;
}
