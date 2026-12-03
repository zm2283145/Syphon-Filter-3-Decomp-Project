#include "sf3/recovered.h"

/* gCameraID and gOtbl are SF2 prototype SYPHON.MAP names; ordering-table
 * entries are 20 bytes, two per camera (authored view). */
typedef struct SfOrderingTable20 {
    uint32_t head;
    uint32_t unknown_04[4];
} SfOrderingTable20;

extern uint16_t gCameraID;
extern SfOrderingTable20 gOtbl[];

void EGSDisplayResetOTs(void)
{
    int32_t unused[1];
    int32_t i;
    for (i = 0; i < gCameraID * 2; i++)
        gOtbl[i].head = 0;
}