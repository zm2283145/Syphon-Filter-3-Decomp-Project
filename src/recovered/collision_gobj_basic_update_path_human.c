#include "sf3/recovered.h"

/* CollisionGobjBasicUpdate_PathHuman: name from the SF2 prototype SYPHON.MAP (same 328-byte size and call pattern as SF2 0x8008E7B4); path update for humans using the CAS hip motion (or the bounding-box height when there is none). */

/* Names from the SF2 prototype SYPHON.MAP (same 328-byte size and call pattern as SF2 0x8008E7B4).
   iCollisionPathZeroVector is a GUESSED name for the all-zero 16-byte constant at 0x8010D760. */
typedef struct SfPathVector {
    int32_t vx, vy, vz, pad;
} SfPathVector;

typedef struct SfPathVector3 {
    int32_t vx, vy, vz;
} SfPathVector3;

extern const SfPathVector iCollisionPathZeroVector;
extern int8_t *CASGetHipMotion(int32_t id);
extern void iCollisionGobjBasicUpdate_Path(uint8_t *gobj, uint8_t *frame, SfPathVector *position,
                                           SfPathVector *motion, int32_t human);

void CollisionGobjBasicUpdate_PathHuman(uint8_t *gobj)
{
    SfPathVector position;
    SfPathVector motion;
    uint8_t *frame;
    int8_t *hip;

    motion = iCollisionPathZeroVector;
    frame = *(uint8_t **)(gobj + 0x0c);
    position = *(SfPathVector *)frame;
    hip = CASGetHipMotion(*(int16_t *)(gobj + 2));
    if (hip) {
        motion.vz -= hip[2] << 12;
        motion.vx -= hip[0] << 12;
        position.vy -= hip[1];
    } else {
        SfPathVector offset;
        SfPathVector3 box;

        offset = iCollisionPathZeroVector;
        box.vx = *(int16_t *)(frame + 0x108);
        box.vy = *(int16_t *)(frame + 0x10a);
        box.vz = *(int16_t *)(frame + 0x10c);
        box.vy -= 6;
        position.vy = box.vy + offset.vy;
    }
    iCollisionGobjBasicUpdate_Path(gobj, frame, &position, &motion, 1);
}