#include "sf3/recovered.h"

/* gObjectives is the SF2 prototype SYPHON.MAP name of the counterpart global.
 * Field names are authored guesses. */
typedef struct SfObjectiveState {
    uint32_t word_00;
    uint32_t complete_04;
    uint32_t word_08;
    uint32_t enabled_0c;
} SfObjectiveState;

extern SfObjectiveState *gObjectives;

/* Helper name is a guess; the retail code is consistent with an inline. */
static inline uint32_t iObjectiveIsIncomplete(SfObjectiveState *state, uint32_t mask)
{
    return (state->complete_04 & mask) == 0;
}

uint32_t ssObjectiveIsEnabled(uint32_t objective)
{
    SfObjectiveState *state = gObjectives;
    uint32_t result = 0;
    uint32_t mask;

    if (state != NULL && (state->enabled_0c & (mask = 1u << objective))) {
        result = iObjectiveIsIncomplete(state, mask);
    }
    return result;
}
