#include "sf3/recovered.h"

/* SF2's mapped MOVIE overlay supplies the name; all SF3 bodies are checked. */
uint16_t DecDCTBufSize(const uint16_t *header)
{
    return header[0];
}
