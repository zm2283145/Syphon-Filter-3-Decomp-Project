#include <stdint.h>

extern uint8_t *gPlayerInfo[];
extern uint8_t *gLevData2;
extern void LevelMissionFailed(int16_t objective, int32_t a, uint8_t secondary);
extern void DamageGOBJDestroy(uint8_t *target, uint8_t *source, int16_t cause);

static inline void failTimedObjective(int16_t objective)
{
    if ((uint8_t)objective != 0xff)
        LevelMissionFailed(objective, -1, 0);
}

void LevelTimerEndCallback(void)
{
    uint8_t *player = gPlayerInfo[0];
    uint8_t *healthState = *(uint8_t **)(player + 24);

    if (*(int16_t *)(healthState + 8) > 0) {
        failTimedObjective(gLevData2[45]);
        if (gLevData2[18])
            DamageGOBJDestroy(player, player, gLevData2[18]);
    }
}
