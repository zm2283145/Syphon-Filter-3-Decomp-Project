/* SF3 retail BIN/TITLE2.OVL +0x6688. Name is a guess: returns 1 when any of three stored
 * option bytes differs from the current option values. */
#include "sf2/recovered.h"

extern uint8_t title2Option_8012D739;
extern uint8_t title2Option_8012D73A;
extern uint8_t title2Option_8012D73B;
extern int32_t MenuCallee_8008F4F4(int32_t index);

int32_t Title2OptionsChanged_6688(void)
{
    int32_t changed = 0;
    if (title2Option_8012D739 != MenuCallee_8008F4F4(0)
            || title2Option_8012D73A != MenuCallee_8008F4F4(1)
            || title2Option_8012D73B != MenuCallee_8008F4F4(2)) {
        changed = 1;
    }
    return changed;
}
