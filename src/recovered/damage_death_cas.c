#include "sf3/recovered.h"

/* gPlayerInfo is the SF2 prototype SYPHON.MAP counterpart name; the second
 * player record name gPlayer2Info is a guess. */
extern SfAddress gPlayerInfo;
extern SfAddress gPlayer2Info;

void SniperSetMode(SfAddress gobj, uint32_t mode);
void EGSAnimShowDetailDef(SfAddress anim);

void DamageDeathCAS(int16_t index)
{
    SfAddress gobj = gGobjArray[index];
    int16_t *hitpoints = (int16_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x18u) + 8u);

    if (*hitpoints != -2) {
        *hitpoints = -1;
    }
    if (gobj == gPlayerInfo || gobj == gPlayer2Info) {
        *(int16_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x18u) + 6u) = 0;
        if (*(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x20u) + 0x21cu) != 0) {
            SniperSetMode(gobj, 0);
        }
    }
    if ((uint8_t)(*(uint8_t *)(uintptr_t)(gobj + 0x26u) - 1) >= 2) {
        SfAddress anim = *(SfAddress *)(uintptr_t)(gobj + 8u);

        if (*(uint8_t *)(uintptr_t)(anim + 10u) & 8) {
            EGSAnimShowDetailDef(anim);
        }
    }
}
