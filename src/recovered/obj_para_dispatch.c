/* Adapted from the MIT SF2 OBJ_PARA_0000 in bnr_obj_para.c.
 * This routine dispatches parachute messages and forwards the actor-specific kind to its own handler. */
#include "sf3/recovered.h"
#include "sf3/scratchpad.h"

void SF3ObjParaDispatch(uint8_t *msg)
{
    extern uint8_t gCameraArray[];
    extern void EGSDisplayAddAnim(uint8_t *list, int32_t id);
    extern void EGSDisplayDeleteAnim(uint8_t *list, int32_t id);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void LevelCreateGOBJ(int32_t id, int32_t value);
    extern void SF3ObjParaResetMotion(uint8_t *gobj);
    extern void SF3ObjParaResetDetail(uint8_t *gobj);
    extern void SF3ObjParaAdvanceOpening(uint8_t *gobj);
    extern void SF3ObjParaUpdate(uint8_t *gobj);
    extern void SF3ObjParaHandleActorMessage(uint8_t *msg);
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[value];
    int32_t type;
    uint8_t *q;

    if (gameObjectsInfo[value * 76 + 0x2A] != 0x6C) {
        type = *(uint16_t *)msg;
        if (type == 9) {
            SF_SCRATCHPAD_CALL1(SF3ObjParaUpdate, gobj);
            SysPostMessage(9, 4, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), 0, 0, 0, 0);
        } else if (type == 0xF) {
            SF3ObjParaAdvanceOpening(gobj);
        } else if (type == 5) {
            gobj[0x27] = (gobj[0x27] | 1) & ~2;
            EGSDisplayAddAnim(gCameraArray, *(int32_t *)(gobj + 8));
            SF3ObjParaResetDetail(gobj);
        } else if (type == 4) {
            gobj[0x27] = (gobj[0x27] | 2) & ~1;
            EGSDisplayDeleteAnim(gCameraArray, *(int32_t *)(gobj + 8));
        } else if (type == 0x10) {
            q = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x188);
            if (q)
                CASRequestAction(*(int16_t *)(q + 2), 0x73);
        } else if (type == 2) {
            gobj[0x26] = 0;
            LevelCreateGOBJ(*(int16_t *)(gobj + 2), 0);
            gobj[0x25] = 0xFF;
            gobj[0x27] |= 2;
            SF3ObjParaResetMotion(gobj);
        }
    } else {
        SF3ObjParaHandleActorMessage(msg);
    }
}
