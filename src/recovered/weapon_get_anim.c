#include <stdint.h>
#include <stddef.h>

/* mWeaponUsed / mWeaponAnimPool are SF2 prototype SYPHON.MAP names. */
extern int mWeaponUsed[30];
extern int mWeaponAnimPool[30];

int WeaponGetAnim(int weapon)
{
    int i;
    for (i = 0; i < 30; i++) {
        if (mWeaponUsed[i] == weapon)
            return mWeaponAnimPool[i];
    }
    return 0;
}