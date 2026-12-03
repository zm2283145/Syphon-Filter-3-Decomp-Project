/* SF3 retail BIN/MENU.OVL +0x754. Name is a guess: map-section test on the player's position words 0/1. */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;

int32_t MenuMapSection_0754(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[0] > 6000 && (int32_t)position.word[1] < 1600) {
        return 2;
    }
    return 1;
}

