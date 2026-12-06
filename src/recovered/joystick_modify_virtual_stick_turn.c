#include "sf3/recovered.h"

/* SF3 MAIN 0x800529A0. Own SF3 C reconstruction (draft from claude/sf3-main-a, finished with one register hint).
 * iJoystickModifyVirtualStickTurn: SF2 prototype SYPHON.MAP name (shape ratio 1.000) (284 bytes in both games). While either stick
 * mode (+256/+260) is 0 or 2 and a turn vector is pending (+220), drops the turn when its angle is well inside the
 * dead band (|ratan2| between the limit 227/284 and 2048 - limit); otherwise, when the stick shares the turn's id,
 * re-normalises the stick vector (+160) and releases it, then clears the pending turn. Field names are guesses. */
void iJoystickModifyVirtualStickTurn(uint8_t *joy)
{
    extern int ratan2(int y, int x);
    int32_t *turn = (int32_t *)(joy + 220);
    /* Register hint (SF1-derived technique): retail keeps the stick vector in s1. */
    register int32_t *stick __asm__("$17") = (int32_t *)(joy + 160);
    int32_t mode = *(int32_t *)(joy + 256);
    int32_t lim;
    int32_t a;

    if (mode == 0 || mode == 2 || (mode = *(int32_t *)(joy + 260)) == 0 || mode == 2) {
        if (turn[0] == 0)
            return;
        lim = 284;
        if (*(int32_t *)(joy + 472) == 0)
            lim = 227;
        a = __builtin_abs(ratan2(turn[0], turn[2]));
        if (a > lim && a < 2048 - lim)
            return;
        if (stick[9] == turn[9]) {
            stick[0] = 0;
            GTEMath_VectorNormal((uint32_t *)stick, (uint32_t *)(stick + 4));
            stick[8] = stick[2];
            stick[9] = -1;
        }
        turn[0] = 0;
        turn[1] = 0;
        turn[2] = 0;
        turn[4] = 0;
        turn[5] = 0;
        turn[6] = 0;
        turn[8] = 0;
        turn[9] = -1;
        turn[10] = -1;
    }
}