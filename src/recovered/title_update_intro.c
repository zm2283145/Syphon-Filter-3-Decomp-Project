#include "sf3/recovered.h"

extern uint8_t movieOpenFlag;
extern void titleExecuteIntro(void);

void iUpdateIntro(void)
{
    if (movieOpenFlag == 0)
        titleExecuteIntro();
}
