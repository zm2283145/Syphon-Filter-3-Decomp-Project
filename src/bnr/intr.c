/* SF3 unit: obj_intr_dispatch | SF3ObjIntrDispatch */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* OBJ_INTR.BNR module entry (interactive objects: switches, pickups, charges).
 * Message dispatcher; the module base is reserved in $s7. SF3 form of SF2's
 * OBJ_INTR_0000 with the charge kinds 11/107 (message 6 places the next charge
 * at the player, message 27 sets them off) and the SF3 message-19 sequence.
 * The player action record fields (count/cursor/placed/time of records A and B at 0x80121D5C/0x80121D68)
 * are declared as separate scalars because the code addresses each as its own symbol (plain-symbol %lo form).
 * FORCED (1): the position pointer local 'pp' in message 6 (see the comment there). */
typedef struct {
    int16_t id;
    int16_t count;
    int16_t cursor;
    int16_t placed;
    uint32_t time;
} IntrActionRecord;

static __inline__ int32_t IntrHasItem(int32_t bit, uint8_t *ptr)
{
    int offset = (uintptr_t)ptr & 3;
    if (offset) {
        bit += offset << 3;
        ptr = (uint8_t *)((uintptr_t)ptr & ~3);
    }
    {
        int word = bit >> 5;
        uint32_t mask = 1u << (bit & 31);
        return ((uint32_t *)ptr)[word] & mask;
    }
}

