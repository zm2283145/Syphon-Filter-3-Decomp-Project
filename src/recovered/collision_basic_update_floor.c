#include "sf3/recovered.h"

void CollisionGobjBasicUpdate_LOS(SfAddress gobj);
void iCollisionGobjBasicUpdate_Floor(SfAddress gobj);

void CollisionGobjBasicUpdate_Floor(SfAddress gobj)
{
    if (*(uint8_t *)(uintptr_t)(gobj + 0x26u) == 9) {
        CollisionGobjBasicUpdate_LOS(gobj);
    } else {
        iCollisionGobjBasicUpdate_Floor(gobj);
    }
}
