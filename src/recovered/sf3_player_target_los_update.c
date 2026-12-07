/* sf3_player_target_los_update (SF3 0x8003F190, 1068 bytes; no SF1/SF2 counterpart or MAP name, placeholder name).
 * If the player's control record holds a target gobj id, runs _LOSPoint2Point from the player to the target and
 * drops the target (-1) when the line is blocked; otherwise an awareness-2 NPC target is forced to level 0 and
 * flagged. Then, for each active player (both in multiplayer), picks a +/-20 nudge from the other player's
 * stance/yaw difference and writes it to the camera or the target record.
 * Authored layout: the LOS record and the two yaw vectors share one stack union (retail frame reuse);
 * the yaw difference lives in a two-word local; abs() is the gcc ABS_EXPR expansion.
 * The subtraction is written -b + a, the operand order that reproduces retail's load order.
 * Built -G8 --dont-force-G0 with every global except D_80121DF0 named in --absolute-externs. */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } SfKVec;
typedef struct {
    SfKVec *from;
    SfKVec *to;
    uint8_t *gobj;
    int32_t flags;
    int32_t pad10[3];
    int32_t hit[6];
} SfKLos;
typedef struct {
    uint8_t *gobj;
    uint8_t pad_4[0x594 - 4];
} SfKPlayer;

extern uint8_t **gGobjArray;
extern int32_t D_80121DF0;
extern uint8_t gMultiPlayerFlag;
extern int32_t gSystemTick;
extern uint8_t gPlayerRadioFlag;
extern int32_t losSortedCount;
extern int16_t losMaxDistance;
extern SfKPlayer gPlayerInfo[];
extern uint8_t *losHitsSorted;
extern int abs(int);
extern void _LOSPoint2Point(SfKLos *los);
extern void npcForceAwarenessLevel(uint8_t *npc, int32_t level);

void sf3_player_target_los_update(uint8_t *gobj)
{
    uint8_t *ctl = *(uint8_t **)(gobj + 0x20);
    uint8_t *state = ctl + 4;
    int32_t player = 0;
    int32_t pass = 0;
    int32_t id = *(int32_t *)(ctl + 0x14);
    int32_t delta;
    uint8_t *target;
    uint8_t *other;
    uint8_t *ref;
    int32_t shake;
    SfKVec from;
    SfKVec to;
    union {
        SfKLos los;
        struct { SfKVec a, b; } v;
    } u;
    int32_t d[2];
    int32_t v;

    if (id != -1 && !(*(uint32_t *)(ctl + 0x34) & 0x10000)) {
        target = gGobjArray[id];
        from = **(SfKVec **)(gobj + 0xC);
        to = **(SfKVec **)(target + 0xC);
        u.los.from = &from;
        u.los.to = &to;
        u.los.gobj = gobj;
        u.los.flags = 0;
        u.los.hit[0] = 0;
        u.los.hit[1] = 0;
        u.los.hit[2] = 0;
        u.los.hit[3] = 0;
        u.los.hit[4] = 0;
        u.los.hit[5] = 0;
        _LOSPoint2Point(&u.los);
        if ((losSortedCount == 0 && *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x21C) != 0) ||
            (*(int32_t *)(losHitsSorted + 0x48) != *(int32_t *)(target + 8) &&
             *(uint32_t *)(losHitsSorted + 4) < (uint32_t)losMaxDistance))
            *(int32_t *)(state + 0x10) = -1;
        else if (target[0x26] == 2 && *(int16_t *)(*(uint8_t **)(target + 0x18) + 8) != 0x7FFF) {
            npcForceAwarenessLevel(target, 0);
            *(uint32_t *)(*(uint8_t **)(target + 0x1C) + 0xC) |= 0x1000;
        }
    }
    *(uint32_t *)(state + 0x30) |= 0x10000;
    do {
        if (gMultiPlayerFlag) {
            if (pass == 0) {
                if (gobj == gPlayerInfo[0].gobj)
                    player = 0;
                else if (gobj == gPlayerInfo[1].gobj)
                    player = 1;
                else
                    player = -1;
            } else if (player == 0)
                player = 1;
            else
                player = 0;
        }
        other = gPlayerInfo[player].gobj;
        shake = -1;
        if ((*(uint32_t *)(*(uint8_t **)(other + 0x10) + 8) & 0x80) || (*(uint8_t **)(other + 0x10))[0xC] == 8) {
            u.v.a = *(SfKVec *)(*(uint8_t **)(other + 0xC) + 0x80);
            u.v.b = *(SfKVec *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xF8) + 0x40);
            d[0] = (-u.v.b.vy + u.v.a.vy) & 0xFFF;
            if (d[0] > 0x800)
                d[0] -= 0x1000;
            v = abs(d[0]);
            d[0] = v;
            if (v < 0x44C && (*(uint8_t **)(other + 0x10))[0xC] == 8)
                shake = -0x14;
            else if (v > 0x44C && (*(uint8_t **)(other + 0x10))[0xC] != 8)
                shake = -0x14;
            else {
                D_80121DF0 = gSystemTick;
                shake = 0x14;
            }
        } else if ((*(uint8_t **)(other + 0x10))[0xC] == 5 || (*(uint8_t **)(other + 0x10))[0xC] == 0xA) {
            if ((uint32_t)(gSystemTick - D_80121DF0) < 5)
                shake = 0x14;
        } else {
            if (gPlayerRadioFlag)
                shake = -0x14;
            D_80121DF0 = 0;
        }
        if (shake != -1) {
            ref = **(uint8_t ***)(*(uint8_t **)(gobj + 0x20) + 0xF8);
            if (*(uint8_t **)(other + 8) == *(uint8_t **)(ref + 0x9C))
                *(int16_t *)(ref + 0x1A2) = shake;
            else
                *(int8_t *)(*(uint8_t **)(other + 8) + 0x16) = shake;
        }
        pass++;
    } while (gMultiPlayerFlag && pass != 2);
}
