#include "sf3/recovered.h"

/* SF3 MAIN 0x8007DC4C (692 bytes). sf_func_8007DC4C (no attested name; other SF3 rows call this address under the
 * guess NPCGetMoveMode): twin of SF2 sf_func_8007B74C (opcode shape identical, 692 bytes), ported unchanged from SF2
 * claude/sf2-match-main 6418a5a (src/recovered/sf2_claude_main_r22.c); SF3 symbol addresses only. NPC cover/stance
 * decision (descriptive guess): returns and stores in the target record (+0x35) 6 (release kneel when the player is
 * dead and the NPC is close and free), 7 or 8 from the NPC brain flags (+0x00 copy, +0x04, +0x0C state bits 0x30), the
 * path-zone nibble of its node and of the target's node (pathInfo 12-byte records, flags +6 bits 8..11), the distance
 * (+0x0E) against 192/640/800, the courage byte (+0x13), the grenade-landed check and npcIsPosInThisDirection; calls
 * npcRequestKneelRelease on the release paths. Fresh C */
int32_t sf_func_8007DC4C(uint8_t *npc)
{
    typedef struct SfKneelB {
        uint32_t flags;
        uint32_t flags2;
        uint8_t *target;
        uint16_t state;
        int16_t dist;
        uint8_t pad10[2];
        uint8_t node;
        uint8_t courage;
    } SfKneelB;
    typedef struct { uint32_t flags, flags2; } SfKneelFlags;
    typedef struct { uint8_t pad[6]; uint16_t flags; uint8_t pad8[4]; } SfKneelPath;
    extern SfKneelPath *pathInfo;
    extern uint8_t *gPlayerInfo;
    extern uint8_t npcGrenadeLandedCheck;
    extern int32_t npcPos[];
    extern int32_t pcPos[];
    extern void npcRequestKneelRelease(uint8_t *npc);
    SfKneelB *b;
    uint8_t *t;
    SfKneelFlags fl;
    int32_t r;
    uint32_t zone;

    b = *(SfKneelB **)(npc + 0x1c);
    t = b->target;
    fl = *(SfKneelFlags *)b;
    r = -1;
    zone = (pathInfo[b->node].flags & 0xF00) >> 8;
    if (*(int16_t *)(*(uint8_t **)(gPlayerInfo + 0x18) + 8) <= 0 && !(b->flags2 & 0x10000) && b->dist < 640) {
        r = 6;
        npcRequestKneelRelease(npc);
    } else if (fl.flags & 0x40000000) {
        r = 7;
    } else if ((int32_t)fl.flags < 0) {
        r = 8;
    } else if (zone == (pathInfo[t[60]].flags & 0xF00) >> 8) {
        if (!(*(uint32_t *)&b->state & 0x30)) {
            if (zone == 3)
                r = 8;
        } else if (zone == 2) {
            npcRequestKneelRelease(npc);
            r = 7;
        }
    }
    if (r < 0) {
        if (fl.flags & 0x20000000) {
            if (!(fl.flags & 0x200) && (npcIsPosInThisDirection(npcPos, (int32_t *)(t + 16), pcPos) > 0 || b->dist < 192))
                r = 6;
            else if (b->dist < 192)
                r = 7;
            else
                r = 8;
        } else if (!(*(uint32_t *)&b->state & 0x30)) {
            r = 7;
        } else if ((fl.flags & 0x1000) && **(int16_t **)(npc + 0x14) >= 0) {
            r = 7;
        } else if (fl.flags & 1) {
            r = 8;
        } else if ((fl.flags & 0x800000) && (*(uint32_t *)&b->state & 0x30)) {
            r = 8;
        } else if (b->dist < 800 && (fl.flags & 0x800) && b->courage >= 80 && (*(uint16_t *)(npc + 2) & 1) && !npcGrenadeLandedCheck) {
            r = 7;
        } else {
            r = 8;
        }
    }
    t[53] = r;
    return r;
}
