#include "sf3/recovered.h"

/* OBJ_FNPC.BNR module entry (fixed NPC gun emplacement), the SF3 form of SF2's
 * OBJ_FNPC_0000. The module keeps six per-object target slots, facing vectors,
 * heights and two alternating light sources in its own data; the module base is
 * reserved in $s7 throughout.
 *
 * FORCED: three constructs (see the FORCED comments below): the eight-byte
 * distance record, one integer-arithmetic record address and one empty asm
 * memory barrier. */
void SF3ObjFnpcDispatch(uint8_t *msg)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct { uint32_t state; uint8_t data[40]; } Light;
    typedef struct { uint32_t word[128]; } Slot;
    typedef struct {
        uint16_t flags;
        int8_t sound;
        uint8_t pad3[3];
        int16_t effect;
        unsigned :6, damage:10, :16;
        uint32_t padc, color;
        uint8_t rest[16];
    } Item;
    typedef struct { unsigned short weapon:6, :2; signed short skill:4; } Setup;
    typedef struct { signed int index:4; unsigned mode:4, team:1, radar:1, bonus:2, notified:1, miss:1, loop:1; } Bits;
    extern Slot OBJ_FNPC_D_1B80[];
    extern Vec OBJ_FNPC_D_2780[], OBJ_FNPC_D_27E0[];
    extern int16_t OBJ_FNPC_D_2840[];
    extern Light OBJ_FNPC_D_2850[];
    extern uint32_t gExeTick;
    extern int32_t npcList[];
    extern Item gWeaponInfo[];
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Info, *gLevData, *gLevData2;
    extern int32_t ObjectNightVisionGetState(void);
    extern int32_t NPCGetVisibilityDistance(int32_t);
    extern void EGSFrameSetOrientation(uint8_t *, void *, Vec *, void *);
    extern void EGSFrameUpdateHierarchy(uint8_t *);
    extern int32_t npcGetActive(int32_t, int32_t);
    extern uint32_t npcAreYouACop(uint8_t *);
    extern void TargetSetThreatLevel(int32_t);
    extern int32_t WeaponGetPlayerFireRate(int32_t);
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t *);
    extern void DamageGOBJ(int16_t, int16_t, int16_t, int16_t, int16_t);
    extern void DamageTerrain(int32_t, int32_t, int32_t, int32_t, int32_t);
    extern int rand(void);
    extern void TargetInitGobj(uint8_t *, void *, int32_t);
    extern int32_t CobjAddBulletCollisionBoxGobj(SfAddress, uint8_t, SfAddress, uint8_t);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectRadarAdd(int32_t);
    extern void ObjectRadarRemove(int32_t);
    extern void TargetAcquire(uint8_t *, int32_t);
    extern void LevelCreateGOBJ(int32_t, int32_t);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress *, SfAddress);
#define PTR(p, n) (*(uint8_t **)((p)+(n)))
#define W(p, n) (*(int32_t *)((p)+(n)))
#define H(p, n) (*(int16_t *)((p)+(n)))
#define AT(id) ((uint8_t *)(uintptr_t)gGobjArray[(id)])
#define ROW(id) ((id) * 76 + (uint8_t *)gameObjectsInfo)
#define ID H(obj, 2)
#define INFO ROW(ID)
#define FLAGS W(INFO, 40)
#define BITS (*(Bits *)(INFO+40))
#define SETUP (*(Setup *)(INFO+36))
#define ANIM(p) PTR(p, 8)
#define FRAME(p) PTR(ANIM(p), 12)
#define DATA PTR(obj, 20)
#define HEALTH(p) H(PTR(p, 24), 8)
#define LIGHT(i) (&OBJ_FNPC_D_2850[(i)])
#define ITEM gWeaponInfo[obj[0]]
#define PLAYER(id) ((id) == H(gPlayerInfo, 2) || (gMultiPlayerFlag && (id) == H(gPlayer2Info, 2)))
#define POS(v, p) {                         \
    uint8_t *frame = FRAME(p);             \
    (v).x = W(frame, 20);                   \
    (v).y = W(frame, 24);                   \
    (v).z = W(frame, 28);                   \
    (v).y = -(v).y;                        \
}
#define DIR(v, p) {                         \
    uint8_t *frame = FRAME(p);             \
    (v).x = H(frame, 4);                    \
    (v).y = H(frame, 10);                   \
    (v).z = H(frame, 16);                   \
    (v).y = -(v).y;                        \
}
#define NORMAL(v) GTEMath_VectorNormal((uint32_t *)&(v), (uint32_t *)&(v))
#define RESET_LIGHT() {                    \
    Light *light = LIGHT(0);               \
    if (W(DATA, 0xe4))                      \
        light++;                           \
    ANIM(link)[10] &= ~16;                 \
    W(ANIM(obj), 24) = 0;                   \
    ANIM(obj)[9] = 20;                     \
    EGSDisplayPointSourceOff(&light->state); \
}

    Vec target, position, point;
    /* FORCED: an eight-byte record for the distance (gives the distance its
     * declaration-time frame slot at +80 between point and aim; a plain int is
     * placed after the vectors). */
    struct { int32_t value, pad; } measure;
