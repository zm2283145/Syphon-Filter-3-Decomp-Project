#include "sf3/recovered.h"

/* iDamageDestroyedGobjChecks: name from the SF2 prototype SYPHON.MAP (neighbour after DamageShowFlakJacketMsg, same 288-byte size and references as SF2 0x80085258); posts the sneak-fail message, runs the destroyed callback, objective checks and death-parameter checks (whether a player caused it). */

/* Names from the SF2 prototype SYPHON.MAP (same references as SF2 iDamageDestroyedGobjChecks). */
extern int16_t gSneakFailObjID_far[];
extern uint8_t *gameObjectsInfo_far[];
extern void (*mDamageDestroyedCallback)(int32_t id, int32_t attacker);
extern uint8_t *gPlayerInfo[];
extern uint8_t gMultiPlayerFlag_far[];
extern void LevelCheckObjectives(uint8_t *gobj, uint32_t kind, int32_t destroyed);
extern void LevelCheckParametersForDeath(uint8_t *gobj, uint32_t kind, int32_t byPlayer);

void iDamageDestroyedGobjChecks(uint8_t *gobj, int16_t attacker)
{
    int32_t id = *(int16_t *)(gobj + 2);
    uint8_t kind = gameObjectsInfo_far[0][id * 76 + 0x2A];
    int32_t byPlayer;

    if (gSneakFailObjID_far[0] != -1)
        SysPostMessage(12, 5, attacker, gSneakFailObjID_far[0], id, 0, 0, 0);
    if (mDamageDestroyedCallback)
        mDamageDestroyedCallback(*(int16_t *)(gobj + 2), attacker);
    LevelCheckObjectives(gobj, kind, 1);
    if (attacker != *(int16_t *)(gPlayerInfo[0] + 2))
        byPlayer = gMultiPlayerFlag_far[0] && attacker == *(int16_t *)(gPlayerInfo[0x594 / 4] + 2);
    else
        byPlayer = 1;
    LevelCheckParametersForDeath(gobj, kind, byPlayer);
}