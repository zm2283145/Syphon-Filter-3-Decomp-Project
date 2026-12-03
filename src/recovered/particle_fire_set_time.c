#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. */
extern uint8_t *ParticleFindGroup(short id);

void ParticleFireSetTime(short id, int red, int green, int blue)
{
    uint8_t *group = ParticleFindGroup(id);
    if (group) {
        *(uint32_t *)(group + 4) = 0x80000000 | ((red & 0xff) << 16) | ((green & 0xff) << 8) | (blue & 0xff);
        if (red == 0 && green != 0)
            group[50] = 2;
    }
}