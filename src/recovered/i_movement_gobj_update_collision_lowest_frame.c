#include "sf3/recovered.h"

/* iMovementGobjUpdateCollisionLowestFrame: SF2 SYPHON.MAP name by position (SF2 0x800643E0, 612 bytes; SF3 624; called by
 * iMovementGobjUpdateExtendedBodyInfo for human gobjs). For a human (type 1/2) whose model has bone frames (+16 -> +40
 * flag 0x400000) it scans the 15 bone positions (y mirrored) for the lowest and - ignoring bones 1-4 and 7-10 - the
 * highest point and stores the gobj x/z with those heights (clamped to 16 bits) as the movement box (+264..+276);
 * otherwise both box points are the gobj position. Always returns 1. */
typedef struct { int32_t vx, vy, vz, pad; } SfLfVec;

int32_t iMovementGobjUpdateCollisionLowestFrame(uint8_t *gobj)
{
    extern int32_t EGSMath_ValueLimitMagnitude_l(int32_t v, int32_t lim) __asm__("EGSMath_ValueLimitMagnitude");
    uint8_t *anim;
    SfLfVec v;
    int32_t lo;
    int32_t hi;
    int32_t i;

    if ((gobj[38] == 1 || gobj[38] == 2)
        && (*(uint32_t *)(*(uint8_t **)((anim = *(uint8_t **)(gobj + 8)) + 16) + 40) & 0x400000)
        && *(uint8_t **)(gobj + 12) != 0
        && !(anim[8] & 0x10)
        && *(uint8_t ***)(anim + 24) != 0) {
        uint8_t *b = **(uint8_t ***)(anim + 24);

        v.vx = *(int32_t *)(b + 20);
        v.vy = *(int32_t *)(b + 24);
        v.vz = *(int32_t *)(b + 28);
        v.vy = -v.vy;
        lo = hi = v.vy;
        for (i = 1; i < 15; i++) {
            b = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 24))[i];
            v.vx = *(int32_t *)(b + 20);
            v.vy = *(int32_t *)(b + 24);
            v.vz = *(int32_t *)(b + 28);
            v.vy = -v.vy;
            if (v.vy < lo)
                lo = v.vy;
            else if (v.vy > hi && i != 8 && i != 2 && i != 9 && i != 3 && i != 7 && i != 1 && i != 10 && i != 4)
                hi = v.vy;
        }
        lo = EGSMath_ValueLimitMagnitude_l(lo, 32767);
        hi = EGSMath_ValueLimitMagnitude_l(hi, 32767);
        {
            uint8_t *m = *(uint8_t **)(gobj + 12);
            *(int16_t *)(m + 264) = *(int32_t *)m;
            *(int16_t *)(m + 266) = lo;
            *(int16_t *)(m + 268) = *(int32_t *)(m + 8);
        }
        {
            uint8_t *m = *(uint8_t **)(gobj + 12);
            *(int16_t *)(m + 272) = *(int32_t *)m;
            *(int16_t *)(m + 274) = hi;
            *(int16_t *)(m + 276) = *(int32_t *)(m + 8);
        }
    } else {
        v = **(SfLfVec **)(gobj + 12);
        {
            uint8_t *m = *(uint8_t **)(gobj + 12);
            *(int16_t *)(m + 264) = v.vx;
            *(int16_t *)(m + 266) = v.vy;
            *(int16_t *)(m + 268) = v.vz;
        }
        {
            uint8_t *m = *(uint8_t **)(gobj + 12);
            *(int16_t *)(m + 272) = v.vx;
            *(int16_t *)(m + 274) = v.vy;
            *(int16_t *)(m + 276) = v.vz;
        }
    }
    return 1;
}
