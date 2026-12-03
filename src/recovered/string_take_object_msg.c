#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/string_messages.c, SF2 retail 0x800A9C30); names from the SF2 SYPHON.MAP. */

void StringTakeObjectMsg(uint32_t unused, SfAddress *out, int32_t count, int32_t type, int32_t index)
{
    extern SfAddress gUseMsgs[][4];
    if ((type != 0x16 && type != 0x18) || count == 1) {
        *out = gUseMsgs[type][index];
    } else if (type == 0x16) {
        *out = gUseMsgs[23][index];
    } else {
        *out = gUseMsgs[25][index];
    }
}
