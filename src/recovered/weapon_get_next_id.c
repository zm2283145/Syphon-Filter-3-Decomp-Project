#include <stddef.h>
#include "sf3/weapon_bit_test.h"

extern uint8_t mWeaponNext[];
extern uint32_t WeaponNumAvailable(const uint8_t *owner);

/* SF2 SYPHON.MAP names WeaponGetNextID. Walk the successor table
 * until a weapon is available, the search wraps, or the current weapon is reached. */
int WeaponGetNextID(uint8_t *gobj, int id)
{
    uint8_t *info = *(uint8_t **)(gobj + 32);
    int start = id;

    if ((int32_t)WeaponNumAvailable(gobj) > 0) {
        int current;
        id = mWeaponNext[id];
        current = *(int32_t *)(info + 228);
        if (id != current) {
            uint32_t *bits = (uint32_t *)(*(uint8_t **)(gobj + 32) + 60);
            uintptr_t alignMask = ~(uintptr_t)3;
            uint32_t lowBit = 1;
            int stop = current;

            do {
                if (SF3_WEAPON_BIT_TEST(bits, id, alignMask, lowBit))
                    break;
                if (id == start)
                    break;
                id = mWeaponNext[id];
            } while (id != stop);
        }
    }
    return id;
}
