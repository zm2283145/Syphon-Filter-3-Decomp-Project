/* SF3 MOVIE +0x313C: ported from SF2 src/recovered/movie_overlay_sweep.c (sf_movie_user_func_step_8014528C) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_801477D0->D_8014BFD0, D_80147810->D_8014C010. */
#include "sf2/recovered.h"

/* Bulk-sweep MOVIE.OVL routine. No map symbol: runs the current user function
 * from the function table on its 16-byte argument block and pops it when done. */
void UserFuncExecute(void)
{
    extern uint8_t D_8014BFD0[];
    extern int32_t movieUserFuncStatus;
    extern int32_t (*D_8014C010[])(uint8_t *);
    if (movieUserFuncStatus >= 0) {
        if (D_8014C010[movieUserFuncStatus](&D_8014BFD0[movieUserFuncStatus * 0x10]) != 0) {
            movieUserFuncStatus--;
        }
    }
}
