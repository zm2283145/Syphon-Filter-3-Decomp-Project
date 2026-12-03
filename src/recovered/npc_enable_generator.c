#include "sf3/recovered.h"

/* Generator records are 16 bytes; only the leading flag word is viewed.
 * Bits 0-10 hold the generator count/limit, bit 14 marks it enabled and
 * bit 15 selects a terrain (vs. hot-box) generator. */
typedef struct SfNpcGenerator16 {
    uint32_t flags;
    uint32_t unknown_04[3];
} SfNpcGenerator16;

extern SfNpcGenerator16 *generatorInfo;

void NPCEnableGenerator(int32_t index)
{
    SfNpcGenerator16 *generator = &generatorInfo[index];
    if (generator->flags & 0x7ffu)
        generator->flags |= 0x8000u;
}