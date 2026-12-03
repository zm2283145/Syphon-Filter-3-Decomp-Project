#include "sf3/recovered.h"

/* ObjectHugeExplosion: name from the SF2 prototype SYPHON.MAP (positional, between
 * iObjectExplosionFX and ObjectExplosion; SF2 size 148 = SF3 size). The position copy is built
 * but not passed on in retail. */
extern uint8_t gDeviceDetonated;
extern void iObjectExplosionFX(int, int, int);
extern void ObjectBigFireSndStart(void);
extern void ParticleFireWaveDeath(void);
extern void DamageKillAllPeople(int, int);

void ObjectHugeExplosion(uint8_t *gobj, int arg)
{
    int32_t pos[3];
    int32_t *frame;
    int32_t y;

    if (!gDeviceDetonated) {
        frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        pos[0] = frame[5];
        gDeviceDetonated = 1;
        y = frame[6];
        *(volatile int32_t *)&pos[1] = y;
        *(volatile int32_t *)&pos[1] = -y;
        pos[2] = frame[7];
        iObjectExplosionFX(0, 21, 10);
        ObjectBigFireSndStart();
        ParticleFireWaveDeath();
        DamageKillAllPeople(arg, 18);
    }
}
