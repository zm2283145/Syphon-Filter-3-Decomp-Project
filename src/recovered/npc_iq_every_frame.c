#include <stdint.h>

/* NPCIQEveryFrame (SF3 retail MAIN 0x8008132C, 5,156 bytes; SF2 0x8007ED60; SYPHON.MAP name). Port of the SF2 claude-match-main-b draft
   (rounds 8-9) to SF3, finished by claude match-ovl rounds 20-21. Per-frame NPC brain: counts down the NPC/AI timers, handles the hit-flinch
   request (bits 3/10) and the threat-driven kneel, runs the point-action script (timer, step advance, kneel/shoot flags), walks the path
   (arrival test, end-point messages, next-point pick, crouch/roll/vault point modes), and finally faces/moves the gobj (aim arm, random actions,
   kill-zone DamageGOBJ) and records the 'saw player' bit.
   SF3 deltas against SF2: info->kind at +228, 'kind != 31', DamageGOBJ attacker 'kind == 23', the point-action advance test gains
   '&& !(npc->f0 & 0x1000)'. Needs the assembler flag --gp-store-load-hazard.
   FORCED (see the FORCED comments): the empty asm barrier with the timer as input, the script pointer local with a mixed field re-read,
   the w/m single-use temporaries in nqTestBit, the npc alias 'n', the obj->npc and obj->npc->ai re-reads, the single-use pathInfo y
   temporary, and the wait counter spelled through the word view of w24. */
typedef struct { int32_t x, y, z; } NqV3;
typedef struct { int32_t x, y, z, pad; } NqV4;
typedef struct { int16_t x, y, z; uint16_t flags; int16_t pad[2]; } NqPathPt;
typedef struct { int16_t action; uint16_t time; int16_t randMask; uint16_t moveMode; int16_t flags; } NqStep;
typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } NqMatrix;
typedef struct { uint8_t pad00[12]; NqMatrix *matrix; } NqModel;
typedef struct { uint8_t pad00[64]; int32_t pos[3]; int32_t pad4c; int32_t vel[3]; uint8_t pad5c[170]; int16_t h106; uint8_t pad108[76]; uint32_t w154; } NqMove;
typedef union { uint32_t flags; struct { int16_t id; uint16_t hi; } s; } NqTarget0;
typedef struct { NqTarget0 w0; uint8_t pad04[228]; uint32_t we8; } NqTarget;
typedef struct { uint8_t pad00[6]; int16_t h6; int16_t health; int16_t attacker; } NqHealth;
typedef struct { uint8_t pad00[228]; int32_t kind; } NqInfo;
typedef struct {
    int32_t pos[3]; int32_t pad0c; NqV4 dir; NqStep *script; union { uint32_t w; struct { uint32_t step : 4, pad4 : 4, wait : 5, pad13 : 3, kneel : 5, sawPlayer : 1, pad22 : 10; } b; } w24; int16_t timer; uint16_t pad2a;
    uint32_t pad2c; int32_t action; uint8_t b34, mode, b36, b37, b38; int8_t b39; uint8_t b3a, b3b, b3c;
} NqAi;
typedef struct { union { uint32_t w; struct { uint32_t pad0 : 13, shoot : 1, pad14 : 18; } b; } f0; uint32_t f1; } NqNpcFlags;
typedef struct {
    NqNpcFlags fl; NqAi *ai; union { uint32_t w; struct { uint32_t ptMode : 4, aware : 2, pad6 : 26; } b; } w0c; uint16_t pad10; uint8_t point, b13, b14, b15, b16, b17;
} NqNpc;
typedef struct NqObj {
    int16_t pad00, id; uint32_t pad04; NqModel *model; NqMove *move; uint8_t *bits; NqTarget *target;
    NqHealth *health; NqNpc *npc; NqInfo *info;
} NqObj;
typedef struct { uint8_t pad00[36]; uint16_t h24; uint8_t pad26[4]; uint8_t b2a; uint8_t pad2b[33]; } NqGameObjInfo;

