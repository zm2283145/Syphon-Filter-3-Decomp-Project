#include "sf3/recovered.h"

/* Roles follow the SF2 map; SF3 callee addresses are pinned per build. */
extern uint8_t *sf3_object_match_to_ref_id_role(int16_t object_id,
                                                int16_t reference_id);
extern void sf3_create_gobj_frame_role(uint8_t *object, SfAddress matrix);

void iObjectHelicopterAttachRotor(uint8_t *object, int16_t reference_id)
{
    uint8_t *rotor = sf3_object_match_to_ref_id_role(
        *(int16_t *)(object + 2), reference_id);
    if (*(int16_t *)(rotor + 2) != *(int16_t *)(object + 2)) {
        sf3_create_gobj_frame_role(
            rotor, *(SfAddress *)(*(uint8_t **)(object + 8) + 0xc));
        rotor[0x25] = 255;
        *(uint16_t *)(*(uint8_t **)(rotor + 0x18) + 8) =
            *(uint16_t *)(*(uint8_t **)(rotor + 0x18) + 6);
        rotor[0x24] |= 0x10;
    }
}
