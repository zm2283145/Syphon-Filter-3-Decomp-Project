#include "sf3/recovered.h"

/* Ported from the SF2 repository source (collision_init.c). */
void FriendlyInit(void);

int32_t CollisionInit(void)
{
    FriendlyInit();
    return 1;
}
