#include "sf3/recovered.h"

/* SF3 merges the SF2 ssObjective* / ssParameter* script commands into
 * operation switches. Operation 2 calls LevelMissionFailed at 0x8002E528
 * with the secondary flag set only for the objective variant. gObjectives and LevelObjectiveAdd are SF2
 * prototype SYPHON.MAP counterpart names. */
typedef struct SfObjectiveWords {
    uint32_t word_00;
    uint32_t completed_04;
    uint32_t failed_08;
    uint32_t enabled_0c;
    uint32_t word_10;
    uint32_t word_14;
    uint32_t word_18;
    uint32_t parameter_failed_1c;
    uint32_t parameters_20;
} SfObjectiveWords;

extern SfObjectiveWords *gObjectives;

void LevelObjectiveAdd(int16_t objective, int32_t message);
void LevelMissionFailed(int16_t objective, int32_t message, uint8_t secondary);
void LevelObjectiveFail(int16_t objective);
void ssObjectiveOp(uint16_t operation, int32_t objective)
{
    if (operation == 0) {
        LevelObjectiveAdd(objective, -1);
    } else if (operation == 1) {
        if (gObjectives != NULL) {
            uint32_t mask = ~(1u << objective);

            gObjectives->enabled_0c &= mask;
            gObjectives->word_10 &= mask;
            gObjectives->word_14 &= mask;
        }
    } else if (operation == 2) {
        LevelMissionFailed(objective, -1, 1);
    } else if (operation == 3) {
        if (gObjectives != NULL) {
            gObjectives->failed_08 |= 1u << objective;
        }
    } else if (operation == 4) {
        LevelObjectiveFail(objective);
    }
}
