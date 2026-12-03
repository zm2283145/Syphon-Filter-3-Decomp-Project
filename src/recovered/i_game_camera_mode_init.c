#include "sf3/recovered.h"

/* iGameCameraModeInit: SYPHON.MAP name (SF2 positional, same 8-byte size). Default camera-mode init hook: always succeeds. */
int32_t iGameCameraModeInit(void)
{
    return 1;
}