#define distance measure.value
    Vec aim, facing, secondary, delta, impact;
    uint8_t *obj = AT(W(msg, 8));
    uint8_t *link;
    int32_t sound = 0;
    int32_t turning = 0;
    uint32_t type;
    if (W(INFO, 48) < 0)
        return;
    link = obj;
    if (H(INFO, 72) >= 0)
        link = AT(H(INFO, 72));
    type = *(uint16_t *)msg;
    if (type == 9) {
        int32_t found;
        int32_t fixedTarget, current, changing;
        uint8_t *data;
        uint8_t *initialData;
        if (BITS.index < 0)
            return;
        found = 0;
        if (HEALTH(obj) <= 0)
            return;
        initialData = DATA;
        current = H(initialData, 0);
        POS(position, obj);
        changing = 0;
        data = initialData;
        if ((ANIM(link)[10]&16) && W(DATA, 0xe4) == (gExeTick&1))
            RESET_LIGHT();
        if ((FLAGS&1) != (gExeTick&1))
            goto schedule;
        fixedTarget = 0;
        if (H(INFO, 74) >= 0) {
            uint8_t *other = AT(H(INFO, 74));
            if (HEALTH(other) < 0) {
                H(INFO, 74) = -1;
                current = -1;
            } else if (other[38] != 2 || (W(PTR(other, 28), 0)&128)) {
                current = H(other, 2);
                fixedTarget = 1;
                H(data, 0) = current;
            }
        }
        if (current >= 0 && HEALTH(AT(current))>0) {
            uint8_t *actor = AT(current);
            if (ANIM(actor)) {
                POS(target, actor);
            } else {
                target.x = W(ROW(current), 24);
                target.y = W(ROW(current), 28);
                target.z = W(ROW(current), 32);
            }
            {
                uint8_t *frame = FRAME(obj);
                point.x = W(frame, 20);
                point.y = W(frame, 24);
                point.z = W(frame, 28);
                point.y = -point.y;
            }
            EGSGeometry_GetFuzzyDistancePoint2Point(&target.x, &point.x, &distance);
            /* Follow linked level records until the target is within range. */
            if (!ObjectNightVisionGetState() && distance < NPCGetVisibilityDistance(2)) {
                int32_t index = W(INFO, 48);
                while (index>0) {
                    int32_t range;
                    point.x = W(ROW(index), 24);
                    point.y = W(ROW(index), 28);
                    point.z = W(ROW(index), 32);
                    EGSGeometry_GetFuzzyDistancePoint2Point(&target.x, &point.x, &distance);
                    range = H(ROW(index), 74);
                    if (range > 1000)
                        range = 1000;
                    if (distance < (range<<5)) {
                        OBJ_FNPC_D_2840[BITS.index] = point.y;
                        found = 1;
                        break;
                    }
                    index = W(ROW(index), 48);
                }
            }
        }
        if (found) {
            int32_t slot;
            int32_t fields = FLAGS;
            uint8_t *other;
            int32_t time;
            W(data, 0x4c) = target.x;
            W(data, 0x50) = target.y;
            W(data, 0x54) = target.z;
            W(data, 0) |= 0x20000;
            W(data, 0) |= 0x100000;
            slot = (fields<<28)>>28;
            POS(aim, obj);
            aim.x = target.x - aim.x;
            aim.y = target.y - aim.y;
            aim.z = target.z - aim.z;
            NORMAL(aim);
            facing = OBJ_FNPC_D_2780[slot];
            delta.x = aim.x - facing.x;
            delta.z = aim.z - facing.z;
            other = 0;
            if (H(INFO, 72)<0) {
                delta.y = aim.y - facing.y;
            } else {
                other = AT(H(INFO, 72));
                secondary = OBJ_FNPC_D_27E0[slot];
                delta.y = aim.y - secondary.y;
            }
            /* Limit the change in facing per update. */
            if (delta.x*delta.x + delta.y*delta.y + delta.z*delta.z > 65536) {
                NORMAL(delta);
                changing = 1;
                delta.x >>= 4;
                delta.y >>= 4;
                delta.z >>= 4;
            }
            facing.x += delta.x;
            facing.z += delta.z;
            if (!other) {
                facing.y += delta.y;
                EGSFrameSetOrientation(FRAME(obj), 0, &facing, 0);
            } else {
                secondary.x = facing.x;
                secondary.z = facing.z;
                secondary.y += delta.y;
                EGSFrameSetOrientation(FRAME(other), 0, &secondary, 0);
                EGSFrameSetOrientation(FRAME(obj), 0, &facing, 0);
                EGSFrameUpdateHierarchy(FRAME(obj));
                OBJ_FNPC_D_27E0[slot] = secondary;
            }
            if (delta.x && delta.z)
                turning = 1;
            OBJ_FNPC_D_2780[slot] = facing;
            W(data, 0x6c) = -facing.x;
            W(data, 0x70) = -facing.y;
            W(data, 0x74) = -facing.z;
            if (H(data, 0x3e)<0 || current != H(data, 0x40)) {
                W(DATA, 0xdc) = gExeTick;
                H(data, 0x40) = current;
            }
            time = (gExeTick - W(DATA, 0xdc))>>2;
            if (time>128)
                time = 128;
            H(data, 0x3e) = time * (H(gLevData, 76) + (int8_t)obj[1]);
            if (BITS.bonus && (W(DATA, 0)&0x20000))
                H(DATA, 0x3e) += 56 + ((BITS.bonus-1)<<5);
            {
                int32_t source = ID;
                int32_t flags = W(ROW(source), 40);
                
                if (!(flags & 0x1000)) {

                    SysPostMessage(1, 2, 0xffff, 0xffff, 0xe0000|(uint16_t)source, 0, 0, 0);
                    FLAGS |= 0x1000;
                }
            }
        } else {
            W(data, 0) &= ~0x100000;
            H(data, 0x3e) = -1;
            if (!fixedTarget) {
                int32_t candidate, first;
                uint8_t *actor;
                npcGetActive(H(DATA, 0x42), -1);
                first = candidate = npcGetActive(-1, 11);
                do {
                    int32_t enemy = 0;
                    if (candidate < 0) {
                        npcGetActive(0, -1);
                        candidate = H(gPlayerInfo, 2);
                    }
                    actor = AT(candidate);
                    if (HEALTH(actor)>0) {
                        if (ROW(candidate)[42] == 24)
                            enemy = (FLAGS&0x100) != (W(ROW(candidate), 40)&0x100);
                        else {
                            if (PLAYER(candidate))
                                enemy = 1;
                            else
                                enemy = npcAreYouACop(actor);
                            if (FLAGS&0x100)
                                enemy = !enemy;
                        }
                        if (enemy) {
                            H(data, 0) = candidate;
                            break;
                        }
                    }
                    candidate = npcGetActive(-1, 11);
                } while (candidate != first);
                H(DATA, 0x42) = npcGetActive(-1, -1);
            }
        }
        if ((FLAGS&0xf0) == 16)
            H(DATA, 0x3e) = -1;
        TargetSetThreatLevel(ID);
        if (gExeTick>(uint32_t)W(obj, 4)) {
            if (!changing && (FLAGS&0xf0) != 16) {
                if (W(DATA, 0xe0)>0) {
                    Light *available = LIGHT(0);
                    if (gExeTick&1)
                        available++;
                    if (!available->state) {
                        Light *light;
                        int32_t index;
                        W(obj, 4) = gExeTick + WeaponGetPlayerFireRate(obj[0]);
                        SysPlaySong(1, ITEM.sound, (int32_t)obj, 0);
                        if (obj[0] == 26)
                            sound = 1;
                        ANIM(link)[10] |= 16;
                        W(ANIM(obj), 24) = 0;
                        ANIM(obj)[9] = 28;
                        SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)ID|0xf0000, 0, 0, 0);
                        index = gExeTick&1;
                        if (WeaponGetPlayerFireRate(obj[0])<2)
                            index = !index;
                        W(DATA, 0xe4) = index;
                        light = LIGHT(index);
                        EGSDisplayPointSourceFrame(&light->state, (SfAddress)FRAME(obj));
                        EGSDisplayPointSourceParams((uint8_t *)light, 400, ITEM.color);
                        EGSDisplayPointSourceOn(&light->state);
                        if (H(data, 0x3e)>120 && !(FLAGS&0x2000) && obj[0] != 24) {
                            int32_t amount, result;
                            H(data, 0x3e) = 120;
                            H(data, 0) = current;
                            result = ITEM.damage == 1022 ? -2 : ITEM.damage;
                            DamageGOBJ(ID, ID, current, result, ITEM.effect);
                        } else {
                            if (PLAYER(current)) {
                                impact.y = OBJ_FNPC_D_2840[BITS.index];
                                impact.x = W(data, 0x4c)+(rand()&63)-32;
                                impact.z = W(data, 0x54)+(rand()&63)-32;
                            } else if (current < 0 || ANIM(AT(current))) {
                                impact.x = W(data, 0x4c)-(W(data, 0x6c)>>1)+(rand()&63)-32;
                                impact.y = W(data, 0x50)-(W(data, 0x70)>>1);
                                impact.z = W(data, 0x54)-(W(data, 0x74)>>1)+(rand()&63)-32;
                            } else {
                                impact = *(Vec *)(data+0x4c);
                            }
                            DamageTerrain(ID, (int32_t)&impact, (int32_t)(data+0x6c), (int32_t)(data+0x6c), gLevData2[19]);
                        }
                        W(DATA, 0xe0)--;
                        if (!W(DATA, 0xe0)) {
                            W(obj, 4) = gExeTick + WeaponGetPlayerFireRate(obj[0]);
                            if ((FLAGS&0xf0) != 32 && (FLAGS&0xf0) != 48)
                                W(obj, 4) += ((rand()&31)+20)>>gLevData2[20];
                        }
                    }
                } else if (H(data, 0x3e)>40 || ((FLAGS&0xf0) == 48 && found)) {
                    int32_t count = 3;
                    if (!(W((uint8_t *)&ITEM, 0)&7)) count = 1;
                    W(DATA, 0xe0) = count*((rand()&3)+1);
                }
            }
            if (obj[0] == 26) {
                if (!(FLAGS&0x4000)) {
                    if (sound || turning)
                        FLAGS |= 0x4000;
                } else if (!turning && (!sound || !W(DATA, 0xe0)))
                    FLAGS &= ~0x4000;
            }
        }
    schedule:
        SysPostMessage(9, 4, ID, ID, 0, 0, 0, 0);
    } else if (type == 5 || type == 16) {
        int32_t slot = -1;
        int32_t i;
        uint8_t *data;
        /* The last six NPC entries are available to this module. */
        for (i = 0; i < 6; i++) {
            if (npcList[i+5]<0) {
                slot = i;
                BITS.index = i;
                npcList[i+5] = ID;
                break;
            }
        }
        if (slot<0)
            return;
        if (HEALTH(obj) <= 0)
            return;
        TargetInitGobj(obj, &OBJ_FNPC_D_1B80[slot], 0);
        W(DATA, 0) &= ~0x10000;
        W(obj, 4) = gExeTick;
        H(DATA, 0x42) = 0;
        H(DATA, 0) = -1;
        H(DATA, 0x40) = -1;
        H(DATA, 0x3e) = -1;
        W(DATA, 0xe0) = 0;
        CobjAddBulletCollisionBoxGobj((SfAddress)obj, 1, 0, 0);
        W(DATA, 0) |= 0x80000;
        W(DATA, 0) &= ~0x100000;
        ObjectRadarAdd(ID);
        FLAGS |= 0x200;
        FLAGS &= ~0x1000;
        SysPostMessage(9, 4, ID, ID, 0, 0, 0, 0);
        data = DATA;
        POS(point, obj);
        {
            /* FORCED: integer arithmetic for this record address (retail adds
             * the table base second; the pointer form swaps the addu operands). */
            uint8_t *reference = (uint8_t *)((uint32_t)W(INFO, 48) * 76 + (uintptr_t)gameObjectsInfo);
            aim.x = W(reference, 24);
            aim.y = W(reference, 28);
            aim.z = W(reference, 32);
        }
        point.x = aim.x-point.x;
        point.z = aim.z-point.z;
        if (H(INFO, 72)<0)
            point.y = aim.y-point.y;
        else {
            DIR(facing, obj);
            point.y = facing.y;
            {
                Vec *out = &OBJ_FNPC_D_27E0[slot];
                DIR(*out, link);
            }
        }
        NORMAL(point);
        EGSFrameSetOrientation(FRAME(obj), 0, &point, 0);
        OBJ_FNPC_D_2780[slot] = point;
        W(data, 0x4c) = aim.x;
        W(data, 0x50) = aim.y;
        W(data, 0x54) = aim.z;
        W(data, 0x6c) = -point.x;
        W(data, 0x70) = -point.y;
        W(data, 0x74) = -point.z;
        OBJ_FNPC_D_2840[slot] = aim.y;
    } else if (type == 4 || type == 17) {
        if (BITS.index<0)
            return;
        if (ANIM(link)[10]&16)
            RESET_LIGHT();
        CobjRemoveBulletCollisionBoxGobj(obj);
        if (FLAGS&0x200)
            ObjectRadarRemove(ID);
        {
            int32_t *list = npcList;
            int32_t *entry;
            if (PTR(obj, 28))
                entry = &list[(W(PTR(obj, 28), 12)<<20)>>28];
            else
                entry = &list[BITS.index+5];
            *entry = -1;
        }
        FLAGS |= 15;
        if (ID == H(PTR(gPlayerInfo, 20), 0)) {
            /* FORCED: empty asm memory barrier; retail reloads gPlayerInfo for
             * the call instead of reusing the value loaded for the compare. */
            __asm__("" : : : "memory");
            TargetAcquire(gPlayerInfo, 2);
        }
        DATA = 0;
    } else if (type == 12) {
        if (BITS.index<0 || HEALTH(obj) >= 0)
            return;
        if (ANIM(link)[10]&16) {
            ANIM(link)[10] &= ~16;
            W(ANIM(obj), 24) = 0;
            ANIM(obj)[9] = 20;
            EGSDisplayPointSourceOff(&LIGHT(W(DATA, 0xe4))->state);
        }
        if (FLAGS&0x200)
            ObjectRadarRemove(ID);
        H(DATA, 0x3e) = -1;
        TargetSetThreatLevel(ID);
        SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)ID|0x70000, 0, 0, 0);
    } else if (type == 2) {
        obj[0] = SETUP.weapon;
        obj[1] = SETUP.skill;
        W(INFO, 36) = 0;
        LevelCreateGOBJ(ID, 0);
        W(ANIM(obj), 24) = 0;
        ANIM(obj)[9] = 20;
        if (H(INFO, 72) >= 0) {
            uint8_t *other = AT(H(INFO, 72));
            GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress *)(ANIM(obj)+12), 0);
            LevelCreateGOBJ(H(other, 2), 0);
            W(ANIM(other), 24) = 0;
            ANIM(other)[9] = 20;
            GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX((SfAddress *)(ANIM(other)+12), (SfAddress)FRAME(obj));
        }
        H(INFO, 74) = -1;
        EGSDisplayPointSourceInit((uint8_t *)LIGHT(0));
        EGSDisplayPointSourceInit((uint8_t *)LIGHT(1));
        FLAGS &= ~0x100;
        if (DATA)
            H(DATA, 0) = -1;
    }
#undef distance
#undef RESET_LIGHT
#undef NORMAL
#undef DIR
#undef POS
#undef PLAYER
#undef ITEM
#undef LIGHT
#undef HEALTH
#undef DATA
#undef FRAME
#undef ANIM
#undef BITS
#undef FLAGS
#undef INFO
#undef ID
#undef ROW
#undef AT
#undef H
#undef W
#undef PTR
}
