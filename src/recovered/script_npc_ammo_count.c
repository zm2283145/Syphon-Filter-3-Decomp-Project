#include "sf3/script.h"

/* ssData is the SF2 prototype SYPHON.MAP name of the counterpart global.
 * gGobjArrayFar aliases gGobjArray (0x80121C00); the incomplete array type
 * keeps its absolute LUI addressing while ssData stays GP-relative. */
extern int32_t ssData;
extern SfAddress *gGobjArrayFar[];

int32_t WeaponGetTotalAmmoCount(SfAddress gobj);

void ssNpcGetAmmoCountFcn(int16_t index)
{
    ssData = WeaponGetTotalAmmoCount(gGobjArrayFar[0][index]);
}
