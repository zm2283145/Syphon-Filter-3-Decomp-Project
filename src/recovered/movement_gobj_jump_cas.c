#include "sf3/recovered.h"

/* MovementGobjJumpCAS: SF2 SYPHON.MAP name by position and size (SF2 0x80068FDC, 500 bytes in both). Jump request for a
 * gobj with an edge-grab record (movement +344): clears edge tests 4, 21 and 6, picks the jump action from the movement
 * flags (+340: 26 up, 27 over, 25 grab - full pairs first, then single bits) and re-arms the matching edge test; a grab
 * also stores the target point (gobj position with y clamped between the edge heights +262/+266) at record +244, then
 * CASRequestAction runs the action. */
typedef struct { int32_t vx, vy, vz, pad; } SfJcVec;

void MovementGobjJumpCAS(int16_t id)
{
    extern void FriendlyGobjEdgeProcess_j(uint8_t *gobj, int32_t edge, int32_t on) __asm__("FriendlyGobjEdgeProcess");
    extern void CASRequestAction_j(int16_t id, uint32_t action) __asm__("CASRequestAction");
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint32_t action = 0;
    uint32_t f;
    SfJcVec v;

    if (gobj == 0 || *(uint8_t **)(gobj + 12) == 0 || *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) == 0)
        return;
    FriendlyGobjEdgeProcess_j(gobj, 4, 0);
    FriendlyGobjEdgeProcess_j(gobj, 21, 0);
    FriendlyGobjEdgeProcess_j(gobj, 6, 0);
    f = *(uint32_t *)(*(uint8_t **)(gobj + 12) + 340);
    if ((f & 0x1800) == 0x1800)
        action = 26;
    else if ((f & 0xC00000) == 0xC00000)
        action = 27;
    else if ((f & 0x18000) == 0x18000)
        action = 25;
    else if (f & 0x10)
        action = 26;
    else if (f & 0x200000)
        action = 27;
    else if (f & 0x40)
        action = 25;
    switch (action) {
    case 26:
        FriendlyGobjEdgeProcess_j(gobj, 4, 1);
        break;
    case 27:
        FriendlyGobjEdgeProcess_j(gobj, 21, 1);
        break;
    case 25:
        FriendlyGobjEdgeProcess_j(gobj, 6, 1);
        {
            uint8_t *mi = *(uint8_t **)(gobj + 12);
            int32_t lo = *(int16_t *)(mi + 262);
            int32_t hi = *(int16_t *)(mi + 266);
            int32_t top;
            v = *(SfJcVec *)mi;
            top = hi - 6;
            if (hi - 38 < lo)
                v.vy = lo;
            else
                v.vy = top;
        }
        *(SfJcVec *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 244) = v;
        break;
    }
    if (action != 0)
        CASRequestAction_j(*(int16_t *)(gobj + 2), action);
}
