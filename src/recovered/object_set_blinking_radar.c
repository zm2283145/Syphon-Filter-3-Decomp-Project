#include "sf3/recovered.h"

/* ObjectSetBlinkingRadar: SF2 SYPHON.MAP name by position (SF2 0x800430CC, same 120 bytes; follows ObjectRadarRemove).
 * Clears radar flag 0x20 of the object's gobj (+39), also 0x10 unless its type (+38) is 2 or 17, and removes it from the
 * radar when its display slot is in use. Retail passes the loaded type and flag bytes on to ObjectRadarRemove (a1/a2
 * stay allocated as arguments), so the call is declared with three parameters here. */
void ObjectSetBlinkingRadar(int32_t id)
{
    extern void ObjectRadarRemove3(int32_t id, int32_t type, int32_t flags) __asm__("ObjectRadarRemove");
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    int32_t flags = gobj[39];
    int32_t type = gobj[38];

    gobj[39] = flags & 0xDF;
    if (type != 2 && type != 17)
        gobj[39] = flags & 0xCF;
    if (**(int32_t **)(gobj + 8) != 0)
        ObjectRadarRemove3(id, type, flags);
}
