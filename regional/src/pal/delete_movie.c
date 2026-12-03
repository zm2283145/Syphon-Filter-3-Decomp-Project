#include "sf3/recovered.h"

/*
 * PAL builds only: restore the 254-line PAL screen height when a movie ends.
 * sf3_GsDISPENV_screen_h is GsDISPENV.screen.h (see display_add_movie.c).
 */
extern int16_t sf3_GsDISPENV_screen_h;

int32_t EGSDisplayDeleteMovie(uint8_t *movie)
{
    *(uint16_t *)(movie + 6) &= ~2u;
    sf3_GsDISPENV_screen_h = 254;
    return 0;
}
