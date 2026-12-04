#include "sf3/recovered.h"

/* InterfaceWeaponDisplayUpdate: SYPHON.MAP name. Rebuilds the weapon rounds string for the interface owner's current
 * weapon (+228 of its info; SF2 +204) and replaces the weapon rounds text (+2848; SF2 +2844) with it. */
void InterfaceWeaponDisplayUpdate(uint8_t *iface)
{
    extern void WeaponMakeRoundsString(int32_t owner, int32_t weapon, char *buf);
    extern int32_t TextReplaceString(int32_t handle, char *text);
    char buf[16];
    uint8_t *info = *(uint8_t **)(iface + 32);
    int32_t handle = *(int32_t *)(iface + 2848);

    WeaponMakeRoundsString(*(int32_t *)info, *(int32_t *)(info + 228), buf);
    handle = TextReplaceString(handle, buf);
    *(int32_t *)(iface + 2848) = handle;
}
