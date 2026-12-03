#include <stdint.h>

/* PlayerReloadCAS: SF2 SYPHON.MAP name by position (PlayerChangeSniperWpnCAS area: PlayerReloadCAS, PlayerReinit;
 * 280 bytes in both games). CAS callback for the reload animation of game object id: event 100 plays the reload
 * sound; otherwise (with a scope-less sniper mode) it reloads the current weapon (+228 of the object info) and, if
 * that worked or the weapon is one of types 16/24/27, requests action 6 when the CAS state is 6 and then action 85
 * (types 16/24/27) or 62. */
void PlayerReloadCAS(int16_t id, int32_t event)
{
    extern uint8_t **gGobjArrayP __asm__("gGobjArray");
    extern void WeaponPlayReloadSndCASAnimCB(short id, int unused, int empty);
    extern uint8_t SniperModeHasNoZoomScope(uint8_t *owner);
    extern uint8_t WeaponReload(uint8_t *gobj, int weapon);
    extern void CASRequestAction(int16_t id, int32_t action);
    uint8_t *gobj = gGobjArrayP[id];
    int32_t weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
    uint8_t special;

    if (event == 100) {
        WeaponPlayReloadSndCASAnimCB(id, 100, 1);
        return;
    }
    if (SniperModeHasNoZoomScope(gobj)) {
        special = 0;
        if (weapon == 16 || weapon == 24 || weapon == 27)
            special = 1;
        if (WeaponReload(gobj, weapon) || special) {
            if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 56) == 6)
                CASRequestAction(*(int16_t *)(gobj + 2), 6);
            if (!special)
                CASRequestAction(*(int16_t *)(gobj + 2), 62);
            else
                CASRequestAction(*(int16_t *)(gobj + 2), 85);
        }
    }
}