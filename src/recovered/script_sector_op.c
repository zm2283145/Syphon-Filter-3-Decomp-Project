#include "sf3/script.h"

/* gTerrSector is the SF2 prototype SYPHON.MAP counterpart name. */
extern uint8_t *gTerrSector;

void ssSectorOp(uint16_t operation, uint32_t sector)
{
    uint8_t *record = *(uint8_t **)(gTerrSector + sector * 64);

    if (operation == 0) {
        record[8] |= 8;
    } else {
        record[8] &= ~8;
    }
}
