#include "sf3/recovered.h"

extern SfAddress sf3_fog_object_event_hook;
extern uint8_t sf3_fog_jungle3_destroyed_hook[];
extern void SF3FOG_Jungle3ObjectEvent(const uint8_t *object, int32_t event);

void SF3FOG_Jungle3Install(int32_t mode)
{
    (void)mode;
    sf3_fog_object_event_hook = (SfAddress)(uintptr_t)SF3FOG_Jungle3ObjectEvent;
    DamageSetDestroyedCallback((SfAddress)(uintptr_t)sf3_fog_jungle3_destroyed_hook);
}
