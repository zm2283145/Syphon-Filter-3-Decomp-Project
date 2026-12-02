#include "sf3/recovered.h"

/* The mapped SHReq callee is referenced here, not reconstructed by this file. */
extern void SHReq(int32_t object_id, uint32_t active);

void GSActivateGameObject(const uint8_t *object)
{
    SHReq(*(const int16_t *)(object + 2), 1);
}

void GSDeactivateGameObject(const uint8_t *object)
{
    if (!(object[39] & 1)) {
        SHReq(*(const int16_t *)(object + 2), 0);
    }
}
