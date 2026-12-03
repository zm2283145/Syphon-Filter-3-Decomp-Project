#include "sf3/recovered.h"

/* gSystemTick is the SF2 prototype SYPHON.MAP counterpart name (absolute word here). */
extern uint32_t gSystemTickAbs[];

SfTextStringView *iGetString(uint32_t id);

uint32_t TextChangeStringDuration(uint32_t id, uint32_t duration)
{
    SfTextStringView *string = iGetString(id);
    uint32_t deadline;

    if (string == NULL) {
        return 0;
    }
    deadline = gSystemTickAbs[0] + duration;
    if (deadline >= string->deadline_08) {
        if (deadline < gSystemTickAbs[0]) {
            string->deadline_08 = (uint32_t)-1;
        } else {
            string->deadline_08 = deadline;
        }
        iMaybeTextUpdate();
    }
    return string->deadline_08;
}
