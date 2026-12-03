/* SF3 retail BIN/MENU.OVL +0xBEC. Name is a guess: map-section test on the player's
 * position word 2 (returns 1 at or below -5000, else 2). */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;

int32_t MenuMapSectionZ_0BEC(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[2] > -5000) {
        return 2;
    }
    return 1;
}

