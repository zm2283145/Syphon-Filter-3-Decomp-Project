#include "sf3/recovered.h"

int32_t CobjRemoveCollisionBoxGobj(SfCollisionBoxOwner12 *owner)
{
    SF_COBJ_FLAGS(owner)->flags_0b&=0xf9u;
    return 1;
}
