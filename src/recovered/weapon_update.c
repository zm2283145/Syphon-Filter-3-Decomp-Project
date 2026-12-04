#include "sf3/recovered.h"

/* WeaponUpdate: SF2 SYPHON.MAP name by position and size (SF2 0x8006072C, 500 bytes in both). Updates the 30 dropped-weapon
 * pickups (mWeaponUsed: sector index or -1, mWeaponAnimPool display anims, mWeaponFramePool 36-byte frames): in an active
 * sector the anim is shown and, when the player (gobj) comes within 192 units, the weapon is offered through
 * PickupSetDataIDs/PickupObjectSet (ammo from the weapon table +14) and removed once PickupObjectTake succeeds; in an
 * inactive sector the anim is hidden. The 36-byte weapon-table view keeps the table address unhoisted, as in retail. */
typedef struct { int32_t vx, vy, vz, pad; } SfWuVec;

void WeaponUpdate(uint8_t *gobj)
{
    extern int32_t mWeaponUsed[30];
    extern uint8_t *mWeaponAnimPool[30];
    extern uint8_t mWeaponFramePool[];
    extern uint8_t *gTerrSector_b __asm__("gTerrSector");
    extern struct { uint8_t pad[14]; uint8_t ammo; uint8_t rest[21]; } gWeaponInfo[30];
    extern void EGSDisplayAddAnim(uint8_t *display, uint8_t *anim);
    extern void EGSDisplayDeleteAnim(uint8_t *display, uint8_t *anim);
    extern void PickupSetDataIDs_s(uint32_t packed, int16_t *a, int16_t *b) __asm__("PickupSetDataIDs");
    extern void PickupObjectSet(int32_t id, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    extern uint8_t PickupObjectTake(int32_t id, int32_t a);
    uint8_t **disp = *(uint8_t ***)(*(uint8_t **)(gobj + 32) + 248);
    int32_t i;
    SfWuVec pos;
    int32_t dist;
    int16_t id1;
    int16_t id2;
    int32_t ammo;

    for (i = 0; i < 30; i++) {
        uint8_t *anim = mWeaponAnimPool[i];

        if (mWeaponUsed[i] < 0)
            continue;
        if (**(int32_t **)(gTerrSector_b + mWeaponUsed[i] * 64) != 0) {
            if (*(uint8_t **)(anim + 12) == 0) {
                *(uint8_t **)(anim + 12) = mWeaponFramePool + i * 36;
                EGSDisplayAddAnim(*disp, anim);
            }
            pos = *(SfWuVec *)*(uint8_t **)(gobj + 12);
            pos.vy = -pos.vy;
            EGSGeometry_GetFuzzyDistancePoint2Point(&pos.vx, (int32_t *)(*(uint8_t **)(anim + 12) + 20), &dist);
            if (dist < 192) {
                PickupSetDataIDs_s(anim[22], &id1, &id2);
                if (id2 != 0)
                    ammo = gWeaponInfo[id2].ammo;
                else
                    ammo = 0;
                PickupObjectSet(*(int16_t *)(gobj + 2), -1, id1, id2, ammo, 0);
                if (PickupObjectTake(*(int16_t *)(gobj + 2), 0)) {
                    mWeaponUsed[i] = -1;
                    EGSDisplayDeleteAnim(gCameraArray, anim);
                }
            }
        } else if (*(uint8_t **)(anim + 12) != 0) {
            *(uint8_t **)(anim + 12) = 0;
            EGSDisplayDeleteAnim(*disp, anim);
        }
    }
}
