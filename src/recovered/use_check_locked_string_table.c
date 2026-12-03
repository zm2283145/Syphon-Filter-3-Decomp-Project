#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/use_lists.c, SF2 retail 0x800AA658); names from the SF2 SYPHON.MAP. */

int32_t iUseCheckLockedStringTable(int32_t object, int32_t string)
{
    typedef struct { int32_t count; int16_t object[4]; int16_t string[4]; int32_t data[4]; } SfLockedStringTable;
    extern SfLockedStringTable gLockedStringTable;
    int32_t i, count = gLockedStringTable.count;
    for (i = 0; i < count; i++) {
        if ((gLockedStringTable.object[i] == object || gLockedStringTable.object[i] == -1) &&
            (gLockedStringTable.string[i] == string || gLockedStringTable.string[i] == -1))
            return gLockedStringTable.data[i];
    }
    return 0;
}
