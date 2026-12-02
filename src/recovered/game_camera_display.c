#include "sf3/recovered.h"

void GameCameraDisplay(const SfCameraDisplayView *camera, uint32_t flags)
{
    CameraDisplay(camera, flags & 255u);
}
