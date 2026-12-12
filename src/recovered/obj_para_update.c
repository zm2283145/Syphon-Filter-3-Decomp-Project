/* Adapted from the MIT SF2 OBJ_PARA_0450 in bnr_obj_para.c.
 * This routine advances the chute, applies drift when empty and activates physics for a player rider. */
#include "sf3/recovered.h"

void SF3ObjParaUpdate(uint8_t *chute)
{
    extern const SfOffset4 paraDrift;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void MovementAddGobj(uint8_t *gobj);
    extern uint8_t SF3ObjParaCheckVisibility(uint8_t *rider);
    extern void SF3ObjParaUpdatePhysics(uint8_t *chute, uint8_t *rider);
    int32_t flags;
    uint8_t *rider;
    SfOffset4 drift;
    flags = chute[1];
    rider = *(uint8_t **)(*(uint8_t **)(chute + 0xC) + 0x188);
    if (flags & 0x80) {
        if (SF3ObjParaCheckVisibility(rider))
            CASRequestAction(*(int16_t *)(rider + 2), 0x73);
        if (rider == 0) {
            drift = paraDrift;
            *(int32_t *)(*(uint8_t **)(chute + 0xC) + 0x70) += drift.word[0];
            *(int32_t *)(*(uint8_t **)(chute + 0xC) + 0x74) += drift.word[1];
            *(int32_t *)(*(uint8_t **)(chute + 0xC) + 0x78) += drift.word[2];
        }
        SF3ObjParaUpdatePhysics(chute, rider);
    } else if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(chute + 2) * 76 + 0x4A) == 0
               && rider != 0 && (rider == gPlayerInfo || rider == sf_gPlayer2Info)) {
        chute[1] = flags | 0x80;
        MovementAddGobj(chute);
    }
}
