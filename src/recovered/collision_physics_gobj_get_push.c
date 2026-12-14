#include "sf3/recovered.h"

/* Claude's SF2 push-response port (MIT, see LICENSE), with SF3's camera
 * pointer at +248. FORCED: work layout, register hints, staged Y stores
 * and empty constraints are disclosed in the MAIN manifest. */
int32_t iCollisionPhysicsGobjGetPush(uint8_t *object, uint8_t *detector,
                                    int32_t *velocityOut, int32_t *forceOut)
{
    typedef struct { int32_t xyz[3]; unsigned :32; } PushVector;
    typedef struct PushAngles {
        int16_t x, y, z, pad;
    } PushAngles;
    typedef union PushDirection {
        uint16_t halfwords[4];
        PushAngles angles;
    } PushDirection;
    extern void pushMemClear(void *, int32_t, uint32_t) __asm__("memset");
    extern void pushRotation(const PushAngles *, int16_t *) __asm__("RotMatrixYXZ");
    struct {
        int32_t forward[4], lateral[4];
        int32_t scaled[4], surface[4];
        int8_t addX, addY, addZ;
        uint8_t pad[5];
        int32_t forceLateral, forceForward, velocityLateral, velocityForward;
        int32_t motion[4];
        int32_t strafeNormal[4];
        union {
            int16_t matrix[16];
            int32_t projected[8];
        } result;
        PushAngles angles;
        PushDirection input;
        int32_t forceDot, velocityDot;
    } work;
    uint8_t *gobj = object;
    uint8_t *transform, *collision;
    register uint8_t *surface __asm__("$2");
    int32_t scale;
    int32_t *velocity, *force;

#define WORD(base, off) (*(int32_t *)((base) + (off)))
#define HALF(base, off) (*(int16_t *)((base) + (off)))
#define PTR(base, off) (*(uint8_t **)((base) + (off)))
#define HOLD(value) __asm__("" : "=r"(value) : "0"(value))
#define ADD3(dst, src) do { \
    (dst)[0] += (src)[0]; \
    (dst)[1] += (src)[1]; \
    (dst)[2] += (src)[2]; \
} while (0)
#define SCALE3(dst, src, multiplier) do { \
    (dst)[0] = EGSMathFIXMul((src)[0], (multiplier)); \
    (dst)[1] = EGSMathFIXMul((src)[1], (multiplier)); \
    (dst)[2] = EGSMathFIXMul((src)[2], (multiplier)); \
} while (0)
/* Keep the previous product live while loading the next multiply's inputs. */
#define SCALE_CONTACT(first, normal, offset) do { \
    int32_t arg0, arg1; \
    int32_t product; \
    product = EGSMathFIXMul((first), WORD(collision, offset)); \
    arg0 = (normal)[1]; \
    arg1 = WORD(collision, offset); \
    work.scaled[0] = product; \
    work.scaled[1] = EGSMathFIXMul(arg0, arg1); \
    work.scaled[2] = EGSMathFIXMul((normal)[2], WORD(collision, offset)); \
} while (0)
#define DOT_LOCALS register int32_t y __asm__("$17"); int32_t x, z;
#define DOT(out, lhs, rhs) do { \
    int32_t first; \
    DOT_LOCALS \
    first = (lhs)[0]; \
    x = EGSMathFIXMul(first, (rhs)[0]); \
    y = EGSMathFIXMul((lhs)[1], (rhs)[1]); \
    z = EGSMathFIXMul((lhs)[2], (rhs)[2]); \
    (out) = x + y + z; \
} while (0)
#define PROJECT3(dst, normal, source, slot) do { \
    int32_t dot, factor; \
    int32_t lane, secondLane, secondFactor; \
    int32_t firstResult; \
    DOT(dot, source, normal); \
    lane = (normal)[0]; \
    factor = dot; \
    (slot) = factor; \
    firstResult = EGSMathFIXMul(lane, factor); \
    secondLane = (normal)[1]; \
    secondFactor = (slot); \
    (dst)[0] = firstResult; \
    (dst)[1] = EGSMathFIXMul(secondLane, secondFactor); \
    (dst)[2] = EGSMathFIXMul((normal)[2], slot); \
} while (0)
#define ADD_SURFACE(out, slotA, slotB) do { \
    int32_t addX, addY, addZ; \
    addX = work.addX; \
    if (addX) { \
        addZ = work.addZ; \
        if (addZ) { \
            (out)[0] += work.surface[0]; \
            (out)[2] += work.surface[2]; \
            goto added##slotA; \
        } \
        PROJECT3(work.scaled, work.lateral, work.surface, work.slotA); \
    } else { \
        PROJECT3(work.scaled, work.forward, work.surface, work.slotB); \
    } \
    ADD3(out, work.scaled); \
