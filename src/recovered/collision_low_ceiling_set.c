#include "sf3/recovered.h"

typedef struct SfLowCeilingBox72 {
    uint32_t word[18];
} SfLowCeilingBox72;

void CollisionGobjSetLowCeilingBox(SfAddress gobj, SfLowCeilingBox72 *box)
{
    SfAddress collision = *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0xcu) + 0x160u);

    *(SfLowCeilingBox72 *)(uintptr_t)(collision + 0x160u) = *box;
}
