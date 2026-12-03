#include "sf3/script.h"

void SysScriptPlayMovie(uint32_t movie, uint32_t flags);

void ssMoviePlay(uint16_t movie, uint32_t flags)
{
    SysScriptPlayMovie(movie, flags);
}
