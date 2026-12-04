#include "sf3/recovered.h"

/* NPCScreamPlay (GUESS name - SF3-only routine placed after NPCShortScream, no SYPHON.MAP counterpart). Plays the
 * scream queued by NPCShortScream for NPC 'id' (never for a player): picks one of two XA clips at random, from the row
 * chosen by the pitch NPCShortScream stored in bits 23-24 of the NPC's anim word (+36; 1 = pitch 0, 3 = pitch 2), or
 * row 1 when the NPC's state bit 30 is set; plays it through SysPlayXA (SYPHON.MAP name by position) and clears the
 * queued pitch. sf_npc_scream_xa_80121EAC is a guess name. */
extern int16_t sf_npc_scream_xa_80121EAC[3][2];
extern uint8_t *gPlayer1Gobj __asm__("gPlayerInfo");
extern uint8_t *gPlayer2Gobj __asm__("sf_gPlayer2Info");
extern void SysPlayXA(int32_t xa, uint8_t *gobj, int32_t a, int32_t b, int32_t volume);
extern int rand(void);

void NPCScreamPlay(int32_t id)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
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
    uint8_t *gobj;
    int32_t pick;
    int32_t pitch;

    if (id == *(int16_t *)(gPlayer1Gobj + 2))
        return;
    if (gMultiPlayerFlag && id == *(int16_t *)(gPlayer2Gobj + 2))
        return;
    pick = (id + (rand() & 2)) % 2;
    gobj = (uint8_t *)(uintptr_t)gGobjArray[id];
    pitch = ((*(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) >> 23) & 3) - 1;
    if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 30))
        SysPlayXA(sf_npc_scream_xa_80121EAC[1][pick], gobj, 1, 0, 80);
    else if (pitch == 0)
        SysPlayXA(sf_npc_scream_xa_80121EAC[0][pick], gobj, 1, 0, 80);
    else if (pitch == 2)
        SysPlayXA(sf_npc_scream_xa_80121EAC[2][pick], gobj, 1, 0, 80);
    *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) &= ~0x1800000;
#undef BIT_ARRAY_TEST
}