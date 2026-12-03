/* GetSortOrder: name by position from the SF2 prototype SYPHON.MAP (between NPCProcessLos and NPCLosCheck). Returns 0
 * during the first ticks of a level, otherwise the LOS sort order as a short. LOSGetSortOrder (0x8009AE2C, main-b's
 * section) is named by position from the SF2 map as well. */
#include <stdint.h>
extern uint32_t gExeTick[];
extern int LOSGetSortOrder(void);

int GetSortOrder(void)
{
    if (gExeTick[0] < 5)
        return 0;
    return (int16_t)LOSGetSortOrder();
}
