#include "sf3/recovered.h"

extern int32_t titleModeWord;
extern int32_t titleLevelStartState;
extern int32_t titleSelectedLevel;
extern void titleBeginLevel(int32_t level);
extern void titleFinishLevelSelection(int32_t mode);

void iExecuteLevel(void)
{
    titleLevelStartState = 0;
    titleSelectedLevel = titleModeWord;
    titleBeginLevel(11);
    titleFinishLevelSelection(0);
}
