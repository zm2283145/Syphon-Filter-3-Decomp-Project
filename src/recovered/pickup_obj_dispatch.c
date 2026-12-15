typedef int int32_t; typedef short int16_t; typedef unsigned short uint16_t; typedef unsigned char uint8_t;

typedef struct { int32_t snd; uint8_t pad4[0x26]; uint8_t kind; uint8_t pad2B[5]; int32_t next; uint8_t pad34[0x16]; int16_t sub; } XEnt;
typedef struct { uint8_t pad0[4]; uint8_t *on; uint8_t pad8[0xC]; } Snd;
typedef struct { uint8_t pad0[8]; uint8_t b8; uint8_t pad9; uint8_t bA; } Sub8;
typedef struct { uint8_t pad0[0x108]; int16_t x, y, z; } Body;
typedef struct { union { int32_t w; struct { uint8_t fl; uint8_t b1; int16_t type; } s; } u; uint8_t pad4[4]; Sub8 *p8; Body *pC; } Obj;
typedef struct { uint16_t msg; uint16_t pad2; int32_t a4; int32_t idx; union { int32_t id; int32_t *p; } arg; } Msg;
typedef struct { int32_t vx, vy, vz; } V3;

extern XEnt *D_80121BFC;
extern Obj **D_80121C00;
extern Snd *D_801222EC;

void func_800AF3E8(int32_t a, Obj *o, int32_t k, int32_t s);
void func_80099D14(Obj *o, int32_t a, int32_t b, int32_t c);
void func_80099DC4(Obj *o, int32_t a, int32_t b, int32_t c, int32_t d);
void func_80099E34(Obj *o);
void func_80099E14(Obj *o);
void func_80044FA4(int32_t t, V3 *v);
uint8_t func_800AD104(int32_t id, int32_t t);
void func_8002B608(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
void func_800AE268(int32_t id, Obj *o, int32_t s, int32_t b);
void func_800AD698(int32_t id, Obj *o, int32_t n);
void func_80046EE8(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
void func_800AD7E8(int32_t id, int32_t t);
uint8_t PickupObjectTake(int32_t id, uint8_t manual);
void PickupItemFromCrateComplete(int32_t id, int32_t index, int32_t arg);
void func_80018384(Sub8 *p);
void func_8016733C(uint8_t *o, int32_t k, int32_t s);

void PICKUPObjDispatch(Msg *m)
{
    Obj *obj;
    int32_t kind;
    int32_t sub;
    uint8_t fl;
    int32_t id;
    int32_t snd;
    int32_t i;
    V3 v;
    V3 pos;
    Body *b;
    Sub8 *p;
    int32_t msg;

    obj = D_80121C00[m->idx];
    kind = D_80121BFC[obj->u.s.type].kind;
    sub = D_80121BFC[obj->u.s.type].sub;
    msg = m->msg;
    if (msg == 9) {
        if ((obj->u.w & 0x24) == 4)
            func_800AF3E8(m->a4, obj, kind, sub);
    } else if (msg == 5) {
        if (*D_801222EC[D_80121BFC[m->idx].snd].on != 0 && kind != 0x47) {
            func_80099D14(obj, 1, 0, 0);
            func_80099DC4(obj, 1, 0, 1, 0);
        }
    } else if (msg == 4) {
        if (*D_801222EC[D_80121BFC[m->idx].snd].on != 0 && kind != 0x47) {
            func_80099E34(obj);
            func_80099E14(obj);
        }
    } else if (msg == 16) {
        fl = obj->u.s.fl;
        if (!(fl & 4)) {
            id = m->arg.id;
            if (!(fl & 0x20)) {
                if (kind != 0x47) {
                    func_80044FA4(obj->u.s.type, &v);
                    b = D_80121C00[id]->pC;
                    pos.vx = b->x;
                    pos.vy = b->y;
                    pos.vz = b->z;
                    snd = 0x15;
                    if (v.vy < pos.vy + 0x40)
                        snd = 0x14;
                    if (!func_800AD104(id, obj->u.s.type)) {
                        obj->u.s.fl |= 4;
                        func_8002B608(snd, 4, obj->u.s.type, id, 0, 0, 0, 0);
                        if (kind != 0x49) {
                            func_800AE268(id, obj, sub, obj->u.s.b1);
                        } else {
                            func_800AD698(id, obj, 0x28);
                            func_80046EE8(obj->u.s.type, obj->u.s.type, 0x10, 5, id, 0, 0, 0);
                        }
                    }
                } else {
                    obj->u.s.fl = fl | 4;
                    func_800AF3E8(id, obj, kind, sub);
                }
            }
        }
    } else if (msg == 17) {
        fl = obj->u.s.fl;
        if (fl & 4) {
            id = m->arg.id;
            if (kind == 0x47) {
                obj->u.s.fl = fl & 0xFB;
            } else if (func_800AD104(id, obj->u.s.type)) {
                obj->u.s.fl &= 0xFB;
                func_800AD7E8(id, obj->u.s.type);
                func_8002B608(0x17, 4, obj->u.s.type, id, 0, 0, 0, 0);
                if (kind == 0x49)
                    func_80046EE8(obj->u.s.type, obj->u.s.type, 0x11, 5, id, 0, 0, 0);
            }
        }
    } else if (msg == 20 || msg == 21) {
        PickupObjectTake(m->a4, 1);
        if (kind == 0x49) {
            i = obj->u.s.type;
            PickupItemFromCrateComplete(m->a4, i, kind);
            while ((i = D_80121BFC[i].next) != -1) {
                if (!(D_80121C00[i]->u.s.fl & 0x20))
                    PickupItemFromCrateComplete(m->a4, i, D_80121BFC[i].kind);
            }
        }
        fl = obj->u.s.fl;
        if (fl & 0x20)
            obj->u.s.fl = fl & 0xFB;
    } else if (msg == 39) {
        *m->arg.p = obj->u.s.fl;
    } else if (msg == 40) {
        obj->u.s.fl = *m->arg.p;
        if ((obj->u.s.fl & 0x20) && *D_801222EC[D_80121BFC[m->idx].snd].on != 0) {
            p = obj->p8;
            if (p->bA & 8) {
                if (kind != 0x47)
                    func_80018384(p);
                else
                    p->b8 |= 8;
            }
        }
    } else if (msg == 2) {
        func_8016733C((uint8_t *)obj, kind, sub);
    }
}
