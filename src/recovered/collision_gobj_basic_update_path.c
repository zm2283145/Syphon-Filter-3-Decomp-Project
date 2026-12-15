#include "sf3/recovered.h"
#include "sf3/path_update.h"

/* CollisionGobjBasicUpdate_Path: SYPHON.MAP name (byte-matches SF2 CollisionGobjBasicUpdate_Path; formerly guessed as
   GobjCollisionCheckAtPosition). The non-human path update: zero motion vector (iCollisionPathZeroVector, guessed name),
   position copied from the gobj frame, then iCollisionGobjBasicUpdate_Path(gobj, frame, &position, &motion, 0).
   Compiled with gcc-2.7.2-psx. */

void CollisionGobjBasicUpdate_Path(uint8_t *gobj)
{

    SfPathVector *frame;
    SfPathVector position;
    SfPathVector motion;
    motion = iCollisionPathZeroVector;
    frame = *(SfPathVector **)(gobj + 0x0c);
    position = *frame;
    iCollisionGobjBasicUpdate_Path((struct SfPuGobj *)gobj, (struct SfPuCollision *)frame,
                                   &position, &motion, 0);
}
