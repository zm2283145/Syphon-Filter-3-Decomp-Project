#include "sf3/recovered.h"

/* SF2's mapped callee is iObjectHelicopterAttachRotor. */
extern void sf3_helicopter_attach_rotor_role(uint8_t *object, uint32_t part);

void iFinishHelicopterInit(uint8_t *object)
{
    object[0x25] = 255;
    sf3_helicopter_attach_rotor_role(object, 46);
    sf3_helicopter_attach_rotor_role(object, 25);
}
