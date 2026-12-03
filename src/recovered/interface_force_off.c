#include "sf3/recovered.h"

/* InterfaceForceOff: SF2 port (SF2 main-a source) adapted to SF3: SF3 first clears the script
 * menu selection state and resets two highlight slots, has 13 timers and uses mode 12.
 * Names other than InterfaceForceOff / ssScriptSelectedItem / gInterface are guesses. */
extern int16_t ssScriptSelectedItem;
extern uint8_t ssScriptSelectedItemShown;   /* guess (gp byte after ssScriptSelectedItem) */
extern int16_t gInterfaceHighlightSlot[];   /* guess (two shorts, lui-addressed) */

void InterfaceForceOff(uint32_t first, uint32_t second)
{
    extern uint32_t gInterface[];
    extern void InterfaceAnimate(uint32_t);
    int *timers = (int *)(first + 36);
    int i;
    ssScriptSelectedItem = 0;
    ssScriptSelectedItemShown = 0;
    gInterfaceHighlightSlot[0] = -1;
    gInterfaceHighlightSlot[1] = -1;
    if (!first) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i])
                InterfaceForceOff(gInterface[i], second);
        }
        return;
    }
    for (i = 0; i < 13; i++, timers++) {
        if (*timers > 0)
            *timers = 1;
    }
    InterfaceSetMode(first, 0);
    InterfaceAnimate(first);
    InterfaceAnimate(first);
    if (second) {
        InterfaceSetMode(first, 12);
        InterfaceAnimate(first);
        *(int *)(first + 84) = 11;
        InterfaceAnimate(first);
    }
}
