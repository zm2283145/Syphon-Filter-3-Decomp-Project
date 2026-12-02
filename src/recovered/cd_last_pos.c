#include "sf3/recovered.h"

/* The returned data object's original name and size are not yet known. */
extern uint8_t sf3_cd_last_pos[];

uint8_t *CdLastPos(void)
{
    return sf3_cd_last_pos;
}
