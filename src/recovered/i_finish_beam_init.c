/* iFinishBeamInit: ported from SF2 src/recovered/overlay_init_sweep.c (iFinishBeamInit, SF2 0x8015EF1C, 872 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from the SF2 INIT twin. */
#include "sf2/recovered.h"

/* INIT.OVL 0x66A4, after iObjectBeamAttachFlashlightVehicle, as iFinishBeamInit
 * follows it in the January 17 prototype map. Links a beam to its flashlight
 * vehicle and copies the vehicle frame onto the beam and its partner. */
void iFinishBeamInit(uint8_t *arg0) {
    struct BeamGobjHdr_ { uint8_t b0; uint8_t b1; int16_t id; };
#define INFO(i) (gameObjectsInfo + (i) * 0x4C)
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress dst, SfAddress src);
    extern void iObjectBeamAttachFlashlightVehicle(uint8_t *, uint8_t *);
    extern int32_t ObjectMatchTwoToRefID(int32_t, int32_t, int32_t *, int32_t *, int32_t);
    extern uint8_t *ObjectMatchToRefID(int32_t, int32_t);
    uint8_t *s0;
    uint8_t *s2;
    uint8_t *s1p;
    uint8_t *m;
    int32_t idx;
    int32_t s1;
    int16_t id;
    uint8_t s4;
    int32_t sp18;
    int32_t sp1C;

    id = *(int16_t *)(arg0 + 2);
    idx = *(int32_t *)(INFO(id) + 0x30);
    if (idx != -1) {
        s0 = (uint8_t *)gGobjArray[idx];
        *(int16_t *)(INFO(idx) + 0x48) = id;
        if (s0[0x26] == 14) {
            if (*(int16_t *)(INFO(*(int16_t *)(arg0 + 2)) + 0x48) != -1) {
                return;
            }
            s1 = *(int32_t *)(INFO(*(int16_t *)(s0 + 2)) + 0x30);
            if (s1 == -1) {
                return;
            }
            s2 = (uint8_t *)gGobjArray[s1];
            s4 = s2[0x26];
            if (s4 != 7) {
                return;
            }
            GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(int32_t *)(arg0 + 8) + 0xC), (SfAddress)(*(int32_t *)(*(uint8_t **)(s2 + 8) + 0xC)));
            if (s2[1] & 0x80) {
                iObjectBeamAttachFlashlightVehicle(arg0, s2);
                {
                int32_t val = **(int32_t **)(INFO(*(int16_t *)(arg0 + 2)) + 0x24);
                *(int32_t *)(INFO(*(int16_t *)(s2 + 2)) + 0x30) = val;
                }
            }
            sp18 = *(int16_t *)(s0 + 2);
            if (ObjectMatchTwoToRefID(s1, *(uint8_t *)(INFO(((struct BeamGobjHdr_ *)s0)->id) + 0x2A), &sp18, &sp1C, 0) & 0xFF) {
                s1p = (uint8_t *)gGobjArray[sp1C];
                m = ObjectMatchToRefID(*(int16_t *)(s1p + 2), 9);
                if (*(int16_t *)(m + 2) != *(int16_t *)(s1p + 2)) {
                    *(int16_t *)(INFO(*(int16_t *)(arg0 + 2)) + 0x48) = *(int16_t *)(m + 2);
                    *(int16_t *)(INFO(*(int16_t *)(m + 2)) + 0x48) = *(int16_t *)(arg0 + 2);
                    *(int16_t *)(INFO(*(int16_t *)(s1p + 2)) + 0x48) = *(int16_t *)(m + 2);
                    if (s2[0x26] == s4) {
                        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(int32_t *)(m + 8) + 0xC), (SfAddress)(*(int32_t *)(*(uint8_t **)(s2 + 8) + 0xC)));
                        if (s2[1] & 0x80) {
                            {
                            int32_t val = *(int32_t *)(INFO(*(int16_t *)(arg0 + 2)) + 0x24);
                            *(int32_t *)(INFO(*(int16_t *)(m + 2)) + 0x24) = val;
                            }
                            m[0] |= 2;
                        }
                    }
                }
            }
        } else if (s0[0x26] == 11) {
            GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress)(*(int32_t *)(arg0 + 8) + 0xC), (SfAddress)(*(int32_t *)(*(uint8_t **)(s0 + 8) + 0xC)));
        }
    }
#undef INFO
}
