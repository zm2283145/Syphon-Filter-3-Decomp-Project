/* Adapted from SF2 src/recovered/bnr_obj_veh_crash.c, SF3ObjVehCrash.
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
typedef struct { int32_t x,y,z,pad; } SfSpVec;
extern uint8_t *gameObjectsInfo;
extern uint32_t *gGobjArray;
extern uint8_t gMultiPlayerFlag;
extern void MovementBasicInfoReset(uint32_t *, int32_t);
extern int32_t EGSMathFIXMul(int32_t, int32_t);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

/* The loader passes the base of OBJ_VEH in S7. */
#ifdef SF_PS1_MATCHING
register const uint8_t *module __asm__("$23");
#define VEH_REG(reg) __asm__(reg)
#else
extern const uint8_t *module;
#define VEH_REG(reg)
#endif

void SF3ObjVehCrash(uint8_t *obj, int32_t path, int32_t attackerId)
{
#define PTR(p,off) (*(uint8_t **)((p) + (off)))
#define WORD(p,off) (*(int32_t *)((p) + (off)))
#define ID (*(int16_t *)(obj + 2))
#define INFO(off) (*(int16_t *)(gameObjectsInfo + ID * 76 + (off)))
    typedef struct { int32_t lift, scale; } Impulse;
    extern uint8_t *gPlayerInfo[], *gPlayer2Info[];
    extern void SF3ObjVehSetDisplayMode(uint8_t *, int32_t);
    extern void SF3ObjVehHideParticleFire(uint8_t *);
    extern void SF3ObjVehDestroyNearby(uint8_t *, uint8_t *, int32_t *);
    extern void ObjectExplosion(int32_t *, int32_t, int32_t);
    extern uint8_t *ParticleFireShow(int16_t, int32_t *, int32_t, int32_t);
    extern int16_t SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void ObjectMedFireSndStart(uint8_t *);
    extern void ObjectHierarchialPartsProcessing(uint8_t *, int32_t, int32_t (*)(), void (*)());
    extern int32_t ObjectVehiclePartsCheck(uint8_t *, int32_t);
    extern void MovementAddGobj(uint8_t *);
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern int32_t rand(void);
    SfSpVec spin, position, origin;
    Impulse table[8];
    Impulse *impulse;
    int32_t source, index, bits, x, z, id;

    int32_t attacker;
    register int32_t sourceId VEH_REG("$6") = attackerId;

    (void)path;
    {
        uint8_t *frame = PTR(PTR(obj, 8), 12);
        int32_t y, z;
        int32_t first = WORD(frame, 20);
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(first), "=r"(sourceId) : "0"(first), "1"(sourceId));
#endif
        attacker = sourceId;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(attacker), "=r"(first) : "0"(attacker), "1"(first));
#endif
        position.x = first;
        y = WORD(frame, 24);
        position.y = y;
        z = WORD(frame, 28);
        position.y = -y;
        position.z = z;
    }
    obj[0] |= 128;
    SF3ObjVehSetDisplayMode(obj, 3);
    if (*(uint32_t *)(obj + 4) & 0xf00)
        SF3ObjVehHideParticleFire(obj);
    ObjectExplosion(&position.x, 4096, attacker);
    if (!(obj[1] & 128) && (INFO(74) & 2)) {
        SF3ObjVehDestroyNearby(gPlayerInfo[0], obj, &position.x);
        if (gMultiPlayerFlag)
            SF3ObjVehDestroyNearby(gPlayer2Info[0], obj, &position.x);
    }
    ParticleFireShow(ID, &position.x, 2730, 2);
    SysPlaySong(0, 13, obj, 0);
    source = INFO(72);
    if (source != -1) {
        uint8_t *other = (uint8_t *)(uintptr_t)gGobjArray[source];
        other[0] |= 64;
        ObjectMedFireSndStart(other);
    }
    {
        register uint8_t *parent VEH_REG("$4") = obj;
        int32_t (*check)() = ObjectVehiclePartsCheck;
        register const uint8_t *destroy VEH_REG("$7");
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(parent), "=r"(check) : "0"(parent), "1"(check));
#endif
        destroy = module;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(destroy) : "0"(destroy));
#endif
        destroy += 0xe28;  /* SF3ObjVehDestroy */
        ObjectHierarchialPartsProcessing(parent, attacker, check, (void (*)())destroy);
    }
    MovementAddGobj(obj);
    {
        uint32_t flags = obj[0];
        uint8_t *model = PTR(obj, 8);
        int32_t y, z;
        obj[0] = flags | 8;
        model = PTR(model, 12);
        origin.x = WORD(model, 20);
        y = WORD(model, 24);
        origin.y = y;
        z = WORD(model, 28);
        origin.y = -y;
        origin.z = z;
        *(SfSpVec *)(PTR(obj, 12) + 64) = origin;
    }
    ObjectRemoveAndIgnoreBulletHoles(obj);
    {
        register uint8_t *parent VEH_REG("$4") = obj;
        register const uint8_t *check VEH_REG("$6");
        register const uint8_t *clear VEH_REG("$7");
        check = module;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(check) : "0"(check));
#endif
        check += 0xd88;  /* SF3ObjVehModeAllowed */
        clear = module;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(clear) : "0"(clear));
#endif
        clear += 0xe08;  /* SF3ObjVehClearPartDamage */
        ObjectHierarchialPartsProcessing(parent, 0, (int32_t (*)())check, (void (*)())clear);
    }
    {
        register Impulse *dest VEH_REG("$7") = table;
        register const uint8_t *base VEH_REG("$6");
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(dest) : "0"(dest));
#endif
        base = module;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(base) : "0"(base));
#endif
        base += 0x2d68;
        {
            typedef struct { Impulse item[8]; } Impulses;
            *(Impulses *)dest = *(const Impulses *)base;
        }
    }
    MovementBasicInfoReset((uint32_t *)PTR(obj, 12), 0);
    MovementBasicInfoReset((uint32_t *)(PTR(obj, 12) + 128), 0);
    index = rand() & 3;
    /* SF3 always selects the second group of four impulses. */
    index += 4;
    {
        int32_t offset = index * sizeof(Impulse);
        uint8_t *base;
        base = (uint8_t *)table;
        impulse = (Impulse *)(base + offset);
    }
    spin.x = spin.z = 0;
    spin.y = impulse->lift;
    WORD(PTR(obj, 12), 112) += spin.x;
    WORD(PTR(obj, 12), 116) += spin.y;
    WORD(PTR(obj, 12), 120) += spin.z;
    bits = rand();
    x = (bits & 1) ? 1 : -1;
    z = (bits & 2) ? 1 : -1;
    spin.x = x * 2896;
    spin.y = 0;
    spin.z = z * 2896;
    {
        int32_t scaled = EGSMathFIXMul(spin.x, impulse->scale);
        int32_t factor = impulse->scale;
        spin.x = scaled;
        spin.y = EGSMathFIXMul(spin.y, factor);
    }
    spin.z = EGSMathFIXMul(spin.z, impulse->scale);
    PTR(obj, 12)[257] = 7;
    WORD(PTR(obj, 12), 240) += spin.x;
    WORD(PTR(obj, 12), 244) += spin.y;
    WORD(PTR(obj, 12), 248) += spin.z;
    id = ID;
    SysPostMessage(15, 4, id, id, 0, 0, 0, 0);
#undef INFO
#undef ID
#undef WORD
#undef PTR
}