extern NqObj *gPlayerInfo, *gPlayer2Info;
extern NqObj **gGobjArray;
extern NqGameObjInfo *gameObjectsInfo;
extern uint8_t *gLevData2;
extern uint8_t gMultiPlayerFlag;
extern int32_t gExeTick;
extern int16_t D_80122596, pointActionMoveMode, aimID, D_8012258C, D_80122400;
extern int32_t D_80122554;
extern NqPathPt *pathInfo;
extern NqV4 D_801369E8;
extern NqV3 npcPos;
extern void (*sf3_npc_hook_second)(NqObj *);
extern int32_t npcGetThreatFromPC(NqObj *);
extern void npcRequestKneel(NqObj *);
extern void npcRequestKneelRelease(NqObj *);
extern void CASRequestAction(int32_t, int32_t);
extern void NPCSound(int32_t, NqMove *, int32_t, int32_t);
extern void doPointAction(NqObj *, int32_t);
extern int rand(void);
extern void NPCThrowGrenade(NqObj *, NqV3 *);
extern void sf_func_8008022C(NqPathPt *, NqObj *, int32_t);
extern void NPCRethinkNextPoint(NqObj *, NqPathPt *);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
extern int32_t NPCPickNextPoint(NqObj *, NqPathPt *, int32_t);
extern void npcMovementGobjSetPathEndPoints(NqObj *, int32_t, int32_t, int32_t);
extern void GTEMath_VectorNormal(NqV4 *, NqV4 *);
extern void MovementGobjSetOrientationXZ(NqObj *, NqV4 *, int32_t);
extern void NPCFaceDirection(NqObj *, NqV4 *);
extern void MovementGobjRegisterCharacterMovement(NqObj *, NqV4 *, int32_t);
extern void DamageGOBJ(int32_t, int32_t, int32_t, int32_t, int32_t);
extern void NPCRandomActions(NqObj *);
static inline int32_t nqTestBit(uint8_t *p, int32_t n)
{
    uint32_t *b = (uint32_t *)p;

    if ((uint32_t)b & 3) {
        n += ((uint32_t)b & 3) * 8;
        b = (uint32_t *)((uint32_t)b & ~3);
    }
    {
        /* FORCED: single-use w/m temporaries - the mask is built before the word load (li a3,1 right after the andi); plain 'b[n >> 5] & (1 << (n & 31))' or w only differs */
        int32_t w = n >> 5;
        uint32_t m = 1 << (n & 31);

        return b[w] & m;
    }
}

