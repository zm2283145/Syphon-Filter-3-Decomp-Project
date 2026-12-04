/* SF3 retail BIN/INIT.OVL +0x9068. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_b.c (MIT). */
#include "sf2/recovered.h"

void iFinishElevatorSwitchInit(uint8_t *object)
{
    extern SfAddress *gGobjArray;
    extern uint8_t *gameObjectsModelInfo;
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress target, SfAddress source);
    int32_t link = *(int32_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 48);
    if (link != -1) {
        uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[link];
        if (gobj[38] == 12) {
            int32_t model = *(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76);
            if (*(uint8_t *)(uintptr_t)*(SfAddress *)(gameObjectsModelInfo + model * 20 + 4) != 0) {
                GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(*(SfAddress *)(object + 8) + 12,
                    *(SfAddress *)(uintptr_t)(*(SfAddress *)(gobj + 8) + 12));
            }
        }
    }
}
