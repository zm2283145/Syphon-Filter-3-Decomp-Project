#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_special_light_start.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectSpecialLightStart(int *light, short *data)
{
    extern void iObjectSpecialLightCallback();
    extern void SysExeTickQueueTimer(void *, int, int *);
    if (light[0] != 12) {
        light[light[0] + 1] = data[1];
        light[0]++;
        SysExeTickQueueTimer(iObjectSpecialLightCallback, 1, light);
    }
}
