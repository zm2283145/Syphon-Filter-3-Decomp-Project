/* SF3 retail BIN/INIT.OVL +0x6AD8. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_c.c (MIT). */
#include "sf2/recovered.h"

void iFinishDoorInit(uint8_t *object)
{
    uint8_t *info;
    int16_t link = *(int32_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 48);
    int32_t count = 1;
    if (link != -1) {
        SfAddress *gobjs = gGobjArray;
        info = gameObjectsInfo;
        do {
            uint8_t *gobj = (uint8_t *)(uintptr_t)gobjs[link];
            uint8_t *entry = (uint8_t *)(link * 76 + (uintptr_t)info);
            if (entry[42] == 91) {
                *(int16_t *)(info + *(int16_t *)(object + 2) * 76 + 72) = link;
                return;
            }
            if (gobj != 0 && gobj[38] != 8) {
                return;
            }
            if (++count >= 3) {
                return;
            }
            link = *(int32_t *)(entry + 48);
        } while (link != -1);
    }
}
