#include "sf3/recovered.h"

SfAddress GameCameraGetPrimaryGobj(const uint8_t *camera)
{
    return *(const SfAddress *)(camera + 0xdc);
}
