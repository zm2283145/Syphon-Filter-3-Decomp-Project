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
void ssParameterOp(uint16_t operation, int32_t parameter)
{
    if (operation == 0) {
        if (gObjectives != NULL) {
            gObjectives->parameters_20 |= 1u << parameter;
        }
    } else if (operation == 1) {
        if (gObjectives != NULL) {
            gObjectives->parameters_20 &= ~(1u << parameter);
        }
    } else if (operation == 2) {
        LevelMissionFailed(parameter, -1, 0);
    }
}
