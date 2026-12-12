/* Adapted from SF2 src/recovered/bnr_obj_veh_drive.c, OBJ_VEH_1358.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include <stdint.h>

#ifdef SF_PS1_MATCHING
#define VEH_REG(reg) __asm__(reg)
#else
#define VEH_REG(reg)
#endif

typedef struct { int32_t x, y, z, pad; } SfSpVec;
typedef struct { SfSpVec point, normal; } SfSpPlane;
typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfSpMatrix;
extern int32_t GTEMath_VectorNormal(const uint32_t *, uint32_t *);
extern int32_t EGSMathFIXMul(int32_t, int32_t);
extern int32_t rsin(int32_t);
extern int32_t ratan2(int32_t, int32_t);
#include <stddef.h>
extern void *memset(void *, int, size_t);

/* Follow a path segment, damping pitch and reporting approach and stop.
 * Register bindings and empty barriers preserve the PSY-Q scheduling.
 * $s7 is the heap module base and stays reserved across all calls. */
int32_t SF3ObjVehDrive(uint8_t *object, int32_t kind, uint32_t options, void *unused,
                     int32_t mode, int32_t action, int32_t startIndex, int32_t endIndex,
                     uint8_t *reached, uint8_t *done, int32_t threshold)
{
    typedef struct { int16_t x, y, z, pad; } Point;
    typedef struct { int32_t count; Point *points; } Path;
    typedef struct { int16_t x, y, z, pad; } Angles;
    typedef SfSpVec Vec;
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, Path **);
    extern int32_t EGSMath_VectorModulus(void *, int32_t *);
    extern void SF3ObjVehStartSoundCheck(void *, int32_t, int32_t);
    extern void EGSGeometryFIX_VectorGetAngleFromXZPlane(Vec *, Vec *);
    extern void RotMatrixYXZ(Angles *, SfSpMatrix *);
    extern void EGSGeometry_PointProjectOnPlane(Vec *, SfSpPlane *, Vec *);
    extern void EGSFrameSetRotationMatrix(void *, void *, SfSpMatrix *);
    extern void GameSysRequestMove(uint8_t *);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    Vec start, end, unit, angles;
    SfSpMatrix matrix;
    Vec position, size;
    struct { int32_t count; Path *path; } pathInfo;
#define path pathInfo.path
#define countOut pathInfo.count
    Vec initial, distance;
    struct { int32_t along, pad; } projection;
#define along projection.along
    Vec velocity;
    struct { int32_t speed, pad; } magnitude;
#define speed magnitude.speed
    Vec front;
    struct { int32_t dot, pad; } alignment;
#define dot alignment.dot
    union { Vec projected; struct { Angles rotation, temp; } angle; } output;
    SfSpPlane plane;
    Vec delta;
    struct { int32_t kind, pad; } saved;
#define pathKind saved.kind
    int32_t from;
    int32_t divisor;
    register int32_t first VEH_REG("$16");
    register int32_t last VEH_REG("$17");
    uint8_t *obj = object;
    uint32_t flags = options;
    uint8_t *movement;
    uint8_t *frame;
    int32_t fast;
    uint8_t reverse;
    int32_t to;
    int32_t cutoff;
    int32_t next;
    int32_t accel;
    int32_t x, y, z, offset, sizeY, ticks;
    int32_t limit;
    Vec *bounds;
#define PTR(p,n) (*(uint8_t **)((p)+(n)))
#define W(p,n) (*(int32_t *)((p)+(n)))
#define S(p,n) (*(int16_t *)((p)+(n)))
#define V(p,n) (*(Vec *)((p)+(n)))
#define MOVE PTR(obj, 12)
#define GEAR ((*(uint32_t *)(obj+4) & 0xff0000) >> 16)
#define SET_GEAR(v) (*(uint32_t *)(obj+4) = (*(uint32_t *)(obj+4) & ~0xff0000u) | (((v)<<16)&0xff0000u))
#define GETPOS(v) do {                                \
    (v).x = W(frame, 20);                             \
    (v).y = W(frame, 24);                             \
    (v).z = W(frame, 28);                             \
    (v).y = -(v).y;                                   \
} while(0)
#define SIGN(v) ((v)>0 ? 1 : (v)>>31)
#ifdef SF_PS1_MATCHING
    __asm__("" : : "r"(flags), "r"(obj));
