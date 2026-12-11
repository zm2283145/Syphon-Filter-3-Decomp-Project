#include "sf3/recovered.h"

int32_t iPlayerHandleWeapons(uint8_t *player, uint32_t requested, int32_t started)
{
    extern int32_t weaponActionTick[] __asm__("gExeTick");
    extern int32_t playerWeaponActionPending;
    extern int16_t gPlayerActionRecordA, gPlayerActionRecordB;
    extern uint8_t playerWeaponActionReady[];
    extern int32_t LOSGetOverrideValue(void);
    extern void playerWeaponActionUpdate(uint8_t *player, uint32_t action);
    register uint32_t action __asm__("$17") = requested;
    register uint8_t *weapon __asm__("$16") = *(uint8_t **)(player + 0x20);
    register int32_t handled __asm__("$19");
    int32_t id, event;
    uint32_t resets;

    __asm__ ("" : "=r"(action) : "0"(action));
    resets = action - 31 < 2;
    handled = 1;
    if (resets) {
        if (started && (*(uint32_t *)(weapon + 0x34) & 1) &&
            **(uint8_t **)(weapon + 0x18)) {
            register uint32_t mask __asm__("$3") = ~1u;
            register uint32_t flags __asm__("$2");
            __asm__ ("" : "=r"(mask) : "0"(mask));
            *(int32_t *)(weapon + 8) = weaponActionTick[0];
            __asm__ ("" : : : "memory");
            flags = *(uint32_t *)(weapon + 0x34) & mask;
            __asm__ ("" : "=r"(flags) : "0"(flags));
            mask = ~2u;
            __asm__ ("" : "=r"(mask) : "0"(mask));
            flags &= mask;
            __asm__ ("" : "=r"(flags) : "0"(flags));
            mask = ~8u;
            __asm__ ("" : "=r"(mask) : "0"(mask));
            flags &= mask;
            __asm__ ("" : "=r"(flags) : "0"(flags));
            *(uint32_t *)(weapon + 0x34) = flags & ~4u;
        }
        if (playerWeaponActionPending)
            playerWeaponActionPending = 0;
        return handled;
    }

    if (action - 29 < 2) {
        register uint32_t key __asm__("$5") = *(uint32_t *)(player + 0x10);
        register int32_t index __asm__("$4");
        register uint32_t residue __asm__("$2") = key & 3;
        register uint32_t mask __asm__("$3");
        register uint32_t word __asm__("$2");
        __asm__ volatile ("" : "=r"(key), "=r"(residue) : "0"(key), "1"(residue));
        index = 29;
        if (residue) {
            index = (residue << 3) + 29;
            key &= ~3u;
        }
        __asm__ ("" : "=r"(key), "=r"(index) : "0"(key), "1"(index));
        word = (int32_t)index >> 5;
        index &= 31;
        mask = 1;
        __asm__ ("" : "=r"(word), "=r"(index), "=r"(mask) : "0"(word), "1"(index), "2"(mask));
        word = ((uint32_t *)(uintptr_t)key)[word];
        mask <<= index;
        __asm__ ("" : "=r"(word), "=r"(mask) : "0"(word), "1"(mask));
        if (!(word & mask) &&
            LOSGetOverrideValue() == -1) {
            uint32_t flags = *(uint32_t *)(weapon + 0x10);
            if (flags & 4) {
                *(uint32_t *)(weapon + 0x10) = flags & ~4u;
                playerWeaponActionUpdate(player, action);
            }
        }
        return handled;
    }

    if (action == 33) {
        register uint32_t key __asm__("$4") = *(uint32_t *)(player + 0x10);
        register uint32_t residue __asm__("$2") = key & 3;
        register int32_t index __asm__("$3") = 1;
        register uint32_t mask __asm__("$5") = 1;
        register uint32_t word __asm__("$2");
        if (residue) {
            residue <<= 3;
            __asm__ ("" : "=r"(residue) : "0"(residue));
            index = residue + 1;
            key &= ~3u;
        }
        __asm__ ("" : "=r"(key), "=r"(index), "=r"(mask) : "0"(key), "1"(index), "2"(mask));
        word = (int32_t)index >> 5;
        index &= 31;
        __asm__ ("" : "=r"(word), "=r"(index) : "0"(word), "1"(index));
        word = ((uint32_t *)(uintptr_t)key)[word];
        index = mask << index;
        __asm__ ("" : "=r"(word), "=r"(index) : "0"(word), "1"(index));
        if (word & index) {
            register int32_t invalid __asm__("$2") = -1;
            __asm__ ("" : "=r"(invalid) : "0"(invalid));
            id = gPlayerActionRecordA;
            __asm__ ("" : "=r"(handled) : "0"(handled));
            if (id != invalid) {
                event = 6;
                goto post;
            }
            return handled;
        }
    }
    if (action == 36) {
        id = gPlayerActionRecordB;
        if (id == -1)
            return handled;
        event = 6;
        __asm__ ("" : : "r"(id));
        goto post;
    }
    if (action == 34) {
        id = gPlayerActionRecordA;
        if (id == -1)
            return handled;
        event = 27;
post:
        SysPostMessage(event, 5, id, id, 0, 0, 0, 0);
        return handled;
    }
    {
        register uint32_t actionOffset __asm__("$2") = action * 8;
        register int32_t result __asm__("$3") = 0;
        __asm__ ("" : "=r"(actionOffset) : "0"(actionOffset));
        if (!playerWeaponActionReady[(actionOffset + action) * 4 + 2])
            result = action != 0;
        __asm__ ("" : "=r"(result) : "0"(result));
        handled = result;
        __asm__ ("" : "=r"(handled) : "0"(handled));
    }
    return handled;
}
