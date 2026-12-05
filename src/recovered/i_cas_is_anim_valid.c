#include "sf3/recovered.h"

/* iCASIsAnimValid: SF2 SYPHON.MAP name by position and size (SF2 0x80041040, 172 bytes in both, directly after
 * CASGetAnimSequence and before iCASIsActionValid). Decompiled for SF3 from retail bytes (bulk sweep near-miss
 * refinement). Rejects a request while the current sequence entry is of kind 2; otherwise looks up the request's anim
 * sequence and rejects it only when both of its mask bytes (+4, +5) intersect the gobj's CAS action bits. */
int iCASIsAnimValid(uint8_t *gobj, uint8_t *act, uint8_t *req, int32_t mode)
{
    extern uint8_t *CASGetAnimSequence_u(uint8_t *act, uint8_t anim, int32_t mode) __asm__("CASGetAnimSequence");
    int32_t *list = (int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 16) + 8);
    uint8_t *seq;

    if (list[0] != -1 && list[list[0] + 4] == 2)
        return 0;
    seq = CASGetAnimSequence_u(act, req[1], mode);
    if (seq != 0) {
        if (*(int32_t *)(*(uint8_t **)(gobj + 16) + 8) & seq[4]) {
            if (*(int32_t *)(*(uint8_t **)(gobj + 16) + 8) & seq[5])
                return 0;
        }
    }
    return 1;
}
