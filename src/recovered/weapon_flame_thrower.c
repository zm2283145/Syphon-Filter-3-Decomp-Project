#include <stdint.h>

/* WeaponFlameThrower: SF2 prototype SYPHON.MAP name (same routine between PlayerRequestRadio and
 * PlayerBeatCASAnimCB in both games; SF3 uses weapon 25). Turning it on remembers the current
 * weapon (SF2 MAP: function-local static wpnID, here an extern of the same name), adds and selects
 * the flamethrower, resets the sniper mode and plays CAS actions 118/43; turning it off removes it,
 * reselects the remembered weapon and plays action 118. The flag byte is gPlayerInfo+536 (guess). */
extern uint8_t gPlayerInfo[];
extern int32_t wpnID;
extern void WeaponAdd(uint8_t *gobj, int weapon, int flag);
extern void WeaponRemove(uint8_t *gobj, int weapon);
extern void WeaponSelect(uint8_t *gobj, int weapon, int quiet);
extern void SniperSetMode(uint8_t *gobj, int mode);
extern void CASRequestAction(int id, int action);

void WeaponFlameThrower(uint8_t *gobj, uint8_t on)
{
    int cur;

    if (on) {
        gPlayerInfo[536] = 0;
        cur = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
        if (cur == 25)
            return;
        wpnID = cur;
        WeaponAdd(gobj, 25, 0);
        WeaponSelect(gobj, 25, 0);
        SniperSetMode(gobj, 0);
        SniperSetMode(gobj, 1);
        CASRequestAction(*(int16_t *)(gobj + 2), 118);
        CASRequestAction(*(int16_t *)(gobj + 2), 43);
    } else {
        gPlayerInfo[536] = 1;
        if (*(int32_t *)(*(uint8_t **)(gobj + 32) + 228) != 25)
            return;
        WeaponRemove(gobj, 25);
        WeaponSelect(gobj, wpnID, 0);
        SniperSetMode(gobj, 0);
        SniperSetMode(gobj, 0);
        CASRequestAction(*(int16_t *)(gobj + 2), 118);
    }
}
