#include "sf3/recovered.h"

/* CollisionGobjBasicUpdate_Path: SYPHON.MAP name (byte-matches SF2 CollisionGobjBasicUpdate_Path; formerly guessed as
   GobjCollisionCheckAtPosition). The non-human path update: zero motion vector (iCollisionPathZeroVector, guessed name),
   position copied from the gobj frame, then iCollisionGobjBasicUpdate_Path(gobj, frame, &position, &motion, 0).
   Compiled with gcc-2.7.2-psx. */

typedef struct { int32_t vx, vy, vz, pad; } SfVector;

void CollisionGobjBasicUpdate_Path(uint8_t *gobj)
{
    extern const SfVector iCollisionPathZeroVector;
    extern int32_t iCollisionGobjBasicUpdate_Path(uint8_t *gobj, SfVector *frame, SfVector *position, SfVector *motion, int32_t human);
    SfVector *frame;
    SfVector position;
    SfVector motion;
    motion = iCollisionPathZeroVector;
    frame = *(SfVector **)(gobj + 0x0c);
    position = *frame;
    iCollisionGobjBasicUpdate_Path(gobj, frame, &position, &motion, 0);
}
