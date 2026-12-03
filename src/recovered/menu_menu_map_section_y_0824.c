/* SF3 retail BIN/MENU.OVL +0x824. Name is a guess: map-section test on the player's
 * position word 1 (returns 2 below -3100, else 1). */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;

int32_t MenuMapSectionY_0824(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[1] < -3100) {
        return 2;
    }
    return 1;
}
