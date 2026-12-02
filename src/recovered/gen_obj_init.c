#include "sf3/recovered.h"

/* Callee roles follow the SF2 map; SF3 addresses are pinned per build. */
extern void sf3_level_create_gobj_role(int16_t type, uint32_t zero);
extern void sf3_init_bxv_role(uint8_t *box);
extern void sf3_object_make_minimum_box_role(uint8_t *object, uint32_t x,
                                              uint32_t y, uint32_t z);

void GENObjInit(uint8_t *object, uint32_t mode)
{
    object[0x26] = 0;
    sf3_level_create_gobj_role(*(int16_t *)(object + 2), 0);
    *(uint16_t *)(*(uint8_t **)(object + 0x18) + 8) = 0x7fff;
    object[0] = (object[0] & 0xbf) | 3;
    if (mode == 0x23) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
        object[0x24] |= 0x80;
        object[0] &= 0xfc;
    } else if (mode == 0x42) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
        object[0x24] |= 0x20;
        object[0] &= 0xfe;
    } else if (mode == 0x43) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
        object[0x24] |= 8;
    } else if (mode == 0x0a) {
        *(uint32_t *)(*(uint8_t **)(object + 8) + 0x18) = 0;
        (*(uint8_t **)(object + 8))[9] = 0x17;
        *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10) + 0x28) |= 0x100000;
        goto common_flags;
    } else if (mode == 0x7a) {
        (*(uint8_t **)(object + 8))[8] |= 8;
    } else if (mode == 0x2a) {
        object[0x24] |= 0x80;
        object[0] &= 0xfc;
        sf3_init_bxv_role(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10));
        *(uint16_t *)(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10) + 0x3a) = 0x180;
    } else if (mode == 4) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
common_flags:
        object[0x24] |= 0x80;
        object[0] &= 0xfd;
    }
    sf3_object_make_minimum_box_role(object, 16, 16, 16);
}
