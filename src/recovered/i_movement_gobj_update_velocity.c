#include "sf3/recovered.h"

/* iMovementGobjUpdateVelocity: SF2 SYPHON.MAP name by position and size (SF2 0x80065A04, 668 bytes in both). For the linear
 * (movement +96 position / +112 velocity) and/or angular (+224 / +240) state: integrates a nonzero velocity into the
 * position, publishes position and velocity to +32/+48 (angular +160/+176) and clears the velocity. The zero vector is the
 * 16-byte .rodata constant at 0x8010D4BC shared with MovementGobjAttachToParent (an initialised local in the original;
 * referenced as an extern here because the constant is emitted with that earlier function). */
typedef struct { int32_t vx, vy, vz, pad; } SfUvVec;
typedef struct { SfUvVec pos; SfUvVec vel; } SfUvState;

void iMovementGobjUpdateVelocity(uint8_t *gobj, uint8_t lin, uint8_t ang)
{
    uint8_t *mi = *(uint8_t **)(gobj + 12);
    SfUvState s;
    extern const SfUvVec D_8010D4BC;
    SfUvVec zero = D_8010D4BC;

    if (lin) {
        s = *(SfUvState *)(mi + 96);
        if (s.vel.vx != 0 || s.vel.vy != 0 || s.vel.vz != 0) {
            s.pos.vx += s.vel.vx;
            s.pos.vy += s.vel.vy;
            s.pos.vz += s.vel.vz;
            *(SfUvVec *)(mi + 96) = s.pos;
        }
        *(SfUvVec *)(mi + 32) = s.pos;
        *(SfUvVec *)(mi + 48) = s.vel;
        *(SfUvVec *)(mi + 112) = zero;
    }
    if (ang) {
        s = *(SfUvState *)(mi + 224);
        if (s.vel.vx != 0 || s.vel.vy != 0 || s.vel.vz != 0) {
            s.pos.vx += s.vel.vx;
            s.pos.vy += s.vel.vy;
            s.pos.vz += s.vel.vz;
            *(SfUvVec *)(mi + 224) = s.pos;
        }
        *(SfUvVec *)(mi + 160) = s.pos;
        *(SfUvVec *)(mi + 176) = s.vel;
        *(SfUvVec *)(mi + 240) = zero;
    }
}
