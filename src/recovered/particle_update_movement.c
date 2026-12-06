#include "sf3/recovered.h"

/* SF3 MAIN 0x80077250 (844 bytes). ParticleUpdateMovement: SF2 prototype SYPHON.MAP name (0x80071B2C, unique best
 * opcode-shape twin, ratio 1.000). Own SF3 reconstruction from the retail code. Returns 1 at once while the second-
 * player view updates (player2UpdateFlag); otherwise counts the particle life (+0x26) down unless flag 0x100, returns
 * 0 when it reaches zero, fades the colour by the group step (+4) below the fade life (+0x2A), drags the particle with
 * the owner gobj's frame velocity (flags 0x60000, >> 12 or 13), integrates the velocity (y / 4096), adds the wind
 * (D_80136920/D_80136928 >> 5) under flag 0x8000, applies gravity (+0x24) and spin, damps x/z under flag 0x10, and
 * below the floor (+0x26 of the group) either dies (flag 0x100, ParticleShatter under 0x80), bounces with random
 * spread (flag 0x40, vy > 32) or stops on the floor. The bounce uses abs() (__builtin_abs), which keeps retail's call
 * order. */
int32_t ParticleUpdateMovement(uint8_t *group, uint8_t *p)
{
    extern uint8_t player2UpdateFlag;
    extern int32_t D_80136920;
    extern int32_t D_80136928;
    extern void ParticleShatter(uint8_t *group, uint8_t *p);
    int32_t alive = 1;
    uint32_t flags = *(uint32_t *)(group + 8);
    int32_t life;
    int32_t shift;
    uint8_t *obj;
    int32_t r, half, quarter, v;
    uint32_t c;

    if (player2UpdateFlag)
        return 1;
    if (!(flags & 0x100))
        (*(int16_t *)(p + 0x26))--;
    life = *(int16_t *)(p + 0x26);
    if (life == 0) {
        alive = 0;
    } else {
        if (life < group[0x2A]) {
            c = *(uint32_t *)(p + 0x20);
            *(uint32_t *)(p + 0x20) = (c & 0xFF000000) | (((c & 0xFFFFFF) - *(int32_t *)(group + 4)) & 0xFFFFFF);
        }
        if (*(uint32_t *)(group + 8) & 0x60000) {
            shift = 13;
            if (*(uint32_t *)(group + 8) & 0x40000)
                shift = 12;
            obj = *(uint8_t **)(gGobjArray[*(int16_t *)(group + 0x1E)] + 0xC);
            *(int32_t *)(p + 0) += *(int32_t *)(obj + 0x10) >> shift;
            *(int32_t *)(p + 4) += *(int32_t *)(obj + 0x14) >> shift;
            *(int32_t *)(p + 8) += *(int32_t *)(obj + 0x18) >> shift;
        }
        *(int32_t *)(p + 4) += *(int32_t *)(p + 0x14) / 4096;
        *(int32_t *)(p + 0) += *(int32_t *)(p + 0x10);
        *(int32_t *)(p + 8) += *(int32_t *)(p + 0x18);
        if (*(uint32_t *)(group + 8) & 0x8000) {
            *(int32_t *)(p + 0) += D_80136920 >> 5;
            *(int32_t *)(p + 8) += D_80136928 >> 5;
        }
        *(int32_t *)(p + 0x14) += *(int16_t *)(group + 0x24);
        *(int16_t *)(p + 0x24) += *(int8_t *)(p + 0x28);
        if (flags & 0x10) {
            *(int32_t *)(p + 0x10) -= (*(int32_t *)(p + 0x10) + 1) >> 4;
            *(int32_t *)(p + 0x18) -= (*(int32_t *)(p + 0x18) + 1) >> 4;
        }
        if (flags & 0x20)
            return alive;
        if (*(int32_t *)(p + 4) < *(int16_t *)(group + 0x26)) {
            if (flags & 0x100) {
                alive = 0;
                if (flags & 0x80)
                    ParticleShatter(group, p);
            } else if ((flags & 0x40) && *(int32_t *)(p + 0x14) > 32) {
                r = *(int16_t *)(p + 0x26);
                *(int32_t *)(p + 0x10) = (*(int32_t *)(p + 0x10) >> 1) + (rand() & r) - (r >> 1);
                *(int32_t *)(p + 0x18) = (*(int32_t *)(p + 0x18) >> 1) + (rand() & r) - (r >> 1);
                *(int32_t *)(p + 0x14) = __builtin_abs(*(int32_t *)(p + 0x14) >> ((rand() & 1) + 1)) + (rand() & (r >> 1)) - (r >> 2);
                *(int32_t *)(p + 4) = *(int16_t *)(group + 0x26);
            } else {
                *(int32_t *)(p + 4) = *(int16_t *)(group + 0x26);
                *(int32_t *)(p + 0x10) = 0;
                *(int32_t *)(p + 0x14) = 0;
                *(int32_t *)(p + 0x18) = 0;
            }
        }
    }
    return alive;
}
