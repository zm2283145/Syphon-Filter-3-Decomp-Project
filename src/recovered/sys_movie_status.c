#include "sf3/recovered.h"

uint32_t SysGetMovieStatus(void)
{
    return sf3_movie_status_bytes[3];
}
