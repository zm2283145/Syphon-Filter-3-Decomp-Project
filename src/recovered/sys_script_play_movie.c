#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_sys_script_play_movie.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void SysScriptPlayMovie(unsigned char id)
{
    struct movie { unsigned char id, b, c, d; short w, h, x, y; int extra[3]; };
    extern void SysPlayMovie(struct movie *);
    struct movie movie;
    movie.w = 512;
    movie.h = 240;
    movie.y = 40;
    movie.id = id;
    movie.x = 0;
    movie.c = 1;
    movie.b = 0;
    SysPlayMovie(&movie);
}
