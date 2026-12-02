#include "sf3/recovered.h"

/* SF2 maps these roles as LevelCreateGOBJ and PathSetupEX. */
extern void sf3_level_create_gobj_role(int16_t type, uint32_t zero);
extern void sf3_path_setup_ex_role(uint8_t *object, uint32_t mode);

void PATHObjInit(uint8_t *object)
{
    object[0x26] = 0;
    sf3_level_create_gobj_role(*(int16_t *)(object + 2), 0);
    *(uint16_t *)(*(uint8_t **)(object + 0x18) + 8) = 0x7fff;
    *(uint8_t *)(*(uint8_t **)(object + 8) + 9) = 0x40;
    object[0] &= 0xd7;
    sf3_path_setup_ex_role(object, 1);
    if (*(uint32_t *)(object + 0xc))
        object[1] |= 0x80;
    else
        object[1] &= 0x7f;
}
