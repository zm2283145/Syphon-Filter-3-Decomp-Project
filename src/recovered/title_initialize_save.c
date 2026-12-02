#include "sf3/recovered.h"

extern int32_t titleModeWord;
extern void titleContinueSaveInitialization(void);

void iInitializeSave(void)
{
    titleModeWord = 1;
    titleContinueSaveInitialization();
}
