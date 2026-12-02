#include "sf3/recovered.h"

extern uint8_t menuReference[];
extern uint8_t menuCandidates;

int32_t MenuFunction_03FB0(void)
{
    uint32_t record = 0;
    int32_t width = 9;
    uint8_t *candidate = &menuCandidates;
    uint8_t *position;
    int32_t i;
    while (record < 2) {
        i = 0;
        position = candidate;
        while (i < 9) {
            if (menuReference[i] != *position) {
                break;
            }
            i++;
            position++;
        }
        if (i == width) {
            return record;
        }
        record++;
        candidate += 9;
    }
    return record;
}
