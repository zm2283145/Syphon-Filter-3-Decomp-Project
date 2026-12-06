#include "sf3/recovered.h"

/* SF3 MAIN 0x8002D608 (544 bytes). GameSysMoveOther: SF2 prototype SYPHON.MAP name (0x8002C740, unique best opcode-
 * shape twin, ratio 0.966). Port of SF2 GameSysMoveOther (claude/sf2-match-main a425eb4,
 * src/recovered/sf2_claude_main_r9.c, SF2 0x8002CAB8, 508 bytes); SF3 adds one early return: a gobj whose flag byte
 * +0x27 has bit 0x80 set is only moved when its kind byte +0x26 is 2. Applies the gobj's pending move (movement info
 * +324) to its frame position and the position/velocity slots, then clears it. */
void GameSysMoveOther(uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } Vec;
    extern void EGSFrameUpdateHierarchy(void *frame);
    uint8_t *mi = *(uint8_t **)(gobj + 12);
    uint8_t *frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    Vec delta;
    Vec pos;
    Vec vel;

    if (mi == 0)
        return;
    if ((gobj[0x27] & 0x80) && gobj[0x26] != 2)
        return;
    delta = *(Vec *)(mi + 324);
    if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
        pos.vx = *(int32_t *)(frame + 20);
        pos.vy = *(int32_t *)(frame + 24);
        pos.vz = *(int32_t *)(frame + 28);
        pos.vy = -pos.vy;
        pos.vx += delta.vx;
        pos.vy += delta.vy;
        pos.vz += delta.vz;
        EGSFrameSetPosition((SfFrame *)frame, 0, (void *)&pos);
    }
    vel.vx = delta.vx << 12;
    vel.vy = delta.vy << 12;
    vel.vz = delta.vz << 12;
    if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
        *(Vec *)(mi + 0) = pos;
        *(Vec *)(mi + 64) = pos;
    }
    *(Vec *)(mi + 16) = vel;
    *(Vec *)(mi + 80) = vel;
    *(Vec *)(mi + 32) = vel;
    *(Vec *)(mi + 96) = vel;
    if (*(int32_t *)(frame + 32) != 0)
        EGSFrameUpdateHierarchy(frame);
    *(int32_t *)(mi + 324) = 0;
    *(int32_t *)(mi + 328) = 0;
    *(int32_t *)(mi + 332) = 0;
}