void NPCIQEveryFrame(NqObj *obj)
{
    NqNpcFlags f;
    NqV3 cad;
    NqV3 target;
    NqV3 pos;
    NqV3 off;
    NqNpc *npc;
    NqAi *ai;
    NqStep *step;
    int32_t aim, y, tid, cur, mode, action, index, point, kind, id, a, b;
    NqObj *tobj;
    NqTarget *tgt;

    npc = obj->npc;
    ai = npc->ai;
    mode = ai->mode;
    if (npc->b16 != 0 && npc->b16 < 255)
        npc->b16--;
    if (npc->b17 != 0 && npc->b17 < 255)
        npc->b17--;
    if (ai->b38 != 0)
        ai->b38--;
    if (ai->b39 > 0) {
        ai->b39--;
        if (ai->b39 == 0) {
            ai->b39--;
            npc->fl.f1 |= 0x200000;
        }
    }
    if (ai->action == 62) {
        if (ai->b34 != 0) {
            if (npc->b16 == 0 && !(obj->target->w0.flags & 0x200000) && npcGetThreatFromPC(obj) >= 2744) {
                ai->w24.b.kneel = 0;
                npcRequestKneel(obj);
            }
            ai->b34--;
        } else
            ai->action = 0;
    }
    if (ai->b36 != 0) {
        ai->b36--;
        if (ai->b36 == 15) {
            uint8_t *flagp = obj->bits;

            if (nqTestBit(flagp, 3) && D_80122596 != obj->id && !nqTestBit(flagp, 10)) {
                CASRequestAction(obj->id, 46);
                ai->action = 46;
                D_80122596 = obj->id;
            }
        }
    } else if (obj->target->we8 & 0x8000) {
        if (obj == gPlayerInfo || obj == gPlayer2Info)
            kind = obj->info->kind;
        else
            kind = gameObjectsInfo[obj->id].h24 & 0x3F;
        if (kind != 31) {
            id = obj->target->w0.s.id;
            if (id == gPlayerInfo->id || (gMultiPlayerFlag && id == gPlayer2Info->id)) {
                if (npc->fl.f0.w & 0x40) {
                    if (obj->health->h6 > 200) {
                        if (npc->b13 < 80)
                            npc->b13 += 20;
                        else
                            npc->b13 -= 20;
                        if (obj->bits[12] == 2)
                            npcRequestKneelRelease(obj);
                        else
                            npcRequestKneel(obj);
                    }
                    ai->b36 = 20;
                }
            }
        }
    }
    if (npc->w0c.w & 0x30) {
        if (((gExeTick + obj->id) & 0x1F) == 0)
            NPCSound(0, obj->move, 960, obj->id);
    }
    if (npc->fl.f0.w & 0x100) {
        index = ai->w24.b.step;
        step = ai->script; /* FORCED: pointer local for the script; the doPointAction arm below re-reads ai->script (no call between) as retail does */
        {
            uint16_t t;

            t = ai->timer;
            __asm__ volatile ("" : : "r"(t)); /* FORCED: empty asm barrier - keeps the timer lhu after lw script and gives t a0 (extra ref) */
            action = step[index].action;
            pointActionMoveMode = step[index].moveMode;
            if (t == 0x7FFE || t == 0x7FFF)
                doPointAction(obj, ai->script[index].action);
            else
                ai->timer = t - 1;
        }
        mode = pointActionMoveMode;
        if (ai->timer <= 0 || (npc->fl.f1 & 0x2000) || (action == 11 && (npc->w0c.w & 0x30) == 0x20 && !(npc->fl.f0.w & 0x1000))) {
            index++;
            if (action == 0) {
                npc->fl.f0.w &= ~0x100;
                ai->timer = 0;
                ai->w24.b.step = 0;
                npc->fl.f0.w = (npc->fl.f0.w | 0x200) & ~0x2000;
                npc->fl.f1 &= ~0x2000;
                mode = ai->mode;
                ai->w24.b.wait = 0;
            } else {
                ai->timer = ai->script[index].time;
                if (ai->script[index].randMask)
                    ai->timer += ai->script[index].randMask & rand();
                npc->fl.f0.b.shoot = ai->script[index].flags;
                if (npc->fl.f0.w & 0x2000)
                    ai->w24.b.kneel = 0;
                doPointAction(obj, ai->script[index].action);
                ai->w24.b.step = index;
            }
        }
        D_801369E8 = ai->dir;
    } else if (npc->fl.f1 & 0x800) {
        cad.x = pathInfo[npc->b14].x;
        cad.y = pathInfo[npc->b14].y;
        cad.z = pathInfo[npc->b14].z;
        NPCThrowGrenade(obj, &cad);
        D_801369E8 = ai->dir;
    }
    f = npc->fl;
    if (!(f.f0.w & 0x100)) {
        if (pathInfo == 0) {
            mode = 6;
            goto face;
        }
        if ((f.f0.w & 0x400) || (!(f.f0.w & 0x800000) && (f.f0.w & 0x30000)))
            mode = 6;
        else if (!(f.f0.w & 0x200)) {
            target.x = pathInfo[npc->point].x;
            target.y = pathInfo[npc->point].y;
            target.z = pathInfo[npc->point].z;
            off.x = obj->move->vel[0] / 4096;
            off.y = obj->move->vel[1] / 4096;
            off.z = obj->move->vel[2] / 4096;
            pos.x = obj->move->pos[0] + off.x;
            pos.y = obj->move->pos[1] + off.y;
            pos.z = obj->move->pos[2] + off.z;
            D_801369E8.x = target.x - pos.x;
            D_801369E8.y = target.y - pos.y;
            D_801369E8.z = target.z - pos.z;
            if (ai->dir.x * D_801369E8.x + ai->dir.z * D_801369E8.z <= 0) {
                cur = npc->point;
                if (cur == npc->b15) {
                    if (npc->fl.f0.w & 0x18000000) {
                        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x90000 | (((cur << 9) | obj->id) & 0xFFFF), 0, 0, 0);
                        mode = 6;
                        obj->npc->fl.f0.w = (obj->npc->fl.f0.w | 0x20000) & ~0x800000;
                        npc->fl.f0.w &= ~0x10000000;
                        npc->fl.f0.w &= ~0x08000000;
                    }
                    npc->b15 = 255;
                } else if (npc->fl.f1 & 0x4000000)
                    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x90000 | (((cur << 9) | obj->id) & 0xFFFF), 0, 0, 0);
                npc->fl.f0.w &= ~0x80000;
                if (!((npc->fl.f0.w & 0x1000) || (npc->w0c.w & 0x30) == 0x10) || (npc->fl.f0.w & 0x800000))
                    sf_func_8008022C(pathInfo, obj, 0);
                else
                    sf_func_8008022C(pathInfo, obj, 6);
            }
            if (f.f0.w & 0x80000) {
                if (!(f.f0.w & 0x800000))
                    NPCRethinkNextPoint(obj, pathInfo);
                npc->fl.f0.w &= ~0x80000;
            }
        }
        f = npc->fl;
        if ((f.f0.w & 0x200) && (obj->move->w154 & 0x40000)) {
            if (((ai->w24.w >> 8) & 0x1F) == 0) {
                if (mode != 6) {
                    NqNpc *n = obj->npc; /* FORCED: duplicate alias of npc */

                    point = npc->point;
                    if (!(n->fl.f1 & 0x40))
                        n->w0c.b.ptMode = (pathInfo[point].flags & 0xF0) >> 4;
                    if (obj->npc->fl.f1 & 0x40000) { /* FORCED: re-read of obj->npc (npc holds it, no call between) */
                        if (sf3_npc_hook_second)
                            sf3_npc_hook_second(obj);
                    }
                    if (NPCPickNextPoint(obj, pathInfo, point)) {
                        target.x = pathInfo[npc->point].x;
                        target.y = pathInfo[npc->point].y;
                        target.z = pathInfo[npc->point].z;
                        npcMovementGobjSetPathEndPoints(obj, point, npc->point, 0);
                        ai->dir.x = target.x - npcPos.x;
                        ai->dir.y = target.y - npcPos.y;
                        ai->dir.z = target.z - npcPos.z;
                        y = pathInfo[point].y; /* FORCED: single-use int temp (lh, not lhu) */
                        obj->move->h106 = y;
                        GTEMath_VectorNormal(&ai->dir, &ai->dir);
                        D_801369E8 = ai->dir;
                        npc->fl.f0.w &= ~0x200;
                        if (npc->w0c.w & 0x30) {
                            a = (pathInfo[npc->point].flags & 0xF00) >> 8;
                            b = (pathInfo[ai->b3c].flags & 0xF00) >> 8;
                            if (a == b) {
                                ai->w24.b.kneel = 0;
                                if (a == 4)
                                    npcRequestKneel(obj);
                                else if (a == 5) {
                                    mode = 8;
                                    MovementGobjSetOrientationXZ(obj, &ai->dir, 0);
                                    CASRequestAction(obj->id, 46);
                                    ai->action = 46;
                                } else if (a == 6) {
                                    mode = 8;
                                    MovementGobjSetOrientationXZ(obj, &ai->dir, 0);
                                    CASRequestAction(obj->id, 111);
                                    ai->action = 111;
                                }
                            } else if (a == 6) {
                                if (obj->bits[12] == 2 && !(f.f0.w & 0x4000)) {
                                    CASRequestAction(obj->id, 12);
                                    npc->fl.f0.w |= 0x4000;
                                }
                                npc->b16 = 255;
                                mode = 8;
                            }
                        }
                    } else
                        mode = 6;
                }
                if (mode == 6)
                    sf_func_8008022C(pathInfo, obj, 0);
            } else {
                mode = 6;
                /* FORCED: wait counter via the word view of w24 (the wait bitfield test/increment is 4 bytes longer) */
                ai->w24.w = (ai->w24.w & ~0x1F00) | ((((ai->w24.w >> 8) & 0x1F) + 1) & 0x1F) << 8;
            }
        }
    }
