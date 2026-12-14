#include <stdint.h>

/* CollisionPhysicsGobj_DetectorMotion (SF3 0x80099420, 1652 bytes): detector contact response. Clears the sliding
 * bit of the physics flags (keeping the previous state and the can-slide bit), finds the highest contact face's
 * object, gets the relative velocity/force and the push, splits the force into normal and tangent parts over the
 * contact faces, projects the velocity onto them, picks static or kinetic friction per face (floor or wall
 * coefficients of the detector, combined with the face coefficient unless either is 1.0), sums the friction and
 * registers the reaction force (squish first unless disabled), then stores the new sliding bit.
 * Name from the SF2 twin (SF2 claude-main 0x80096CD8 CollisionPhysicsGobj_DetectorMotion, same size; its source
 * is register-asm throughout) and the SF1 counterpart; fresh natural C from the retail code with the SF2/SF1
 * logic as a guide.
 *
 * FORCED: 2 constructs (owner rules 2026-12-13, last resort; row "forced_match"):
 *   the contact-face array parameter is copied into a local ('faces = contacts;' after the physics lookup).
 *   Without the copy gcc keeps the parameter copy at function entry and sched2 fills the first load-delay slots
 *   with the a2/a3 moves (1640 B, first block only; local/r14 dm2.c). Other forms tried (~30 compiles): flags
 *   store through a pointer, flags &= ~1, statement orders, K&R definition, a memory barrier (1648 B).
 *   2-word normalMagnitude array (added by the publisher): iCollisionGetNormalAndTangentForces writes only *mag; the second
 *   word only places the slot at 152..159 like retail. A scalar does not match.
 *   Natural keys: the coefficient selection is a per-branch macro (retail repeats the 4096 tests in all four
 *   branches and cross-jumps the tails); the normal-force output is a 2-word array (retail frame slot 152..159).
 */
typedef struct { int32_t x, y, z, pad; } DmVec;

typedef struct {
    uint8_t pad00[72];
    int32_t normalY;
    uint8_t pad4C[12];
    DmVec motion;
    uint8_t pad68[20];
    int32_t staticCoef;
    int32_t kineticCoef;
    int32_t coef;
    uint8_t *object;
} DmFace;

typedef struct {
    uint8_t pad00[28];
    int16_t floorMinY;
    int16_t floorMaxY;
    int32_t wallStatic;
    int32_t wallKinetic;
    int32_t floorStatic;
    int32_t floorKinetic;
} DmDetector;

typedef struct {
    uint8_t pad00[4];
    uint32_t flags;
    uint8_t pad08[4];
    int32_t noSquish;
    uint8_t pad10[280];
    int32_t hold;
} DmPhysics;

typedef struct {
    uint8_t pad00[352];
    DmPhysics *physics;
} DmMove;

typedef struct {
    uint8_t pad00[12];
    DmMove *move;
} DmGobj;

extern void iCollisionGobjGetRelativeVelocityAndRelativeForce(DmGobj *gobj, uint8_t *other, DmVec *velocity, DmVec *force);
extern int32_t iCollisionPhysicsGobjGetPush(uint8_t *gobj, uint8_t *detector, int32_t *velocity, int32_t *force);
extern void iCollisionGetNormalAndTangentForces(DmVec *force, DmVec *tangent, DmVec *direction, int32_t *normal, DmFace **faces, int32_t *count);
extern void iCollisionPhysicsVectorProjectOnFaces(DmVec *in, DmFace **faces, int32_t count, DmVec *direction, DmVec *out, int32_t *length);
extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
extern void iCollisionPhysicsFaceGetFrictionForceValue(DmFace *face, int32_t *value);
extern void iCollisionPhysicsGetKineticFrictionForce(DmVec *motion, int32_t value, DmVec *out);
extern void iCollisionPhysicsApplySquish(DmGobj *gobj, DmDetector *detector, DmFace **faces, int32_t count, DmVec *force);
extern void PhysicsGobjRegisterForce(DmGobj *gobj, DmVec *force);

#define DM_COEF(face, a, b) \
    if ((a) == 4096) \
        (face)->coef = (b); \
    else if ((b) == 4096) \
        (face)->coef = (a); \
    else \
        (face)->coef = EGSMathFIXMul((a), (b))

