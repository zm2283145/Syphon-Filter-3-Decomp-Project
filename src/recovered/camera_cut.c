#include "sf3/recovered.h"

void GameCameraRequestCut(uint8_t *camera)
{
    camera[0x129a] = 1;
}
