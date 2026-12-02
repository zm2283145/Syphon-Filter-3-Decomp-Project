#include "sf3/recovered.h"

int32_t EGSDisplayAddSprite(uint8_t *display, uint8_t *object)
{
    *(SfAddress *)(object + 0x28) = EGSListAdd((SfAddress *)(display + 0x90),
                                              (SfAddress)(uintptr_t)object);
    return 0;
}
