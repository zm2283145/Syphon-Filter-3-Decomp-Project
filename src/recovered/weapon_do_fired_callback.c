#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_weapon_do_fired_callback.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void WeaponDoFiredCallback(int weapon, int shooter)
{
    extern short gSneakFailObjID;
    if (gSneakFailObjID != -1)
        SysPostMessage(6, 5, weapon, gSneakFailObjID, shooter, 0, 0, 0);
}
