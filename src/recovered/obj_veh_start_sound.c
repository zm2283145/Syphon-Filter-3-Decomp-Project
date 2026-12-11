#include <stdint.h>

/* The native BNR dispatcher supplies the module base in S7. */
register const uint8_t *module __asm__("$23");

extern void ObjectStartAmbientSoundCheck(int32_t, int32_t, int32_t, int32_t, int32_t);
extern void SysExeTickQueueTimer(const void *callback, uint32_t ticks, void *data);

void SF3ObjVehStartSoundCheck(void *object, int32_t sound, int32_t range)
{
    register const uint8_t *callback __asm__("$4");

    ObjectStartAmbientSoundCheck(sound, range, 2, (int32_t)(uintptr_t)object, 0);
    callback = module;
    __asm__("" : "=r"(callback) : "0"(callback));
    SysExeTickQueueTimer(callback + 0x15f0, 5, object);
}
