#include "sf3/recovered.h"

void GameCameraRequestCut(uint8_t *camera)
{
    camera[0x129a] = 1;
}

void GameCameraSetCollision(uint8_t *camera, uint8_t collision)
{
    camera[0x1298] = collision;
}
