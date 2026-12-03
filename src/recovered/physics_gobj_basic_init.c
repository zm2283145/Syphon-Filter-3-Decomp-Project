#include "sf3/recovered.h"

/* Authored views: the game object's physics state is at +0x0c; the state
 * keeps a one-bit mode at bit 9 of the word at +0x104 and a parameter at
 * +0x120. Original layouts are unavailable. */
typedef struct SfPhysicsState {
    uint8_t unknown_000[0x104];
    unsigned int unknown_bits_0 : 9;
    unsigned int mode : 1;
    unsigned int unknown_bits_10 : 22;
    uint8_t unknown_108[0x18];
    uint32_t parameter_120;
} SfPhysicsState;

typedef struct SfPhysicsGobj {
    uint8_t unknown_00[0x0c];
    SfPhysicsState *physics;
} SfPhysicsGobj;

int32_t PhysicsGobjBasicInit(SfPhysicsGobj *object, uint32_t parameter, uint32_t mode)
{
    SfPhysicsState *physics;
    if (object != NULL) {
        physics = object->physics;
        if (physics != NULL)
            goto initialize_state;
    }
    return 0;
initialize_state:
    physics->parameter_120 = parameter;
    object->physics->mode = mode;
    return 1;
}