#include "sf3/recovered.h"

void InitBxv2(SfAddress faces, SfAddress gobj, int32_t damage, uint32_t flags);

void InitBxv(SfAddress gobj)
{
    InitBxv2(gobj + 48, gobj, (*(uint32_t *)(uintptr_t)(gobj + 0x28u) & 0x8000) ? 666 : 0, 0);
}
