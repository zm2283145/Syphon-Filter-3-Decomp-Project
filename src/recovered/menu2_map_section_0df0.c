#include "sf3/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;
extern int32_t menu2CurrentMapSection(void);

int32_t Menu2MapSection_0DF0(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[1] < -400) {
        return 3;
    }
    return menu2CurrentMapSection();
}
