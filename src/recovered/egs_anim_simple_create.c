#include "sf3/recovered.h"

/* SF2's map identifies malloc, master lookup, and animation box init roles. */
extern SfAddress sf3_egs_mem_malloc_role(uint32_t size);
extern SfAddress sf3_find_master_anim_role(SfAddress object, SfAddress state,
                                            uint32_t flags);
extern void sf3_egs_anim_init_box_role(SfAddress master, SfAddress object);

uint32_t EGSAnimSimpleCreate(SfAddress object, SfAddress value, uint32_t flags,
                              SfAddress *output)
{
    SfAddress master;

    if (object == 0)
        return 1;
    *output = sf3_egs_mem_malloc_role(28);
    master = sf3_find_master_anim_role(object, *output, flags);
    *(SfAddress *)(*output + 0x10) = master;
    if (!(flags & 0x01000000))
        sf3_egs_anim_init_box_role(master, object);
    *(SfAddress *)(master + 0x20) = object;
    *(uint8_t *)(*output + 8) = 0;
    *(uint8_t *)(*output + 9) = 0x40;
    *(uint8_t *)(*output + 10) = 0;
    *(uint8_t *)(*output + 11) = 0;
    *(SfAddress *)(*output + 0xc) = value;
    *(SfAddress *)(*output + 0) = 0;
    *(SfAddress *)(*output + 4) = 0;
    *(uint16_t *)(*output + 0x14) = 0;
    *(SfAddress *)(*output + 0x18) = 0;
    return 0;
}
