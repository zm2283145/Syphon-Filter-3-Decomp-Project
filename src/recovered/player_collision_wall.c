#include "sf3/recovered.h"

void iCollisionWall(SfAddress face, SfAddress edges, SfAddress gobj);

void PlayerCollisionWithWall(SfAddress gobj)
{
    SfAddress wall = *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0xcu) + 0x160u) + 0x120u);

    if (wall != 0) {
        iCollisionWall(*(SfAddress *)(uintptr_t)(wall + 0x168u), wall + 0x164u, gobj);
    }
}
