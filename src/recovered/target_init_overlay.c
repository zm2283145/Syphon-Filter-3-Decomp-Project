#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round42.c
 * (2026 Timur Gagiev); see the project LICENSE. */
void TargetInit(void)
{
    extern uint8_t Sf3TargetArrayRole[];
    extern SfAddress Sf3TargetOwnerRole;
    extern uint32_t Sf3TargetMarkerRole;
    extern uint8_t Sf3TargetResultRole;
    int16_t sentinel = -1;
    int32_t offset = 0x38;
    uint16_t value;
    for (; offset >= 0; offset -= 8)
        *(int16_t *)(Sf3TargetArrayRole + offset) = sentinel;
    value = *(uint16_t *)(uintptr_t)(Sf3TargetOwnerRole + 0x4C);
    Sf3TargetMarkerRole = 0;
    *(uint16_t *)&Sf3TargetResultRole = value;
}
