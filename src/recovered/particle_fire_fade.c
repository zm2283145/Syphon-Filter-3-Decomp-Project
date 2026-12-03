#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP (rand is the PsyQ libc call). */
extern int rand(void);
extern void ParticleFireSetTime(short id, int start, int fade, int end);

void ParticleFireFade(short id)
{
    int fade = (rand() & 15) + 10;
    ParticleFireSetTime(id, 0, fade, (rand() & 31) + 10);
}