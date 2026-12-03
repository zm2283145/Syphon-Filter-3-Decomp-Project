/* SF3 retail BIN/MENU.OVL +0xD08. Name is a guess: map-section test on the player's position words 1/0. */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;

int32_t MenuMapSection_0D08(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[1] < -300 && (int32_t)position.word[0] > -1000) {
        return 2;
    }
    return 1;
}

