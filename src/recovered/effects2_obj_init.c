#include "sf3/recovered.h"

/* SF2 maps these roles as LevelCreateGOBJ and LevelGetPathInfo. */
extern void sf3_level_create_gobj_role(int16_t type, uint32_t zero);
extern void sf3_level_get_path_info_role(int16_t type, SfAddress *first,
                                          SfAddress *second);

void EFFECTS2ObjInit(uint8_t *object, uint32_t mode)
{
    uint8_t flags;
    SfAddress first;
    SfAddress second;

    object[0x26] = 0x10;
    sf3_level_create_gobj_role(*(int16_t *)(object + 2), 0);
    *(uint16_t *)(*(uint8_t **)(object + 0x18) + 8) = 0x7fff;
    flags = object[0];
    object[0] = flags & 0xbf;
    if (mode == 0x52) {
        (*(uint8_t **)(object + 8))[8] |= 8;
    } else if (mode == 0x53) {
        object[0] = flags & 0xbd;
        sf3_level_get_path_info_role(*(int16_t *)(object + 2), &first, &second);
        if (second)
            *(SfAddress *)(second + 4) = second + 8;
    }
}
