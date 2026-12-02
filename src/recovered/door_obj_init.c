#include "sf3/recovered.h"

/* Callee roles follow the mapped SF2 prototype; SF3 targets are per build. */
extern void sf3_level_create_gobj_role(int16_t type, uint32_t zero);
extern void sf3_path_setup_ex_role(uint8_t *object, uint32_t mode);
extern void sf3_path_set_position_to_point_role(uint8_t *object, uint32_t zero);
extern uint8_t sf3_is_wide_door_role(uint8_t *object);

void DOORObjInit(uint8_t *object, uint32_t mode)
{
    uint32_t style;

    object[0x26] = 8;
    sf3_level_create_gobj_role(*(int16_t *)(object + 2), 0);
    (*(uint8_t **)(object + 8))[9] = 0x40;
    sf3_path_setup_ex_role(object, 1);
    if (*(uint32_t *)(object + 0xc)) {
        sf3_path_set_position_to_point_role(object, 0);
        object[1] |= 0x80;
    } else {
        object[1] &= 0x7f;
    }
    object[0] &= 0x96;
    object[1] &= 0xf8;
    object[0] &= 0xef;
    if ((unsigned)(mode - 17) > 1) {
        object[0x24] |= 0x80;
        object[0] &= 0xfd;
    } else {
        object[0] |= 2;
    }
    *(uint16_t *)(*(uint8_t **)(object + 0x18) + 8) = 0x7fff;
    if (!sf3_is_wide_door_role(object))
        style = 6;
    else
        style = 15;
    object[1] = style | (object[1] & 0x80);
    *(uint32_t *)(object + 4) = 0xffffffff;
    if ((*(uint32_t *)object & 0x8002) == 0x8000)
        object[0] &= 0x7f;
}
