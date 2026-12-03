#include "sf3/recovered.h"

/* GameCameraShakeStop: SYPHON.MAP name (SF2 positional + byte-identical to SF2). Clears the shake's active word (+4). */
void GameCameraShakeStop(uint8_t *shake)
{
    *(int32_t *)(shake + 4) = 0;
}