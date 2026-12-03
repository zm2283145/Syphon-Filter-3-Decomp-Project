#include "sf3/recovered.h"

/* gUseStringTable, gLockedStringTable, gExeTick, gNextTickAllowMsgLongText
 * and gDeviceDetonated are SF2 prototype SYPHON.MAP counterpart names; the
 * table layouts are authored. */
typedef struct SfUseStringTableView {
    int32_t count_00;
    int16_t object_04[25];
    int16_t key_36[25];
    int16_t action_68[25];
    uint32_t string_9c[25];
    uint32_t extra_100[25];
} SfUseStringTableView;

typedef struct SfLockedStringTableView {
    int32_t count_00;
    int16_t object_04[4];
    int16_t key_0c[4];
    uint32_t string_14[4];
} SfLockedStringTableView;

extern SfUseStringTableView gUseStringTable;
extern SfLockedStringTableView gLockedStringTable;
extern uint32_t gExeTickFar[];
extern uint32_t gNextTickAllowMsgLongText;
extern uint8_t gDeviceDetonated;

void UseSetLevSpecObjCallback(void *callback);

void PickupInitData(void)
{
    int32_t i;

    gUseStringTable.count_00 = 0;
    gNextTickAllowMsgLongText = gExeTickFar[0];
    for (i = 0; i < 25; i++) {
        gUseStringTable.object_04[i] = -1;
        gUseStringTable.key_36[i] = -1;
        gUseStringTable.action_68[i] = -1;
        gUseStringTable.string_9c[i] = 0;
        gUseStringTable.extra_100[i] = 0;
    }
    gLockedStringTable.count_00 = 0;
    for (i = 0; i < 4; i++) {
        gLockedStringTable.object_04[i] = 0;
        gLockedStringTable.key_0c[i] = 0;
        gLockedStringTable.string_14[i] = 0;
    }
    gDeviceDetonated = 0;
    UseSetLevSpecObjCallback(NULL);
}