void SF3ObjIntrDispatch(uint8_t *msg)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct { uint8_t flags, item; int16_t id; } Gobj;
    typedef struct { uint16_t type, pad; int32_t actor, index, arg; uint16_t *out; } Msg;
    typedef struct { uint16_t flags; int8_t sound; uint8_t rest[33]; } Item;
    extern int16_t D_80121D5E, D_80121D60, D_80121D62, D_80121D6A, D_80121D6C;
    extern uint32_t D_80121D64, D_80121D70;
    extern char OBJ_INTR_D_14B0[];
    extern int16_t OBJ_INTR_D_14C8[], OBJ_INTR_D_1508[];
    extern int32_t OBJ_INTR_D_1528;
    extern uint8_t *gPlayerInfo, *gPlayer2Info, *gameObjectsModelInfo;
    extern int16_t gSysInfo;
    extern uint16_t displayFlags;
    extern int32_t npcList[];
    extern Item gWeaponInfo[];
    extern void (*gObjectInteractionCallback)(int32_t);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectRadarAdd(int32_t);
    extern void ObjectRadarRemove(int32_t);
    extern void ObjectSetBlinkingRadar(int32_t);
    extern void ObjectClearBlinkingRadar(int32_t);
    extern uint8_t UseStringAlreadyInList(int32_t, int32_t);
    extern void UseAddUseString(int32_t, uint8_t *, int32_t);
    extern void UseRemoveUseString(int32_t, int32_t);
    extern void UseLockedStringMsg(int32_t, int32_t, int32_t);
    extern void UseActionStringMsg(int32_t, int32_t, int32_t, int32_t);
    extern void UseObject(int32_t, uint8_t *);
    extern void ObjectIDGetPosition(int32_t, Vec *);
    extern void ObjectPlaySong(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, Vec *);
    extern void ObjectRefMultiSYSPOSTMSG4Ex(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void ObjectBeaconUpdate(uint8_t *, int32_t);
    extern void ObjectElectronicDestruction(uint8_t *, int32_t);
    extern void EGSAnimShowDetailDef(uint8_t *);
    extern void EGSDisplayRemoveDamage(uint8_t *);
    extern void EGSDisplayAddAnim(uint8_t *, uint8_t *);
    extern void EGSDisplayDeleteAnim(uint8_t *, uint8_t *);
    extern void InterfaceMessage(int32_t, char *, int32_t);
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t *);
    extern void LevelCheckObjectives(uint8_t *, int32_t, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    extern void WeaponSetAmmo(uint8_t *, int32_t, int32_t);
    extern void WeaponSubRound(uint8_t *, int32_t);
    extern void WeaponFlameThrower(uint8_t *, int32_t);
    extern int32_t ssDistGobjToGobj(int32_t, int32_t);
    extern uint8_t **CollisionGobjGetFaceBelow(uint8_t *);
    extern void EGSFrameAddNode(uint8_t *, uint8_t *);
    extern void EGSFrameUpdateHierarchy(uint8_t *);
    extern void EGSFrameCreateWithNode(uint8_t *, int32_t);
    extern void DamageExplosion(int32_t, Vec *, int32_t);
    extern void INTERACTObjInit(uint8_t *, int32_t, int32_t);
    extern void SF3ObjIntrPostUse(uint8_t *, uint8_t *);
    extern int rand(void);
#define PTR(p, n) (*(uint8_t **)((p)+(n)))
#define W(p, n) (*(int32_t *)((p)+(n)))
#define H(p, n) (*(int16_t *)((p)+(n)))
#define AT(index) ((uint8_t *)(uintptr_t)gGobjArray[index])
#define ID(o) (((Gobj *)(o))->id)
#define INDEX (((Msg *)msg)->index)
#define ACTOR (((Msg *)msg)->actor)
#define ARG (((Msg *)msg)->arg)
#define PLAYER(i) ((i) == ID(gPlayerInfo) || (gMultiPlayerFlag && (i) == ID(gPlayer2Info)))
#define ANIM PTR(obj, 8)
#define FRAME(o) PTR(PTR(o, 8), 12)
#define HEALTH(o) H(PTR(o, 24), 8)
#define INV(o) PTR(o, 32)
#define MODELS (*PTR(gameObjectsModelInfo + 20 * W(gameObjectsInfo + 76 * INDEX, 0), 4))
#define POS(v, o) {                         \
    uint8_t *frame = FRAME(o);              \
    (v).x = W(frame, 20);                   \
    (v).y = W(frame, 24);                   \
    (v).z = W(frame, 28);                   \
    (v).y = -(v).y;                         \
}
    uint8_t *obj = AT(INDEX);
    int32_t message = *(uint16_t *)msg;
    int32_t kind = gameObjectsInfo[76 * ID(obj) + 42];
    int32_t flags = H(gameObjectsInfo + 76 * ID(obj), 74);
    int32_t i;
    Vec pos, other;

    if (message == 5) {
        if (kind == 11 || kind == 107) {
            ObjectRadarAdd(ID(obj));
            if (kind == 11 || !obj[0])
                ObjectSetBlinkingRadar(ID(obj));
            CobjAddBulletCollisionBoxGobj(obj, 1, 0, 1);
            return;
        }
        if (!MODELS)
            return;
        CobjAddBulletCollisionBoxGobj(obj, 1, 0, (uint32_t)(kind - 11) < 2);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)obj, 1, 0, 1, 0);
        if ((obj[39] & 32) && !(obj[0] & 32))
            ObjectRadarAdd(ID(obj));
    } else if (message == 4) {
        if (kind == 11) {
            ObjectRadarRemove(ID(obj));
            ObjectClearBlinkingRadar(ID(obj));
            CobjRemoveBulletCollisionBoxGobj(obj);
            return;
        }
        if (!MODELS)
            return;
        CobjRemoveBulletCollisionBoxGobj(obj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)obj);
        if ((obj[39] & 32) && !(obj[0] & 32))
            ObjectRadarRemove(ID(obj));
    } else if (message == 16) {
        int32_t actor, action, style;
        if (obj[0] & 4)
            return;
        actor = ARG;
        obj[0] |= 4;
        if (obj[0] & 32)
            return;
        if (!(obj[0] & 16) || (obj[1] && IntrHasItem(obj[1], INV(AT(actor)) + 60))) {
            uint8_t *part;
            ObjectIDGetPosition(ID(obj), &pos);
            part = PTR(AT(actor), 12);
            other.x = H(part, 264);
            other.y = H(part, 266);
            other.z = H(part, 268);
            if (kind != 12) {
                if (kind != 119) {
                    if (pos.y < other.y + 64)
                        action = 34;
                    else
                        action = 18;
                } else
                    action = 27;
                style = 40;
            } else {
                action = 19;
                style = 38;
                OBJ_INTR_D_1528 = 0;
            }
            if (!UseStringAlreadyInList(actor, ID(obj))) {
                SysPostMessage(action, 4, ID(obj), actor, 0, 0, 0, 0);
                UseAddUseString(actor, obj, style);
            }
        } else
            UseLockedStringMsg(ARG, ID(obj), kind);
    } else if (message == 17) {
        int32_t actor;
        if (!(obj[0] & 4))
            return;
        actor = ARG;
        obj[0] &= ~4;
        if (obj[0] & 32)
            return;
        if (!(obj[0] & 16) || (obj[1] && IntrHasItem(obj[1], INV(AT(actor)) + 60))) {
            UseRemoveUseString(actor, ID(obj));
            SysPostMessage(23, 4, ID(obj), actor, 0, 0, 0, 0);
        }
    } else if (message == 19 && (gSysInfo == 5 || gSysInfo == 12)) {
        uint8_t *actor = AT(ACTOR);
        int32_t step = OBJ_INTR_D_1528;
        if (step == 0) {
            EGSDisplayDeleteAnim(*(uint8_t **)PTR(INV(actor), 248), PTR(actor, 8));
            InterfaceSetMode(0, 7);
            obj[0] |= 32;
            UseObject(ACTOR, obj);
            if (gObjectInteractionCallback)
                gObjectInteractionCallback(ID(obj));
        } else if (step == 24) {
            displayFlags |= 0x800;
            SysPlaySong(1, 7, 0, 0);
        } else if (step == 25) {
            displayFlags &= ~0x800;
        } else if (step == 32) {
            InterfaceSetMode(0, 1);
            OBJ_INTR_D_1528 = -1;
        } else if (step == -15) {
            EGSDisplayAddAnim(*(uint8_t **)PTR(INV(actor), 248), PTR(actor, 8));
            PTR(actor, 8)[8] &= ~16;
            SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)ID(obj) | 0xa0000, 0, 0, 0);
            LevelCheckObjectives(obj, kind, 0);
            CASRequestAction(ACTOR, 36);
        }
        if (OBJ_INTR_D_1528 >= 0) {
            OBJ_INTR_D_1528++;
            SysPostMessage(19, 4, ACTOR, ID(obj), 0, 0, 0, 0);
        } else {
            OBJ_INTR_D_1528--;
            SysPostMessage(19, 4, ACTOR, ID(obj), 0, 0, 0, 0);
        }
    } else if (message == 18 || message == 34 || message == 19 || message == 46) {
        uint8_t *actor = AT(ACTOR);
        if (!PLAYER(ACTOR)) {
            obj[0] |= 32;
            if (ANIM && (ANIM[10] & 8))
                EGSAnimShowDetailDef(ANIM);
            EGSDisplayRemoveDamage(obj);
            if (kind == 11)
                ObjectBeaconUpdate(obj, 0);
        } else {
            int32_t sound;
            if (obj[0] & 32)
                return;
            if ((obj[0] & 16) && (!obj[1] || !IntrHasItem(obj[1], INV(actor) + 60)))
                return;
            obj[0] |= 32;
            if (ID(actor) == ACTOR)
                UseActionStringMsg(ID(actor), kind, kind != 12 ? 40 : 38, flags);
            i = 1;
            sound = 24;
            if (obj[1]) {
                int32_t alt = gWeaponInfo[obj[1]].sound;
                if (alt >= 0)
                    sound = alt;
            }
            if (MODELS && kind != 12) {
                if (ANIM && (ANIM[10] & 8))
                    EGSAnimShowDetailDef(ANIM);
                EGSDisplayRemoveDamage(obj);
            }
            if (kind == 12 && PLAYER(ACTOR)) {
                i = 2;
                sound = (rand() & 1) ? 33 : 34;
                ObjectRefMultiSYSPOSTMSG4Ex(ID(obj), H(msg, 4), 18, 3, 0, 0, 0, 0);
            }
            ObjectIDGetPosition(ID(obj), &pos);
            ObjectPlaySong(kind, flags, 0, i, sound, 0, &pos);
            UseObject(ACTOR, obj);
        }
        if (gObjectInteractionCallback)
            gObjectInteractionCallback(ID(obj));
        SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)ID(obj) | 0xa0000, 0, 0, 0);
        LevelCheckObjectives(obj, kind, 0);
    } else if (message == 27) {
        if (kind == 11) {
            for (i = 0; i < D_80121D5E; i++) {
                int32_t id = OBJ_INTR_D_14C8[i];
                uint8_t *charge = AT(id);
                if (HEALTH(charge) > 0 && !(charge[39] & 2))
                    SysPostMessage(12, 2, id, id, 0, 0, 0, 0);
            }
            WeaponSetAmmo(gPlayerInfo, 34, 0);
            D_80121D64 = 0;
            D_80121D62 = 0;
        } else if (kind == 107) {
            for (i = 0; i < D_80121D6A; i++) {
                int32_t id = OBJ_INTR_D_1508[i];
                uint8_t *charge = AT(id);
                uint8_t timer = charge[0];
                if (!timer) {
                    int32_t j;
                    for (j = -1; j < 5; j++) {
                        uint8_t *near;
                        if (j < 0)
                            near = gPlayerInfo;
                        else {
                            if (npcList[j] < 0)
                                continue;
                            near = AT(npcList[j]);
                        }
                        if (ssDistGobjToGobj(id, ID(near)) < 320) {
                            charge[0] = 255;
                            if (HEALTH(charge) > 0 && !(charge[39] & 2))
                                SysPostMessage(12, 2, id, id, 0, 0, 0, 0);
                        }
                    }
                } else if (timer != 255) {
                    charge[0] = timer - 1;
                    if (!charge[0]) {
                        InterfaceMessage(0, OBJ_INTR_D_14B0, 120);
                        ObjectSetBlinkingRadar(ID(charge));
                    }
                }
            }
            SysPostMessage(27, 3, ID(obj), ID(obj), 0, 0, 0, 0);
        }
    } else if (message == 47) {
        if (!(obj[0] & 16))
            obj[0] |= 16;
    } else if (message == 25) {
        if (obj[0] & 16)
            obj[0] &= ~16;
    } else if (message == 6) {
        if (kind == 11 || kind == 107) {
            uint8_t *player = gPlayerInfo;
            uint32_t tick = gSystemTick[0];
            uint8_t ready = 0;
            uint8_t *charge;
            uint8_t **face;
            if (kind == 11) {
                int32_t cursor = D_80121D60;
                charge = AT(OBJ_INTR_D_14C8[cursor]);
                if (D_80121D64 + 64 < tick)
                    ready = cursor < D_80121D5E;
            } else {
                int32_t cursor = D_80121D6C;
                charge = AT(OBJ_INTR_D_1508[cursor]);
                if (D_80121D70 + 64 < tick && cursor < D_80121D6A)
                    ready = 1;
            }
            if (!ready)
                return;
            face = CollisionGobjGetFaceBelow(player);
            charge[39] &= ~2;
            POS(pos, player);
            pos.y = H(PTR(player, 12), 262) + 32;
            {
                uint8_t *frame = FRAME(charge);
                /* FORCED: pointer local holding &pos, used only as the EGSFrameSetPosition argument; it makes
                 * gcc load a2 before a1 (retail order, the bnez delay slot takes 'addiu a2,sp,32'). Passing
                 * &pos directly gives a1-then-a2 and 5,136 bytes. */
                Vec *pp = &pos;
                if (!W(frame, 32)) {
                    W(frame, 20) = pos.x;
                    W(frame, 24) = -pos.y;
                    W(frame, 28) = pos.z;
                } else
                    EGSFrameSetPosition((SfFrame *)frame, 0, (uint32_t *)pp);
            }
            if (*face)
                EGSFrameAddNode(FRAME(charge), PTR(*face, 12));
            EGSFrameUpdateHierarchy(FRAME(charge));
            CASRequestAction(ID(player), 37);
            if (kind == 11) {
                WeaponSubRound(player, 33);
                D_80121D62++;
                WeaponSetAmmo(player, 34, D_80121D62);
                D_80121D64 = tick;
                D_80121D60++;
            } else {
                WeaponSubRound(player, 36);
                D_80121D6C++;
                D_80121D70++;
                charge[0] = 120;
            }
        } else if (kind == 103)
            WeaponFlameThrower(gPlayerInfo, 1);
    } else if (message == 7) {
        if (kind == 103)
            WeaponFlameThrower(gPlayerInfo, 0);
    } else if (message == 12) {
        if (kind == 11 || kind == 107) {
            POS(pos, obj);
            DamageExplosion(ID(obj), &pos, 666);
            obj[39] |= 2;
            HEALTH(obj) = -1;
            return;
        }
        if (HEALTH(obj) > 0)
            return;
        SF3ObjIntrPostUse(gPlayerInfo, obj);
        if (gMultiPlayerFlag)
            SF3ObjIntrPostUse(gPlayer2Info, obj);
        if (obj[39] & 32)
            ObjectRadarRemove(ID(obj));
        else if (kind == 12)
            ObjectElectronicDestruction(obj, ACTOR);
    } else if (message == 39) {
        *(int32_t *)ARG = obj[39];
        **(uint16_t **)(msg + 16) = obj[0];
    } else if (message == 40) {
        obj[39] = *(int32_t *)ARG;
        obj[0] = **(uint16_t **)(msg + 16);
        if (kind != 11) {
            if (MODELS && (ANIM[10] & 8)) {
                if (kind != 12) {
                    if ((*(uint32_t *)obj & 40) == 32)
                        EGSAnimShowDetailDef(ANIM);
                } else if (HEALTH(obj) <= 0)
                    EGSAnimShowDetailDef(ANIM);
            }
        } else if (HEALTH(obj) > 0) {
            if (flags & 1) {
                if ((obj[0] & 32) && !(flags & 2)) {
                    ObjectBeaconUpdate(obj, 0);
                    obj[39] |= 2;
                } else
                    ANIM[8] &= ~8;
            } else if (flags & 2) {
                if (obj[0] & 32)
                    ANIM[8] &= ~8;
                else
                    ANIM[8] |= 8;
            }
        } else
            ANIM[8] |= 8;
    } else if (message == 2 && kind == 11 && flags != 1) {
        int16_t n = D_80121D5E;
        D_80121D5E = n + 1;
        OBJ_INTR_D_14C8[n] = INDEX;
        INTERACTObjInit(obj, 11, flags);
        EGSFrameCreateWithNode(ANIM + 12, 0);
    } else if (message == 2) {
        if (kind == 107) {
            int16_t n = D_80121D6A;
            D_80121D6A = n + 1;
            OBJ_INTR_D_1508[n] = INDEX;
            INTERACTObjInit(obj, 107, flags);
            EGSFrameCreateWithNode(ANIM + 12, 0);
        } else
            INTERACTObjInit(obj, kind, flags);
    }
#undef POS
#undef MODELS
#undef INV
#undef HEALTH
#undef FRAME
#undef ANIM
#undef PLAYER
#undef ARG
#undef ACTOR
#undef INDEX
#undef ID
#undef AT
#undef H
#undef W
#undef PTR
}

/* SF3 unit: obj_intr_post_use | SF3ObjIntrPostUse */
#include <stdint.h>

typedef struct {
    uint8_t flags;
    uint8_t reserved;
    int16_t id;
} InteractionObject;

extern int32_t UseStringAlreadyInList(int32_t, int32_t);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

void SF3ObjIntrPostUse(InteractionObject *source, InteractionObject *target)
{
    if ((uint8_t)UseStringAlreadyInList(source->id, target->id) && !(target->flags & 32))
        SysPostMessage(17, 5, source->id, target->id, source->id, 0, 0, 0);
}

