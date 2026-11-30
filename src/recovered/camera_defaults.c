#include "sf3/recovered.h"

uint32_t GameCameraCurrentModeGetDefaultDistance(const uint8_t *camera,
                                                  uint32_t *output)
{
    uint32_t mode = *(const uint32_t *)(camera + 0x134);
    const uint8_t *slot = camera + mode * 60;
    uint32_t profile = *(const uint32_t *)(slot + 0xe60);
    uint32_t result;
    camera += profile * 224;
    result = *(const uint32_t *)(camera + 0x164);
    *output = result;
    return result;
}

uint32_t GameCameraCurrentModeGetDefaultPitchAngle(const uint8_t *camera,
                                                    uint32_t *output)
{
    uint32_t mode = *(const uint32_t *)(camera + 0x134);
    const uint8_t *slot = camera + mode * 60;
    uint32_t profile = *(const uint32_t *)(slot + 0xe60);
    uint32_t result;
    camera += profile * 224;
    result = *(const uint32_t *)(camera + 0x154);
    *output = result;
    return result;
}
