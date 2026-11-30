#include "sf3/recovered.h"

uint32_t GetTPage(int32_t texture_mode, int32_t blend_mode,
                  int32_t x, int32_t y)
{
    return ((texture_mode & 3) << 7) |
           ((blend_mode & 3) << 5) |
           ((y & 0x100) >> 4) |
           ((x & 0x3ff) >> 6) |
           ((y & 0x200) << 2);
}
