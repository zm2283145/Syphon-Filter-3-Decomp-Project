/* EGSDisplayFindSectorWithLight: name by position from the SF2 prototype SYPHON.MAP; returns 0 when the light id is in
 * the object's sector light list, 9 when absent, 25 when the sector pointer is invalid (meanings guessed). */
#include <stdint.h>
#include <stddef.h>
extern uint16_t *EGSDisplayGetSectorLightArray(int32_t sector);

int EGSDisplayFindSectorWithLight(uint8_t *obj, int light)
{
    int32_t sector = *(int32_t *)(*(uint8_t **)(obj + 16) + 32) | 0x80000000;
    uint16_t *lights;
    int i;

    if ((sector >> 24) != -128)
        return 25;
    lights = EGSDisplayGetSectorLightArray(sector);
    if (lights != NULL) {
        for (i = 0; i < 32; i += 2) {
            if ((lights[i] & 0x7FFF) == light)
                return 0;
            if ((int16_t)lights[i] == -1)
                return 9;
        }
    }
    return 9;
}



