#include "sf3/recovered.h"

/* ParachuteCAS: name from the SF2 original MAP (ParachuteCAS, 96 bytes, directly before
 * PlayerClearNoFallFlag; not C-matched in SF2). Decompiled for SF3 from retail bytes.
 * Forwards the parachute open/close CAS actions (0x72/0x73) to the parachute system
 * object as messages 0x10/0x11. */

extern int32_t gParachuteSystemGobjID;

void ParachuteCAS(int16_t id, int32_t action)
{
    if (action == 0x72)
        SysPostMessage(0x10, 5, id, gParachuteSystemGobjID, 0, 0, 0, 0);
    else if (action == 0x73)
        SysPostMessage(0x11, 5, id, gParachuteSystemGobjID, 0, 0, 0, 0);
}
