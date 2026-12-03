#include "sf3/script.h"

uint32_t NPCGetGeneratorNumRemaining(uint32_t index);
uint32_t NPCGetGeneratorNumAlive(uint32_t index);

uint32_t ssGeneratorIsDead(uint16_t generator)
{
    uint32_t dead = 0;

    if (NPCGetGeneratorNumRemaining(generator) == 0) {
        dead = NPCGetGeneratorNumAlive(generator) == 0;
    }
    return dead;
}
