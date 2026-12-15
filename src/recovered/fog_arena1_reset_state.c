#include "sf3/recovered.h"

extern int32_t sf3_fog_arena1_word_1188;
extern int32_t sf3_fog_arena1_word_118C;
extern int32_t sf3_fog_arena1_word_1190;
extern void SysSoundSetExciteConstant(uint32_t value);

void SF3FOG_Arena1ResetState(int32_t mode)
{
    (void)mode;
    sf3_fog_arena1_word_1188 = 0;
    sf3_fog_arena1_word_118C = 0;
    sf3_fog_arena1_word_1190 = -1;
    SysSoundSetExciteConstant(100);
}

