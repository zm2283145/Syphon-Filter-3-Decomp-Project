/* SF3 retail BIN/MENU.OVL +0x5B0. Name is a guess: map-section test on the player's
 * position (returns 1, 2 or 3). */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;

int32_t MenuMapSection_05B0(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[1] < -1439) {
        if ((int32_t)position.word[0] < -1300 || (int32_t)position.word[1] < -2300) {
            return 1;
        }
        return 2;
    }
    return 3;
}
