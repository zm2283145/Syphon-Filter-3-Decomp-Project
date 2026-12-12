/* Adapted from the MIT SF2 OBJ_PARA_21A0 in bnr_obj_para.c.
 * This routine handles parachute attachment, detachment and creation for object kind 108. */
#include "sf3/recovered.h"

void SF3ObjParaHandleActorMessage(uint8_t *msg)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t *gameObjectsModelInfo;
    extern int32_t sf3ObjParaMainWord8012243C;
    extern void SF3ObjParaClearMainWords(void);
    extern void SF3ObjParaAttachActor(uint8_t *g, int32_t f);
    extern void SF3ObjParaDetach(uint8_t *g);
    extern void SF3ObjParaTransform(uint8_t *g);
    extern void JoystickSetCamtrollerModeParachute(uint8_t *g, int32_t a, int32_t b);
    extern void iParachuteModifyPlayerCollisionRadius_Callback(uint8_t *actor);
    extern void LevelCreateGOBJ(int32_t id, int32_t a);
    int32_t type = *(uint16_t *)msg;
    uint8_t *g;
    if (type == 0x10) {
        g = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(msg + 4)];
        if (g == gPlayerInfo || g == sf_gPlayer2Info) {
            SF3ObjParaAttachActor(g, 0);
            JoystickSetCamtrollerModeParachute(g, 1, 0);
            EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)iParachuteModifyPlayerCollisionRadius_Callback, 1, (uint32_t)(uintptr_t)g);
        } else
            SF3ObjParaAttachActor(g, 1);
        SF3ObjParaTransform(g);
    } else if (type == 0x11) {
        g = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(msg + 4)];
        SF3ObjParaDetach(g);
        if (g == gPlayerInfo || g == sf_gPlayer2Info)
            JoystickSetCamtrollerModeParachute(g, 0, 0);
    } else if (type == 2) {
        int32_t id = *(int32_t *)(msg + 8);
        uint8_t *p = *(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + id * 76) * 20 + 4);
        sf3ObjParaMainWord8012243C = id;
        if (*p) {
            g = (uint8_t *)(uintptr_t)gGobjArray[id];
            g[0x26] = 0;
            LevelCreateGOBJ(*(int16_t *)(g + 2), 0);
            (*(uint8_t **)(g + 8))[8] |= 8;
            SF3ObjParaClearMainWords();
        }
    }
}
