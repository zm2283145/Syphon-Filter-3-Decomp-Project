#include "sf3/recovered.h"

extern SfAddress sf3_static_chunk;

void EGSMemRegisterVariableOverlayEnd(SfAddress end)
{
    sf3_static_chunk = end;
}
