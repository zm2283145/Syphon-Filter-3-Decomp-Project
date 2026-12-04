#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_particle_spark_shower_time.c; names from the SF2 SYPHON.MAP. */

void ParticleSparkShowerTime(int id, int a, int b, int c, int count)
{
    extern char *ParticleSparkShower(int, int, int);
    int i;
    char *p;
    for (i = 0; i < count; i++) {
        p = ParticleSparkShower(a, b, c);
        if (p) {
            p[47] = i;
            if (id >= 0 && ((*(uint8_t **)((uint8_t *)gGobjArray[id] + 8))[11] & 1))
                ((signed char *)p)[46] = -30;
        }
    }
}
