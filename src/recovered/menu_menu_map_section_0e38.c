/* SF3 retail BIN/MENU.OVL +0xE38. Name is a guess: map-section test (3 below Y -400,
 * otherwise the section from MENU+0x4E8). */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;
extern int32_t MenuMapSection_04E8(void);

int32_t MenuMapSection_0E38(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[1] < -400) {
        return 3;
    }
    return MenuMapSection_04E8();
}
