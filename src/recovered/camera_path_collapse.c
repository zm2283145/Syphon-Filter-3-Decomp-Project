#include "sf3/recovered.h"

/* Adapted from the SF2 project's MIT-licensed matching C. */
void iGameCameraScriptedCamCollapsePathToSinglePoint(uint8_t *path,
                                                     int32_t count)
{
    int32_t i = 1;
    if (i < count) {
        register uint16_t *entry __asm__("$3") = (uint16_t *)(path + 8);
        do {
            entry[0] = *(const uint16_t *)(path + 0);
            entry[1] = *(const uint16_t *)(path + 2);
            entry[2] = *(const uint16_t *)(path + 4);
            ++i;
            entry += 4;
        } while (i < count);
    }
}
