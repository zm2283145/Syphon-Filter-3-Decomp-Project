#include "sf3/recovered.h"

/* SF2's mapped callees name these roles; SF3 destinations are pinned per build. */
extern SfAddress sf3_find_master_anim_role(SfAddress object, uint32_t zero,
                                            uint32_t flags);
extern void sf3_egs_anim_init_box_role(SfAddress master, SfAddress object);

SfAddress EGSAnimCreateMasterAnim(SfAddress object, uint32_t flags)
{
    SfAddress master;

    if (object == 0)
        return 0;
    master = sf3_find_master_anim_role(object, 0, flags);
    if (!(flags & 0x01000000))
        sf3_egs_anim_init_box_role(master, object);
    *(SfAddress *)(master + 0x20) = object;
    return master;
}
