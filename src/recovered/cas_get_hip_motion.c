/* CASGetHipMotion: ported from SF2 src/recovered/sf2_sweep_round2.c (CASGetHipMotion, SF2 0x80042AB0, 524 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from the SF2 twin and the existing SF3 linker label. */
#include "sf2/recovered.h"

/* SYPHON.MAP CASGetHipMotion: returns the hip-motion entry for a gobj's
 * current animation, lazily building the procedural fallback table when the
 * animation is the hip-motion source itself. */
uint8_t *CASGetHipMotion(int32_t index)
{
    extern uint8_t **sf_gobjs[] __asm__("gGobjArray");
    extern uint8_t D_8011F0EC;
    extern uint8_t D_8012C110[];
    extern int8_t sf_hip_rows[][4] __asm__("D_8012C110+4");
    uint8_t *gobj;
    uint8_t *ha;
    int32_t motion;
    uint8_t *hip;
    uint8_t *anim;
    uint8_t *display;
    int32_t i;
    int32_t angle;

    gobj = sf_gobjs[0][index];
    ha = (uint8_t *)EGSDisplayGetHAWithType(*(uint8_t **)(gobj + 8), 0x4000);
    if (ha == 0) {
        ha = (uint8_t *)EGSDisplayGetHAWithType(*(uint8_t **)(gobj + 8), 0);
        if (ha == 0) {
            return 0;
        }
    }
    motion = *(int32_t *)(ha + 0x14);
    hip = EGSDisplayHAGetHipMotionArray(ha);
    if (hip != 0) {
        display = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x10);
        if (*(int32_t *)(display + 0x28) & 0x02000000) {
            anim = *(uint8_t **)(display + 0x2C);
        } else {
            anim = *(uint8_t **)(*(uint8_t **)(display + 0x2C) + 0x188);
        }
        if (anim[0] == 0xEA) {
            anim += anim[1] + (anim[2] << 8);
        }
        if (*(uint8_t **)(ha + 0xC) == anim) {
            if (D_8011F0EC != 0) {
                for (i = 0; i < 14; i++) {
                    sf_hip_rows[i][0] = 0;
                    angle = ((i + 1) << 12) / 7;
                    sf_hip_rows[i][1] = 99 - rcos(angle) * 3 / 4096;
                    sf_hip_rows[i][2] = 24 - rcos(angle) / 1024;
                }
                D_8011F0EC = 0;
            }
            return D_8012C110 + motion * 4;
        }
        if (motion == 1 && *(int32_t *)(ha + 0x2C) == 0) {
            return hip + 4;
        }
        return hip + (motion * 4 - 4);
    }
    return 0;
}
