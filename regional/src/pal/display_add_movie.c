#include "sf3/recovered.h"

/*
 * PAL builds only. The US routine (src/recovered/display_add_movie.c) leaves the
 * display alone; PAL also switches the libgs display environment to a
 * 240-line screen while a movie plays. The stored halfword is DISPENV.screen.h
 * of the SDK global GsDISPENV (name from the SF2 prototype SYPHON.MAP; field at
 * GsDISPENV + 14). Only that halfword is accessed, so it is bound as its own
 * minimum view symbol rather than a full DISPENV declaration.
 */
extern int16_t sf3_GsDISPENV_screen_h;

int32_t EGSDisplayAddMovie(uint8_t *movie)
{
    if (*(uint16_t *)(movie + 6) & 2)
        return 29;
    sf3_GsDISPENV_screen_h = 240;
    *(uint16_t *)(movie + 6) |= 2;
    return 0;
}