added##slotA: \
    addY = work.addY; \
    if (addY) \
        (out)[1] += work.surface[1]; \
} while (0)

    transform = PTR(gobj, 12);
    velocity = velocityOut;
    scale = WORD(transform, 288);
    collision = PTR(transform, 352);
    force = forceOut;
    velocity[0] = 0;
    velocity[1] = 0;
    velocity[2] = 0;
    force[0] = 0;
    force[1] = 0;
    force[2] = 0;
    if (detector == PTR(collision, 288)) {
        uint8_t *rotation = PTR(PTR(gobj, 8), 12);
        int32_t x, y, z;
        x = HALF(rotation, 4);
        work.forward[0] = x;
        y = HALF(rotation, 10);
        x = -x;
        work.forward[1] = y;
        z = HALF(rotation, 16);
        y = -y;
        work.forward[1] = y;
        work.lateral[1] = 0;
        work.lateral[2] = x;
        work.forward[2] = z;
        work.lateral[0] = z;

        if (WORD(collision, 4) & 4) {
            if (WORD(collision, 8)) {
                SCALE_CONTACT(z, work.lateral, 8);
                ADD3(force, work.scaled);
            }
            if (WORD(collision, 16)) {
                SCALE_CONTACT(work.forward[0], work.forward, 16);
                ADD3(force, work.scaled);
            }
            force[1] += WORD(collision, 12);
        } else {
            *(PushVector *)force = *(PushVector *)(collision + 8);
        }
        *(PushVector *)velocity = *(PushVector *)force;

        if (scale != 4096 && scale) {
            velocity[0] = EGSMathFIXDiv(velocity[0], scale);
            velocity[1] = EGSMathFIXDiv(velocity[1], scale);
            velocity[2] = EGSMathFIXDiv(velocity[2], scale);
        }
        {
            register int32_t addX __asm__("$2"), addY, addZ;
            work.addX = addX = !((int8_t *)collision)[284];
            {
                register int32_t raw __asm__("$3") = ((int8_t *)collision)[285];
                HOLD(raw);
                work.addY = addY = !raw;
            }
            addZ = !((int8_t *)collision)[286];
            work.addZ = addZ;
            if (addX)
                goto addSurface;
            addX = addY;
            if (addX)
                goto addSurface;
            addX = addZ;
            if (!addX)
                goto strafe;
addSurface:
            surface = PTR(collision, 288);
            *(PushVector *)work.surface = *(PushVector *)(surface + 144);
            ADD_SURFACE(force, forceLateral, forceForward);
            if (scale != 4096 && scale)
                SCALE3(force, force, scale);
            if (force[1] <= 0)
                force[1] = 0;

            surface = PTR(collision, 288);
            *(PushVector *)work.surface = *(PushVector *)(surface + 80);
            ADD_SURFACE(velocity, velocityLateral, velocityForward);
            if (velocity[1] <= 0)
                velocity[1] = 0;
        }
    }

strafe:
#undef DOT_LOCALS
#define DOT_LOCALS int32_t x, y, z;
    {
        PushDirection *input;
        uint8_t *rotation;
        register int32_t clear __asm__("$5");
        int32_t pureStrafe = (uint8_t)JoystickGobjIsInPureStrafeAndDefaultCASModeAndNotCollidingWithWall(gobj);
        input = &work.input;
        if (!pureStrafe)
            goto done;

        rotation = PTR(gobj, 32);
        rotation = PTR(rotation, 248);
        __asm__("" : : "r"(rotation) : "$5");
        clear = 0;
        HOLD(clear);
        do {
            int32_t v0 = WORD(rotation, 64);
            register int32_t v1 __asm__("$6") = WORD(rotation, 68);
            register int32_t v2 __asm__("$7") = WORD(rotation, 72);
            register int32_t v3 __asm__("$8") = WORD(rotation, 76);
            work.motion[0] = v0;
            work.motion[1] = v1;
            work.motion[2] = v2;
            work.motion[3] = v3;
        } while (0);
        {
            int32_t bytes = sizeof(work.input);
            HOLD(bytes);
            work.motion[2] = 0;
            work.motion[0] = 0;
            pushMemClear(input, clear, bytes);
        }
        work.input.halfwords[0] = work.motion[0];
        work.input.halfwords[1] = work.motion[1];
        work.input.halfwords[2] = work.motion[2];
        work.angles = work.input.angles;
        pushRotation(&work.angles, work.result.matrix);
        work.strafeNormal[0] = work.result.matrix[2];
        work.strafeNormal[1] = work.result.matrix[5];
        work.strafeNormal[2] = work.result.matrix[8];
        PROJECT3(work.result.projected, work.strafeNormal, force, work.forceDot);
        force[0] -= work.result.projected[0];
        force[1] -= work.result.projected[1];
        force[2] -= work.result.projected[2];
        PROJECT3(work.result.projected, work.strafeNormal, velocity, work.velocityDot);
        velocity[0] -= work.result.projected[0];
        velocity[1] -= work.result.projected[1];
        velocity[2] -= work.result.projected[2];
    }
done:
    return 1;
#undef ADD_SURFACE
#undef PROJECT3
#undef DOT
#undef SCALE_CONTACT
#undef SCALE3
#undef ADD3
#undef DOT_LOCALS
#undef HOLD
#undef PTR
#undef HALF
#undef WORD
}
