#include "sf3/recovered.h"

/* iCollisionGobjGetRelativeVelocityAndRelativeForce: SYPHON.MAP name by position (SF2 0x80090F8C, same size, nine
 * EGSMathFIXMul calls). Relative velocity of an object against another (or the world) and the relative force:
 * the object's acceleration scaled by its mass (+0x120, FIX 1.0 = 4096 skips the scaling) minus the difference
 * of the two mass-scaled velocities. Always returns 1. Field names are authored. */
typedef struct SfRelVec { int32_t x, y, z, pad; } SfRelVec;

int32_t iCollisionGobjGetRelativeVelocityAndRelativeForce(uint8_t *gobj, uint8_t *other, SfRelVec *velocity,
                                                          SfRelVec *force)
{
    SfRelVec vel;
    SfRelVec other_vel;
    SfRelVec acc;
    SfRelVec other_acc;
    SfRelVec momentum;
    SfRelVec other_momentum;
    SfRelVec delta;
    int32_t mass;

    vel = *(SfRelVec *)(*(uint8_t **)(gobj + 12) + 96);
    acc = *(SfRelVec *)(*(uint8_t **)(gobj + 12) + 112);
    mass = *(int32_t *)(*(uint8_t **)(gobj + 12) + 288);
    if (mass == 4096) {
        momentum = vel;
    } else {
        momentum.x = EGSMathFIXMul(vel.x, mass);
        momentum.y = EGSMathFIXMul(vel.y, mass);
        momentum.z = EGSMathFIXMul(vel.z, mass);
    }
    if (other != 0 && *(uint8_t **)(other + 12) != 0) {
        other_vel = *(SfRelVec *)(*(uint8_t **)(other + 12) + 96);
        other_acc = *(SfRelVec *)(*(uint8_t **)(other + 12) + 112);
        velocity->x = vel.x - other_vel.x;
        velocity->y = vel.y - other_vel.y;
        velocity->z = vel.z - other_vel.z;
        if (mass == 4096) {
            other_momentum = other_vel;
        } else {
            other_momentum.x = EGSMathFIXMul(other_vel.x, mass);
            other_momentum.y = EGSMathFIXMul(other_vel.y, mass);
            other_momentum.z = EGSMathFIXMul(other_vel.z, mass);
        }
    } else {
        other_acc.x = 0;
        other_acc.y = 0;
        other_acc.z = 0;
        *velocity = vel;
        other_momentum.x = 0;
        other_momentum.y = 0;
        other_momentum.z = 0;
    }
    delta.x = other_momentum.x - momentum.x;
    delta.y = other_momentum.y - momentum.y;
    delta.z = other_momentum.z - momentum.z;
    if (mass == 4096) {
        *force = acc;
    } else {
        force->x = EGSMathFIXMul(acc.x, mass);
        force->y = EGSMathFIXMul(acc.y, mass);
        force->z = EGSMathFIXMul(acc.z, mass);
    }
    force->x -= delta.x;
    force->y -= delta.y;
    force->z -= delta.z;
    return 1;
}