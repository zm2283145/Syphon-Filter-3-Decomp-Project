#include "sf3/recovered.h"

extern uint8_t movieOpenFlag;
extern void titlePopMode(void);

void iUpdateDemo(void)
{
    if (movieOpenFlag == 0)
        titlePopMode();
}
