#ifndef SF3_PATH_UPDATE_H
#define SF3_PATH_UPDATE_H

#include <stdint.h>

struct SfPuGobj;
struct SfPuCollision;

/* Both callers copy the full 16-byte zero vector before handing the motion
 * to PathPhysics. Only the first three components participate in the update. */
typedef struct SfPathVector { int32_t vx, vy, vz, pad; } SfPathVector;

extern const SfPathVector iCollisionPathZeroVector;

void iCollisionGobjBasicUpdate_Path(struct SfPuGobj *gobj, struct SfPuCollision *coll,
                                    SfPathVector *point, SfPathVector *motion, uint8_t project);
#endif
