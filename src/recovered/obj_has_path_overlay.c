#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round52.c
 * (2026 Timur Gagiev); see the project LICENSE. */
int32_t iObjHasPath(const int16_t *object)
{
    extern void Sf3InitGetPathRole(int32_t id, uint32_t *first,
                                   uint32_t *second);
    uint32_t first;
    uint32_t second = 0;
    Sf3InitGetPathRole(object[1], &first, &second);
    return second && first;
}
