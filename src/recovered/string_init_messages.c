#include "sf3/recovered.h"

/* mStringSubObjectiveInfo is the SF2 prototype SYPHON.MAP counterpart name. */
typedef struct SfSubObjectiveInfoView {
    int32_t message_00;
    int32_t time_04;
} SfSubObjectiveInfoView;

extern SfSubObjectiveInfoView mStringSubObjectiveInfo[];

void StringInitMessages(void)
{
    int32_t i;

    for (i = 0; i < 2; i++) {
        mStringSubObjectiveInfo[i].message_00 = -1;
        mStringSubObjectiveInfo[i].time_04 = 0;
    }
}
