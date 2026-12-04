#include <stddef.h>
#include "sf3/weapon_bit_test.h"

extern uint8_t mWeaponPrev[];

/* SF2 SYPHON.MAP names WeaponGetPreviousID. Walk the predecessor table
 * until a weapon is available, the search wraps, or the current weapon is reached. */
int WeaponGetPreviousID(uint8_t *gobj, int id)
{
    uint8_t *info = *(uint8_t **)(gobj + 32);
    uint32_t *available = (uint32_t *)(info + 60);
    int start = id;

    if (available != NULL) {
        int current;
        id = mWeaponPrev[id];
        current = *(int32_t *)(info + 228);
        if (id != current) {
            uint32_t *bits = available;
            uintptr_t alignMask = ~(uintptr_t)3;
            uint32_t lowBit = 1;
            int stop = current;

            do {
                if (SF3_WEAPON_BIT_TEST(bits, id, alignMask, lowBit))
                    break;
                if (id == start)
                    break;
                id = mWeaponPrev[id];
            } while (id != stop);
        }
    }
    return id;
}
