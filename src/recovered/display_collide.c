#include "sf3/recovered.h"

extern uint32_t gCollideXZ;
extern uint16_t gCollideY;
extern uint32_t gFineCollideXZ;

void EGSDisplaySetCollideXZ(uint32_t collide, uint32_t fine)
{
    gCollideXZ = collide;
    gFineCollideXZ = fine;
}

void EGSDisplaySetCollideY(uint16_t collide)
{
    gCollideY = collide;
}
