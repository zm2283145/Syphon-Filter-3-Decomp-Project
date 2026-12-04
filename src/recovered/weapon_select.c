#include <stdint.h>

/* WeaponSelect: SF2 prototype SYPHON.MAP name (between WeaponReplace and WeaponDrop in both games).
 * Selects weapon w for a game object: 42 = previous weapon, 41 = next weapon that has a pickup
 * entry and ammo (falls back to the first candidate when none qualifies). Unless quiet is set,
 * updates the HUD weapon display, reloads and plays CAS action 38; always records the weapon in
 * the object's info record. Field names are guesses. */
typedef struct {
    uint8_t pad0[36];
    uint16_t weapon : 6;
    uint16_t rest : 10;
    uint8_t pad38[38];
} ObjectInfo76;

typedef struct {
    uint8_t available;
    uint8_t pad[35];
} WeaponPickupAmmo;

typedef struct {
    uint8_t pad0[8];
    uint16_t ammo[42][2];
} WeaponInventory;

extern ObjectInfo76 *gameObjectsInfo;
extern WeaponPickupAmmo gWeaponPickupAmmo[];
extern int WeaponGetPreviousID(uint8_t *gobj, int id);
extern int WeaponGetNextID(uint8_t *gobj, int id);
extern int WeaponNumAvailable(uint8_t *gobj);
extern void InterfaceWeaponChange(int handle);
extern void WeaponReload(uint8_t *gobj, int w);
extern void CASRequestAction(int id, int action);

void WeaponSelect(uint8_t *gobj, int w, int quiet)
{
    uint8_t *mi = *(uint8_t **)(gobj + 32);
    WeaponInventory *inv = (WeaponInventory *)(mi + 60);
    int cur;
    int first;

    if (w == 42) {
        w = WeaponGetPreviousID(gobj, *(int32_t *)(mi + 228));
    } else if (w == 41) {
        cur = *(int32_t *)(mi + 228);
        w = WeaponGetNextID(gobj, cur);
        first = w;
        if (!quiet && WeaponNumAvailable(gobj) >= 2) {
            while (w != cur) {
                if (gWeaponPickupAmmo[w].available
                    && (inv->ammo[w][1] != 0 || inv->ammo[w][0] != 0))
                    break;
                w = WeaponGetNextID(gobj, w);
            }
            if (w == cur)
                w = first;
        }
        *(int32_t *)((uint8_t *)inv + 168) = w;
        goto done;
    }
    *(int32_t *)(mi + 228) = w;
done:
    if (!quiet) {
        InterfaceWeaponChange(*(int32_t *)(mi + 240));
        WeaponReload(gobj, w);
        CASRequestAction(*(int16_t *)(gobj + 2), 38);
    }
    gameObjectsInfo[*(int16_t *)(gobj + 2)].weapon = w;
}
