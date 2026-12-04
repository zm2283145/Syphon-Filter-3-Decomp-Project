#include "sf3/recovered.h"

/* NPCThrowGrenade: SF2 SYPHON.MAP name by position (NPCGetGrenadeLink, NPCThrowGrenade, NPCPointActionThrowGrenade in
 * both games; 572 bytes in both). Throws the NPC's reserved grenade at dest: without a grenade or a grenade weapon
 * (types 31/32) it switches to the grenade weapon and heads for the point instead; otherwise, unless the state bit 24
 * blocks it, it faces the target, clears the walk flags, aims the grenade, requests CAS action 116, stamps the action
 * time, marks the target as seen and sets the next fire delay from the weapon fire rate plus 20..51. */
void NPCThrowGrenade(uint8_t *npc, int32_t *dest)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uintptr_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uintptr_t)bits_ & ~(uintptr_t)3); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1u << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    extern uint8_t *pathInfo;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Info; /* name is a guess (second player info pointer) */
    extern int32_t gExeTickFar[] __asm__("gExeTick");
    extern uint8_t *npcFindGrenade(uint8_t *npc);
    extern void NPCChangeWeapon(int32_t id, int32_t weapon);
    extern void npcSetGrenadeDestination(uint8_t *grenade, int32_t *dest, int32_t flag);
    extern void NPCSetLOSFirstSeen(uint8_t *npc, int32_t flag);
    extern int32_t WeaponGetPlayerFireRate(int32_t weapon);
    extern void MovementGobjSetOrientationXZ_l(uint8_t *gobj, int32_t *dir, int flag) __asm__("MovementGobjSetOrientationXZ");
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);
    int32_t type = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(npc + 2) * 76 + 36) & 0x3F;
    /* Retail reuses the lookup result for the weapon-type test after
     * saving the grenade pointer. */
    union {
        uint8_t *grenade;
        int32_t flag;
    } result;
    uint8_t *grenade;
    int32_t isGrenade;
    int32_t weapon;
    int32_t rate;

    result.grenade = npcFindGrenade(npc);
    grenade = result.grenade;
    result.flag = (uint32_t)(type - 31) < 2;
    isGrenade = result.flag;
    if (grenade == NULL || !isGrenade) {
        if (isGrenade)
            NPCChangeWeapon(*(int16_t *)(npc + 2), type);
        else
            NPCChangeWeapon(*(int16_t *)(npc + 2), 31);
        NPCPathDeltaToAction((uint32_t)pathInfo, npc, (uint32_t *)dest, (uint32_t *)(state + 16));
        return;
    }
    if (grenade[0] && !BIT_ARRAY_TEST(*(uint8_t **)(npc + 16), 24)) {
        MovementGobjSetOrientationXZ_l(npc, (int32_t *)(state + 16), 0);
        *(int32_t *)(state + 36) &= ~0x1F0000;
        *(int32_t *)(grenade + 4) = type;
        npcSetGrenadeDestination(grenade, dest, 1);
        CASRequestAction(*(int16_t *)(npc + 2), 116);
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 28) = gExeTickFar[0];
        NPCSetLOSFirstSeen(npc, 1);
        if (npc == gPlayerInfo || npc == gPlayer2Info)
            weapon = *(int32_t *)(*(uint8_t **)(npc + 32) + 228);
        else
            weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(npc + 2) * 76 + 36) & 0x3F;
        rate = WeaponGetPlayerFireRate(weapon);
        state[56] = rate + 20 + (rand() & 0x1F);
        *(int32_t *)(ai + 4) &= ~0x800;
    }
#undef BIT_ARRAY_TEST
}
