/* SF3 retail BIN/MENU.OVL +0x8E0. Name is a guess: map-floor test on the player's position word 1. */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;

int32_t MenuMapSection_08E0(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[1] < -150) {
        return 1;
    }
    if ((int32_t)position.word[1] < 530) {
        return 2;
    }
    if ((int32_t)position.word[1] < 1100) {
        return 3;
    }
    return 4;
}
