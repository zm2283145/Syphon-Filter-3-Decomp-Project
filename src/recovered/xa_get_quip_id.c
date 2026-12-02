#include "sf3/recovered.h"

extern int16_t sf3_xa_quip_id_halfword;

int32_t SysXAGetQuipID(void)
{
    return sf3_xa_quip_id_halfword;
}
