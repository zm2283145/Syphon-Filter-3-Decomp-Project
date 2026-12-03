#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. Generator records are 16 bytes:
 * +4 path point count, +8 point pointer list; points carry three signed
 * direction bytes at +8..+10 (authored view). Returns the first point that
 * leads nowhere, or -1. */
int NPCGetGeneratorSinglePointPath(int generator)
{
    extern uint8_t *generatorInfoFar[] __asm__("generatorInfo+0");
    int result = -1;
    uint8_t *info = generatorInfoFar[0] + generator * 16;
    int count = info[4];
    int i;
    for (i = 0; i < count; i++) {
        int8_t *point = (*(int8_t ***)(info + 8))[i];
        if (point[8] <= 0 && point[9] <= 0 && point[10] <= 0) {
            result = i;
            break;
        }
    }
    return result;
}