#include "sf3/recovered.h"

int32_t EGSDisplayDeleteMovie(uint8_t *movie)
{
    *(uint16_t *)(movie + 6) &= ~2u;
    return 0;
}
