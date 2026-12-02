#include "sf3/recovered.h"

void iMenuSetupTextPointers(int32_t count, char **slots, char *cursor)
{
    while (count-- > 0) {
        int marker = '*';
        *slots = cursor;
        if (cursor[2] != marker) {
            int other_marker = '*';
            do {
                ++cursor;
            } while (cursor[2] != other_marker);
        }
        *cursor = 0;
        cursor += 5;
        ++slots;
    }
}
