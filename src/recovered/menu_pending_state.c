#include "sf3/recovered.h"

/* The original symbol names and data owners remain unverified. */
extern uint32_t menuActive;
extern uint32_t menuPendingState;

void MenuSetPendingStateIfActive(void)
{
    if (menuActive)
        menuPendingState = 10;
}
