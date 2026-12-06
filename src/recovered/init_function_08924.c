/* SF3 retail BIN/INIT.OVL +0x8924..+0x89C4: InitFunction_08924 (160 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* InitFunction_08924 (offset placeholder; SF2 InitFunction_089DC): finish-init helper after iFinishWeaponCrateInit (linked type-10 chain). */
/* InitFunction_08924: Finish-init helper after iFinishWeaponCrateInit: follows the object's linked-object chain through gameObjectsInfo while each linked GOBJ exists and has type 10, giving each one the object's id at +0x48. Register hint (documented in source): more in $6. */
void InitFunction_08924(struct Obj { int16_t f0; int16_t f2; } *obj)
{
    struct GOI { uint8_t pad00[0x30]; int32_t f30; uint8_t pad34[0x14]; int16_t f48; uint8_t pad4a[2]; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    register uint8_t more __asm__("$6") = 1; /* register hint: retail keeps the continue flag in a2 (gameObjectsInfo in a3); emits no code */
    int32_t id = obj->f2;

    do {
        id = gGOI[id].f30;
        if (id != -1 && gGobjArray[id] != 0 && ((uint8_t *)gGobjArray[id])[0x26] == 10)
            gGOI[id].f48 = obj->f2;
        else
            more = 0;
    } while (more);
}
