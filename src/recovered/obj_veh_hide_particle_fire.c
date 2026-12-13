#include <stdint.h>

extern uint8_t *gameObjectsInfo;
extern void ParticleFireHide(int32_t);

void SF3ObjVehHideParticleFire(uint8_t *object)
{
    int16_t id = *(int16_t *)(object + 2);

    if (*(const int16_t *)(gameObjectsInfo + id * 76 + 72) == -1)
        return;
    ParticleFireHide(id & 0xFFF);
}
