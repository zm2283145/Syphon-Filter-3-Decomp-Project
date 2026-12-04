#include "sf3/recovered.h"

uint32_t snd_IsCurrentTransferComplete(void)
{
    return gTransfering == 0;
}
