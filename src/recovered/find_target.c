#include "sf3/recovered.h"

int32_t FindTarget(uint8_t *object)
{
    typedef struct {
        uint8_t pad0[36];
        uint16_t status;
        uint8_t pad1[4];
        uint8_t type;
        uint8_t pad2[33];
    } ObjectInfo;
    typedef struct {
        uint8_t ready;
        uint8_t pad0[11];
        uint32_t ownership;
        uint8_t pad1[20];
    } TargetStatus;
    typedef struct {
        int32_t x, y, z;
    } Position;
    extern uint8_t targetMultiplayer[16];
    extern uint16_t targetDistanceLimit;
    extern const int16_t targetTaserSelection;
    extern uint8_t *volatile targetPlayer, *volatile targetOtherPlayer;
    extern uint8_t **volatile targetObjects;
    extern ObjectInfo *volatile targetObjectInfo;
    extern TargetStatus targetStatuses[];
    extern uint8_t (*volatile targetFilter)(int16_t);
    extern uint8_t ValidateTarget(uint8_t *, int32_t, int32_t);
    extern int32_t NPCPickNPCTarget(int32_t);
    extern int32_t npcAreYouACop(uint8_t *);
    extern int32_t npcGetActive(int32_t, int32_t);
    extern int EGSGeometry_GetFuzzyXZDistancePoint2Point(int *, int *, int *);
    struct {
        Position position;
        uint8_t pad0[4];
        int32_t distance;
        uint8_t pad1[4];
    } scratch;
    register uint8_t *self __asm__("$17");
    register int32_t nearest __asm__("$21");
    int32_t fallback;
    register int32_t normalDistance __asm__("$22");
    register int32_t fallbackDistance __asm__("$23");
    register int32_t index __asm__("$20");
    register uint8_t *candidate __asm__("$18");
    register int32_t eligible __asm__("$19");
    register int32_t multiplayer __asm__("$2");
    register int32_t start __asm__("$4");
    register int32_t arrayOffset __asm__("$2");

#define SHORT_AT(ptr, offset) (*(int16_t *)((ptr) + (offset)))
#define WORD_AT(ptr, offset) (*(uint32_t *)((ptr) + (offset)))
#define PTR_AT(ptr, offset) (*(uint8_t **)((ptr) + (offset)))
#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
    multiplayer = targetMultiplayer[0];
    normalDistance = targetDistanceLimit;
    __asm__ ("" : "=r"(normalDistance) : "0"(normalDistance), "r"(multiplayer));
    self = object;
    BIND(self);
    nearest = -1;
    BIND(nearest);
    fallback = -1;
    BIND(fallback);
    fallbackDistance = 32000;
    BIND(fallbackDistance);
    if (multiplayer) {
        register uint8_t *argObject __asm__("$4");
        register int32_t targetIndex __asm__("$5");
        register int32_t valid __asm__("$2");
        register int32_t one __asm__("$6");
        uint8_t *other = targetPlayer;
        if (self == other)
            other = targetOtherPlayer;
        nearest = SHORT_AT(other, 2);
        __asm__ ("" : "=r"(self) : "0"(self), "r"(nearest));
        argObject = self;
        targetIndex = nearest;
        /* Keep the constant third argument in the native call delay slot. */
        __asm__ ("" : "=r"(targetIndex) : "0"(targetIndex) : "$6");
        one = 1;
        valid = ValidateTarget(argObject, targetIndex, one);
        if (!(uint8_t)valid)
            nearest = -1;
        goto select_result;
    }

    {
        register int32_t type __asm__("$3") = self[38];
        BIND(type);
        if (type == 2) {
            nearest = SHORT_AT(targetPlayer, 2);
            if (PTR_AT(self, 28))
                nearest = NPCPickNPCTarget(SHORT_AT(self, 2));
            goto select_result;
        }
    }
    {
        register int32_t taser __asm__("$2");
        taser = targetTaserSelection;
        if (taser >= 0)
            return taser;
    }
    start = 0;
    goto scan_next;
    do {
        register int32_t faction __asm__("$16");
        uint8_t *health;
        register uint8_t *flags __asm__("$4");
        register uint8_t *currentPlayer __asm__("$2");
        register uint8_t **objects __asm__("$3") = targetObjects;
        BIND(index);
        candidate = *(uint8_t **)((uint32_t)arrayOffset + (uint32_t)objects);
        start = -1;
        if (!candidate || !PTR_AT(candidate, 24))
            goto scan_next;
        if (self == targetPlayer || self == targetOtherPlayer) {
            register uint8_t *controls __asm__("$2") = PTR_AT(self, 32);
            BIND(controls);
            faction = WORD_AT(controls, 228);
        } else {
            register int32_t selfIndex __asm__("$3") = SHORT_AT(self, 2);
            register uint32_t status __asm__("$2") = targetObjectInfo[selfIndex].status;
            BIND(status);
            faction = status & 63;
        }
        currentPlayer = targetPlayer;
        BIND(currentPlayer);
        if (self != currentPlayer && self != targetOtherPlayer) {
            eligible = 1;
        } else {
            eligible = 0;
            if (npcAreYouACop(candidate))
                goto apply_eligibility;
            if (WORD_AT(PTR_AT(candidate, 28), 12) & 0x4000) {
                int32_t controller = (targetStatuses[faction].ownership >> 6) & 1023;
                if (controller == 1022)
                    controller = -2;
                if (controller != -2)
                    goto apply_eligibility;
            }
            if (!targetStatuses[faction].ready)
                goto apply_eligibility;
            {
                uint8_t (*filter)(int16_t) = targetFilter;
                if (filter && !filter((int16_t)index))
                    goto apply_eligibility;
            }
            eligible = 1;
        }
apply_eligibility:
        BIND(eligible);
        {
            register int32_t zero __asm__("$0");
            register int32_t active __asm__("$2");
            register int32_t enabled __asm__("$5");
            register uint32_t oldFlags __asm__("$3");
            register uint32_t inactiveMask __asm__("$2");
            register uint32_t enabledBit __asm__("$2");
            health = PTR_AT(candidate, 24);
            active = SHORT_AT(health, 8);
            flags = PTR_AT(candidate, 20);
            __asm__ ("" : "=r"(zero));
            enabled = zero;
            if (active > 0)
                enabled = eligible;
            BIND(enabled);
            inactiveMask = 0xfffe0000u;
            BIND(inactiveMask);
            oldFlags = WORD_AT(flags, 0);
            __asm__ ("" : "=r"(inactiveMask) : "0"(inactiveMask), "r"(oldFlags));
            inactiveMask |= 0xffffu;
            oldFlags &= inactiveMask;
            BIND(oldFlags);
            enabledBit = enabled << 16;
            BIND(enabledBit);
            oldFlags |= enabledBit;
            BIND(oldFlags);
            WORD_AT(flags, 0) = oldFlags;
        }
        if (!(WORD_AT(PTR_AT(candidate, 20), 0) & (1u << 19)) ||
            index == SHORT_AT(self, 2))
            goto next;
        if (PTR_AT(self, 32)[1408] && index == SHORT_AT(PTR_AT(self, 20), 0))
            goto next;

        {
            register int32_t accepted __asm__("$16") = ValidateTarget(self, index, 1);
            {
                uint8_t *fixed = PTR_AT(candidate, 28);
                if (fixed &&
                    (SHORT_AT(PTR_AT(candidate, 20), 0) == SHORT_AT(targetPlayer, 2) ||
                     (targetMultiplayer[0] &&
                      SHORT_AT(PTR_AT(candidate, 20), 0) == SHORT_AT(targetOtherPlayer, 2)))) {
                    scratch.distance = SHORT_AT(fixed, 14);
                } else {
                    uint8_t *matrix = PTR_AT(PTR_AT(candidate, 8), 12);
                    register int32_t x __asm__("$2");
                    register int32_t y __asm__("$2");
                    register int32_t z __asm__("$3");
                    x = WORD_AT(matrix, 20);
                    *(volatile int32_t *)&scratch.position.x = x;
                    y = WORD_AT(matrix, 24);
                    *(volatile int32_t *)&scratch.position.y = y;
                    z = WORD_AT(matrix, 28);
                    *(volatile int32_t *)&scratch.position.y = -y;
                    *(volatile int32_t *)&scratch.position.z = z;
                    EGSGeometry_GetFuzzyXZDistancePoint2Point((int *)PTR_AT(self, 12),
                                                              (int *)&scratch.position,
                                                              &scratch.distance);
                }
            }
            if (accepted == 1) {
                if (PTR_AT(self, 32)[1408] && !(WORD_AT(PTR_AT(candidate, 20), 0) & (1u << 20)))
                    accepted = 2;
                if (accepted == 1) {
                    if (scratch.distance < (int16_t)normalDistance) {
                        nearest = index;
                        normalDistance = scratch.distance;
                    }
                    goto next;
                }
            }
            if (PTR_AT(self, 32)[1408]) {
                register int32_t limit __asm__("$2") = (int32_t)((uint32_t)fallbackDistance << 16);
                if (accepted) {
                    BIND(limit);
                    if (scratch.distance < (limit >> 16)) {
                        fallback = index;
                        fallbackDistance = scratch.distance;
                    }
                }
            }
        }
next:
        start = -1;
scan_next:
        index = npcGetActive(start, 5);
        arrayOffset = index * 4;
    } while (index >= 0);
select_result:
    if (fallback != -1 && nearest == -1)
        nearest = fallback;
    return nearest;
#undef BIND
#undef PTR_AT
#undef WORD_AT
#undef SHORT_AT
}