face:
    f = npc->fl;
    if (f.f0.w & 0x400)
        NPCFaceDirection(obj, &ai->dir);
    else if (npc->w0c.w & 0x1000)
        MovementGobjRegisterCharacterMovement(obj, 0, 6);
    else if (mode == 6 || npc->point == ai->b3c || (f.f0.w & 0x200)) {
        if ((npc->fl.f0.w & 2) && obj->health->health > 0 && ai->b37 > 20) {
            id = obj->health->attacker;
            if (!((id == gPlayerInfo->id || (gMultiPlayerFlag && id == gPlayer2Info->id))
                  && gGobjArray[id]->info->kind == 23))
                id = -1;
            DamageGOBJ(id, id, obj->id, 0x7FFF, 77);
        } else {
          if (npc->fl.f1 & 0x800) {
            D_801369E8.y = 0;
            MovementGobjRegisterCharacterMovement(obj, &D_801369E8, 6);
          } else if ((npc->w0c.w & 0x30) == 0x20
                   && !(!(obj->target->w0.flags & 0x20000) && (npc->fl.f0.w & 0x800) && ai->b3b > 20 && obj->id == aimID)) {
            tgt = obj->target;
            aim = 0;
            tobj = 0;
            tid = tgt->w0.s.id;
            if (tid >= 0)
                tobj = gGobjArray[tid];
            if (tobj == 0 || !(tgt->w0.flags & 0xA0000)) {
                if (gameObjectsInfo[obj->id].b2a == 2
                    && (tid == gPlayerInfo->id || (gMultiPlayerFlag && tid == gPlayer2Info->id)))
                    aim = 1;
                else {
                    D_801369E8.x = 0;
                    D_801369E8.z = 0;
                }
            } else if (tid != gPlayerInfo->id && !(gMultiPlayerFlag && tid == gPlayer2Info->id)) {

                NqMatrix *m = tobj->model->matrix;

                target.x = m->t[0];
                target.y = m->t[1];
                target.z = m->t[2];
                target.y = -target.y;
                D_801369E8.x = target.x - npcPos.x;
                D_801369E8.y = target.y - npcPos.y;
                D_801369E8.z = target.z - npcPos.z;
                D_801369E8.y = 0;
                GTEMath_VectorNormal(&D_801369E8, &D_801369E8);
            } else if (gLevData2[44] || (npc->fl.f1 & 0x1000))
                aim = 1;
            if (aim) {
                /* FORCED: obj->npc->ai re-read (npc/ai hold it) */
                D_801369E8.x = obj->npc->ai->pos[0] - npcPos.x;
                D_801369E8.y = obj->npc->ai->pos[1] - npcPos.y;
                D_801369E8.z = obj->npc->ai->pos[2] - npcPos.z;
            }
            D_801369E8.y = 0;
            MovementGobjRegisterCharacterMovement(obj, &D_801369E8, 6);
          } else
            MovementGobjRegisterCharacterMovement(obj, 0, 6);
        }
        if ((npc->w0c.w & 0x30) == 0x20 && !(f.f0.w & 0x100) && ai->action == 0)
            NPCRandomActions(obj);
    } else {
        NqMatrix *m;

        ai->b3b = 0;
        m = obj->model->matrix;
        target.x = m->m[0][2];
        target.y = m->m[1][2];
        target.z = m->m[2][2];
        target.y = -target.y;
        if (mode == 8 && ai->w24.b.sawPlayer && obj->bits[12] != 2 && (f.f0.w & 0x200) && ai->action == 0) {
            CASRequestAction(obj->id, 72);
            ai->action = 72;
        }
        MovementGobjRegisterCharacterMovement(obj, &D_801369E8, mode);
    }
    CASRequestAction(obj->id, 5);
    ai->w24.b.sawPlayer = nqTestBit(obj->bits, 1) != 0;
    if (D_8012258C && D_80122554)
        SysPostMessage(24, 4, obj->id, D_80122400, 0, 0, 0, 0);
}