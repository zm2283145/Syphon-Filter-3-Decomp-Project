#include "sf3/recovered.h"

/* Generator records are 16 bytes; only the leading flag word is viewed.
 * Bits 0-10 hold the generator count/limit, bit 14 marks it enabled and
 * bit 15 selects a terrain (vs. hot-box) generator. */
typedef struct SfNpcGenerator16 {
    uint32_t flags;
    uint32_t unknown_04[3];
} SfNpcGenerator16;

extern SfNpcGenerator16 *generatorInfo;

void npcInitGenerator(int32_t index)
{
    SfNpcGenerator16 *generator = &generatorInfo[index];
    generator->flags = ((generator->flags & ~0x3800u) | 0x2800u) & ~0x4000u;
}

void NPCInitTerrainGenerator(int32_t index)
{
    npcInitGenerator(index);
    generatorInfo[index].flags |= 0x8000u;
}

void NPCInitHotBoxGenerator(int32_t index)
{
    npcInitGenerator(index);
    generatorInfo[index].flags &= ~0x8000u;
}
