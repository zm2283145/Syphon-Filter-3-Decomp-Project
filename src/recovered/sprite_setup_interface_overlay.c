#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round68.c
 * (2026 Timur Gagiev); see the project LICENSE. SF3 has 0x53 entries. */
int32_t SpriteSetupInterface(uint8_t *object)
{
    extern SfAddress Sf3SpriteInterfaceTableRole[];
    extern int32_t SpriteInitTextureRam(uint8_t *object, SfAddress image, void *out);
    extern int32_t Sf3SpriteSetupCheckRole(void *out);
    extern void SpriteCreateMap(void *out, int32_t index);
    extern void InterfaceHealthMeterTexture(void *out);
    uint8_t scratch[0x30];
    int32_t index;
    SfAddress *table;
    int32_t status = 0;
    index = 0;
    table = Sf3SpriteInterfaceTableRole;
    for (; index < 0x53; index++) {
        status = SpriteInitTextureRam(object, *table, scratch);
        if ((uint8_t)status) {
            if (Sf3SpriteSetupCheckRole(scratch)) {
                status = 0;
            }
            SpriteCreateMap(scratch, index);
            if (index == 0) {
                InterfaceHealthMeterTexture(scratch);
            }
        }
        ++table;
    }
    return (uint8_t)status;
}