#endif
    (void)unused;
    (void)mode;
    pathKind = kind;

    {
        register int32_t id VEH_REG("$4") = S(obj,2);
        first = startIndex;
        last = endIndex;
        path = 0;
        movement = MOVE;
        LevelGetPathInfo(id, &countOut, &path);
    }
    {
        register int32_t missing VEH_REG("$3");
        int32_t mask;
        uint8_t *anim;
        first = (int16_t)first;
        missing = -1;
        mask = -(first != -1);
        first &= mask;
        last = (uint32_t)last << 16;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(last), "=r"(first) : "0"(last), "1"(first));
#endif
        from = first;
#ifdef SF_PS1_MATCHING
        __asm__("" : : "r"(from));
#endif
        anim = PTR(obj,8);
        frame = PTR(anim,12);
        last >>= 16;
        to = last == missing ? path->count - 1 : last;
    }
    if (W(movement,0x124) == from) {
        GETPOS(initial);
        (void)initial;
        W(MOVE,0x80) = 0;
        W(MOVE,0x84) = 0;
        W(MOVE,0x88) = 0;
        W(movement,0x124)++;
    }
    {
        int32_t firstX = W(frame,20);
        Path *route = path;
        position.x = firstX;
        position.y = W(frame,24);
        position.z = W(frame,28);
        position.y = -position.y;
        end.x = route->points[to].x;
        end.y = route->points[to].y;
        end.z = route->points[to].z;
        start.x = route->points[from].x;
        start.y = route->points[from].y;
        start.z = route->points[from].z;
    }
    unit.x = end.x - start.x;
    unit.y = end.y - start.y;
    unit.z = end.z - start.z;
    GTEMath_VectorNormal((uint32_t *)&unit, (uint32_t *)&unit);
    distance.x = end.x - position.x;
    distance.y = end.y - position.y;
    distance.z = end.z - position.z;
    x = EGSMathFIXMul(distance.x, unit.x);
    y = EGSMathFIXMul(distance.y, unit.y);
    z = EGSMathFIXMul(distance.z, unit.z);

    bounds = *(Vec **)(PTR(obj,8)+16);
    size.x = bounds[1].x - bounds[0].x;
    size.y = bounds[1].y - bounds[0].y;
    size.z = bounds[1].z - bounds[0].z;
    along = x+y+z;
    limit = W(movement,0x140) << 12;
    velocity = V(MOVE,0x70);
    EGSMath_VectorModulus(&velocity,&speed);
    /* SF3 selects fast mode unconditionally. Retail still contains the
     * slower braking calculation behind the branch at OBJ_VEH +0x19B0. */
    fast = 1;
#ifdef SF_PS1_MATCHING
    __asm__("" : "=r"(fast) : "0"(fast));
