#include "sf3/recovered.h"

extern uint32_t menuSelectedWord;
extern uint32_t menuSavedWord;
extern void menuApplyOption(int32_t option, int32_t extra);
extern void menuBeginMode(int32_t mode, int32_t count);

void MenuStoreAndBeginMode(void)
{
    menuSavedWord = menuSelectedWord;
    menuApplyOption(0, 0);
    menuBeginMode(4, 10);
}
