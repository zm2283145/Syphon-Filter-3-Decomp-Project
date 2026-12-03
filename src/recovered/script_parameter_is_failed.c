#include "sf3/script.h"

/* gObjectives is the SF2 prototype SYPHON.MAP counterpart name; the word
 * names are authored guesses. */
typedef struct SfObjectiveWords {
    uint32_t word_00;
    uint32_t completed_04;
    uint32_t failed_08;
    uint32_t enabled_0c;
    uint32_t word_10[3];
    uint32_t parameter_failed_1c;
} SfObjectiveWords;

extern SfObjectiveWords *gObjectives;
uint8_t ssParameterIsFailed(uint32_t parameter)
{
    return gObjectives != NULL ? gObjectives->parameter_failed_1c & (1 << parameter) : 0;
}
