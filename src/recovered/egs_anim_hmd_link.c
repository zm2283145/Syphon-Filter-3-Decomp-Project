#include "sf3/recovered.h"

/* SF2 maps the callee as EGSAnimCreateHMDCache; SF3's role is inferred. */
extern void sf3_egs_anim_create_hmd_cache_role(uint8_t *model,
                                               uint8_t *object,
                                               uint32_t mode);

void EGSAnimHMDLink(uint8_t *object, uint8_t *model, SfAddress value,
                    uint32_t mode)
{
    *(uint8_t **)(*(uint8_t **)(object + 0x10) + 0x20) = model;
    *(uint32_t *)(*(uint8_t **)(object + 0x10) + 0x28) |= 0x400000;
    *(uint32_t *)(object + 0x18) = 0;
    *(uint32_t *)(object + 0x24) = 0;
    if (!(*(uint32_t *)(*(uint8_t **)(object + 0x10) + 0x28) & 0x800000)
        && (mode == 0 || *(uint32_t *)(model + 0x10) == 0))
        sf3_egs_anim_create_hmd_cache_role(model, object, mode);
    *(SfAddress *)(*(uint8_t **)(object + 0x10) + 0x2c) = value;
    *(uint32_t *)(object + 0x20) = 0;
}
