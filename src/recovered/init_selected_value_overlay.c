#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round19.c
 * (2026 Timur Gagiev); see the project LICENSE. The callee is assigned
 * a role name pending a confirmed SF3 symbol. */
int32_t InitFunction_0AFCC(void *object, int32_t value)
{
    extern uint8_t Sf3InitSelectObjectRole(void *object, SfAddress *out);
    SfAddress selected;
    uint8_t status = Sf3InitSelectObjectRole(object, &selected);
    if (selected == 0 || status == 0) {
        return 0;
    }
    *(int32_t *)(uintptr_t)(selected + 0x134) = value;
    return 1;
}