int32_t CollisionPhysicsGobj_DetectorMotion(DmGobj *gobj, int32_t unused, DmDetector *detector, DmFace **contacts, int32_t count)
{
    DmVec velocity;
    DmVec force;
    DmVec pushVelocity;
    DmVec pushForce;
    DmVec normalForce;
    DmVec tangentForce;
    DmVec direction;
    DmVec reaction;
    int32_t normalMagnitude[2]; /* FORCED: frame-shaping array; the callee writes one word (publisher r7: a scalar does not match) */
    DmVec projected;
    DmVec sumFriction;
    DmVec faceFriction;
    int32_t speed;
    int32_t friction;
    DmPhysics *physics;
    uint32_t flags;
    uint8_t wasSliding;
    uint8_t canSlide;
    uint8_t sliding;
    int32_t staticFriction;
    int32_t i;
    DmFace **faces; /* FORCED: copy of 'contacts' */

    physics = gobj->move->physics;
    faces = contacts; /* FORCED: parameter copy (see header) */
    flags = physics->flags;
    wasSliding = flags & 1;
    canSlide = (flags >> 1) & 1;
    physics->flags = flags & ~1;
    if (count == 0)
        return 1;
    {
        int32_t top = 0x80000001;
        uint8_t *topObject = 0;
        for (i = 0; i < count; i++) {
            if (top < faces[i]->normalY) {
                topObject = faces[i]->object;
                top = faces[i]->normalY;
            }
        }
        iCollisionGobjGetRelativeVelocityAndRelativeForce(gobj, topObject, &velocity, &force);
    }
    iCollisionPhysicsGobjGetPush((uint8_t *)gobj, (uint8_t *)detector, &pushVelocity.x, &pushForce.x);
    if (physics->hold == 0) {
        velocity.x += pushVelocity.x;
        velocity.y += pushVelocity.y;
        velocity.z += pushVelocity.z;
        force.x += pushForce.x;
        force.y += pushForce.y;
        force.z += pushForce.z;
    } else {
        velocity.y += pushVelocity.y;
        force.y += pushForce.y;
    }
    iCollisionGetNormalAndTangentForces(&force, &tangentForce, &direction, normalMagnitude, faces, &count);
    normalForce.x = force.x - tangentForce.x;
    normalForce.y = force.y - tangentForce.y;
    normalForce.z = force.z - tangentForce.z;
    if (count == 0)
        return 1;
    if (physics->hold != 0 && count != 3) {
        pushVelocity.y = 0;
        pushForce.y = 0;
        iCollisionPhysicsVectorProjectOnFaces(&pushVelocity, faces, count, &direction, &pushVelocity, 0);
        iCollisionPhysicsVectorProjectOnFaces(&pushForce, faces, count, &direction, &pushForce, 0);
        velocity.x += pushVelocity.x;
        velocity.y += pushVelocity.y;
        velocity.z += pushVelocity.z;
        force.x += pushForce.x;
        force.y += pushForce.y;
        force.z += pushForce.z;
    }
    reaction.x = 0;
    reaction.y = 0;
    reaction.z = 0;
    iCollisionPhysicsVectorProjectOnFaces(&velocity, faces, count, &direction, &projected, &speed);
    for (i = 0; i < count; i++)
        faces[i]->motion = projected;
    if (wasSliding == 0 ? speed >= 14401 : speed >= 7841)
        sliding = canSlide;
    else
        sliding = 0;
    sumFriction.x = 0;
    sumFriction.y = 0;
    sumFriction.z = 0;
    staticFriction = 0;
    for (i = 0; i < count; i++) {
        if (faces[i]->normalY >= detector->floorMinY && faces[i]->normalY <= detector->floorMaxY) {
            if (sliding == 0) {
                DM_COEF(faces[i], faces[i]->staticCoef, detector->floorStatic);
            } else {
                DM_COEF(faces[i], faces[i]->kineticCoef, detector->floorKinetic);
            }
        } else if (sliding == 0) {
            DM_COEF(faces[i], faces[i]->staticCoef, detector->wallStatic);
        } else {
            DM_COEF(faces[i], faces[i]->kineticCoef, detector->wallKinetic);
        }
        iCollisionPhysicsFaceGetFrictionForceValue(faces[i], &friction);
        if (sliding != 0) {
            iCollisionPhysicsGetKineticFrictionForce(&faces[i]->motion, friction, &faceFriction);
            sumFriction.x += faceFriction.x;
            sumFriction.y += faceFriction.y;
            sumFriction.z += faceFriction.z;
        } else {
            staticFriction += friction;
        }
    }
    if (sliding != 0) {
        reaction.x = -normalForce.x;
        reaction.y = -normalForce.y;
        reaction.z = -normalForce.z;
        reaction.x += sumFriction.x;
        reaction.y += sumFriction.y;
        reaction.z += sumFriction.z;
    } else if (normalMagnitude[0] < staticFriction || canSlide == 0) {
        reaction.x = -force.x;
        reaction.y = -force.y;
        reaction.z = -force.z;
    } else {
        sliding = 1;
        reaction.x = -normalForce.x;
        reaction.y = -normalForce.y;
        reaction.z = -normalForce.z;
    }
    if (physics->noSquish == 0)
        iCollisionPhysicsApplySquish(gobj, detector, faces, count, &reaction);
    PhysicsGobjRegisterForce(gobj, &reaction);
    physics->flags = (physics->flags & ~1) | sliding;
    return 1;
}