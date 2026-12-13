#include "sf3/recovered.h"

/* SF3 MAIN 0x8006CC54 (860 bytes). iMovementGobjUpdateCASBeforeDisplay: SF2 prototype SYPHON.MAP name. Before
 * display, for a gobj in state 1..2: a player (gPlayerInfo or gPlayer2Info) hanging on an edge (bit-array flag 12 or
 * type 4, plus flag 1) copies the negated edge normal (+0x20..+0x28 of EdgeGobjGetUpdatedGrabEdge) into its
 * control-and-steer block (+0x158 of the +0xC view, offsets +0x18..+0x20); then turns the gobj, runs 0x8006D884,
 * keeps the block's bit 3 in step with flag 12 (cleared on the +0x154 bit 1 or a kind-1 target record), clears bit 5
 * (when bit 4 is clear) on +0x154 bit 1 or type 8, and outside multiplayer calls 0x800B2534 when bit 1 is set (and
 * the gobj is a player or bit 3 is clear). Fresh C from the disassembly; BIT_TEST is the bit-array macro of
 * friendly_gobj_get_reference_y.c. Retail reserves an otherwise unreferenced 72-byte area in the frame
 * (sp+0x10..0x57); an unused local array reproduces it, as in level_objectives_are_complete.c. Field names are
 * guesses. Whole function rebuilds byte-exact. */

extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Info;
extern uint8_t gMultiPlayerFlag;
extern int32_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *gobj);
extern void iMovementGobjTurn(uint8_t *gobj);
extern void sfCasHelperD884(uint8_t *gobj) __asm__("sf_func_8006D884");
extern void sfCasHelperB2534(uint8_t *gobj) __asm__("sf_func_800B2534");

void iMovementGobjUpdateCASBeforeDisplay(uint8_t *gobj, uint8_t *other)
{
    #define BIT_TEST(ptr, idx) ({ \
            uint32_t *bits_ = (uint32_t *)(ptr); \
            int32_t index_ = (idx); \
            int32_t word_; \
            uint32_t mask_; \
            uint32_t tag_ = (uint32_t)bits_ & 3; \
            if (tag_) { \
                index_ += tag_ << 3; \
                bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
            } \
            word_ = index_ >> 5; \
            mask_ = 1 << (index_ & 0x1f); \
            (bits_[word_] & mask_) != 0; \
        })
    uint8_t *cas = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158);
    uint8_t isPlayer;
    uint8_t *st;
    int32_t *edge;
    uint32_t flags;
    int32_t unused[18];

    isPlayer = gobj == gPlayerInfo ? 1 : gobj == gPlayer2Info;
    if (gobj[0x26] != 1 && gobj[0x26] != 2)
        return;
    if (isPlayer) {
        st = *(uint8_t **)(gobj + 0x10);
        if ((BIT_TEST(st, 12) || st[0xC] == 4) && BIT_TEST(st, 1) && gobj && *(uint8_t **)(gobj + 0xC) &&
            *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) && (BIT_TEST(st, 12) || st[0xC] == 4)) {
            edge = EdgeGobjGetUpdatedGrabEdge(gobj);
            *(int32_t *)(cas + 0x18) = -edge[8];
            *(int32_t *)(cas + 0x1C) = -edge[9];
            *(int32_t *)(cas + 0x20) = -edge[10];
        }
    }
    iMovementGobjTurn(gobj);
    sfCasHelperD884(gobj);
    if (BIT_TEST(*(uint8_t **)(gobj + 0x10), 12)) {
        if (!(*(uint32_t *)(cas + 0x40) & 8))
            *(uint32_t *)(cas + 0x40) |= 8;
    } else if (*(uint32_t *)(cas + 0x40) & 8) {
        if ((*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 2) ||
            (*(uint8_t **)(other + 0x160) && **(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160) == 1))
            *(uint32_t *)(cas + 0x40) &= ~8;
    }
    flags = *(uint32_t *)(cas + 0x40);
    if (flags & 0x20) if (!(flags & 0x10)) {
        if ((*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 2) || (*(uint8_t **)(gobj + 0x10))[0xC] == 8)
            *(uint32_t *)(cas + 0x40) = flags & ~0x20;
    }
    if (!gMultiPlayerFlag && (isPlayer || !(*(uint32_t *)(cas + 0x40) & 8)) && (*(uint32_t *)(cas + 0x40) & 2))
        sfCasHelperB2534(gobj);
}
