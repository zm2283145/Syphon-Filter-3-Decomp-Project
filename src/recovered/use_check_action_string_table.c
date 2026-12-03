#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/use_lists.c, SF2 retail 0x800AAE38); names from the SF2 SYPHON.MAP. */

uint8_t *iUseCheckActionStringTable(int32_t string, int32_t object, int32_t message)
{
    typedef struct { int32_t count; int16_t object[25]; int16_t string[25]; int16_t message[25]; int32_t data[25]; uint8_t *text[25]; } SfUseStringTable;
    extern SfUseStringTable gUseStringTable;
    uint8_t *text;
    int32_t i, count = gUseStringTable.count;
    for (i = 0; i < count; i++) {
        if ((gUseStringTable.string[i] == string || gUseStringTable.string[i] == -1) &&
            (gUseStringTable.message[i] == message || gUseStringTable.message[i] == -1) &&
            (gUseStringTable.object[i] == object || gUseStringTable.object[i] == -1)) {
            text = gUseStringTable.text[i];
            if (text[0] != '.' || text[1] != 0)
                return text;
        }
    }
    return 0;
}