#endif
    if (!fast) {
        int32_t scale = 11;
#ifdef SF_PS1_MATCHING
        __asm__("" : : "r"(flags) : "$19", "$22");
#endif
        scale = limit * scale;
        divisor = 12;
        cutoff = scale / 8192;
    } else {
        divisor = 1;
        cutoff = 0;
    }

    if ((along < cutoff || along <= 0) && action != 2) {
        uint32_t gear;

        next = speed - (W(movement,0x140)<<12)/divisor;
        {
            int32_t clamped = speed;
            if (next < clamped)
                clamped = next;
            next = clamped;
        }
        {
            int32_t positive = next > 0;
            next &= -positive;
        }
        accel = next - speed;
        gear = GEAR;
        if (gear) {
            if (gear==3)
                SF3ObjVehStartSoundCheck(obj,pathKind,flags);
            {
                uint32_t old = *(uint32_t *)(obj+4);
                register uint32_t clear VEH_REG("$5") = ~0xff0000u;
                register uint32_t lowered VEH_REG("$2") = old & 0xff0000u;
                old &= clear;
                lowered = (lowered - 0x10000) & 0xff0000u;
                old |= lowered;
                *(uint32_t *)(obj+4) = old;
            }
        }
    } else {
        int32_t top = W(movement,0x140) << 12;
        accel = top - speed;
        if (flags & 2) {
            register int32_t requested VEH_REG("$3") = accel;
            if (top < requested)
                requested = top;
            accel = requested;
        } else {
            int32_t requested = accel;
            if (top/60 < requested)
                requested = top/60;
            accel = requested;
        }
        next = speed + accel;
        if (!(obj[0] & 128)) {
            if (GEAR<16 && !(flags&4)) {
                uint32_t raised = GEAR+1;
                SET_GEAR(raised);
                if (GEAR==16)
                    obj[0] |= 128;
            }
        } else if (GEAR >= 4) {
            uint32_t lowered = GEAR-1;
            SET_GEAR(lowered);
        }
    }
    {
        int32_t pitch, rate, previous, step;
        int32_t signPitch;
        register int32_t signRate VEH_REG("$2");
        int32_t force;
        rate = W(MOVE,0xa0);
        pitch = W(MOVE,0x80);
        front.x = S(frame,4);
        front.y = S(frame,10);
        front.z = S(frame,16);
        front.y = -front.y;
        dot = front.x*unit.x + front.y*unit.y + front.z*unit.z;
        reverse = dot < 0;

        force = (-7 * accel)/8;
        if (reverse)
            force = -force;
        force += -((pitch<<12)+rate+force)/4;
        previous = force;
        force += -(rate + force)/64;
        if (!force)
        {
            int32_t sign = SIGN(previous);
            force = sign;
        }
        rate = (W(MOVE,0xa0) += force);
        step = rate/4096;
        {
            int32_t sign = SIGN(pitch);
            signPitch = sign;
        }
        {
            register int32_t sign VEH_REG("$2") = SIGN(rate);
            signRate = sign;
        }
        if (!step && pitch && signRate != signPitch)
            step = signRate;
        W(MOVE,0x80) += step;
    }
    angles.y = ratan2(unit.x, unit.z);
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&unit,&angles);
    angles.z = 0;
    if (reverse)
        angles.y = -angles.y;
    angles.x = W(MOVE,0x80);
    memset(&output.angle.temp,0,8);
    output.angle.temp.x = angles.x;
    output.angle.temp.y = angles.y;
    output.angle.temp.z = angles.z;
    output.angle.rotation = output.angle.temp;
    RotMatrixYXZ(&output.angle.rotation,&matrix);
    V(MOVE,0xc0) = V(MOVE,0x80) = angles;
    {
        int32_t largest = size.y;
        int32_t depth = size.z;
        register int32_t width VEH_REG("$5") = size.x;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(largest), "=r"(depth), "=r"(width) : "0"(largest), "1"(depth), "2"(width));
#endif
        sizeY = width;
        if (largest < depth)
            largest = depth;
        if (sizeY < largest)
            sizeY = largest;
    }
    {
        register int32_t product VEH_REG("$2");
        if (rsin(angles.x)>=0) {
            product = sizeY * rsin(angles.x);
        } else {
            product = sizeY * -rsin(angles.x);
        }

        offset = product / 2;
    }
    offset /= 8;
    offset /= 4096;
    plane.point = position;
    plane.normal = unit;
    EGSGeometry_PointProjectOnPlane(&end,&plane,&output.projected);
    offset = output.projected.y + offset - position.y;
    delta.x = EGSMathFIXMul(unit.x,next);
    delta.y = EGSMathFIXMul(unit.y,next);
    delta.z = EGSMathFIXMul(unit.z,next);
    V(MOVE,0x70) = delta;
    delta.x /= 4096;
    delta.y /= 4096;
    delta.z /= 4096;
    delta.y = offset;
    V(movement,0x144) = delta;
    EGSFrameSetRotationMatrix(frame,0,&matrix);
    GameSysRequestMove(obj);
    *reached = 0;
    *done = 0;
    if (action==2 && along<=0) {
        *reached = 1;
        *done = 1;
        PathSetPositionToPoint(obj,from);
        return 1;
    }
    {
        int32_t top = W(movement,0x140)<<12;
        if (along > cutoff) {
            ticks = ((along-cutoff)<<12)/top;
            ticks += divisor;
        } else if (speed)
            ticks = ((along<<13)/speed)/4096 + 1;
        else
            ticks = 0;
    }
    if ((along<=cutoff && !speed) || threshold >= ticks)
        *reached = 1;
    if (along<=cutoff && !speed) {
        int32_t rate = W(MOVE,0xa0);
        if (rate<0) rate = -rate;
        if (rate<922) {
            int32_t pitch = W(MOVE,0x80);
            if (pitch<0) pitch = -pitch;
            if (pitch<2) {
                *done = 1;
                W(MOVE,0xa0) = 0;
                W(MOVE,0xa4) = 0;
                W(MOVE,0xa8) = 0;
            }
        }
    }
    return 1;
#undef pathKind
#undef countOut
#undef path
#undef along
#undef speed
#undef dot
#undef SIGN
#undef GETPOS
#undef SET_GEAR
#undef GEAR
#undef MOVE
#undef V
#undef S
#undef W
#undef PTR
}
