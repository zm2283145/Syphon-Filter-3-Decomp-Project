/* SF3 MAIN 0x8006D884 (780 bytes). iMovementGobjLean: leans the object toward its velocity, clamping the target to
 * +/-0xC16C1. Retail stores the unclamped value twice (in the branch delay slot and again in the in-range else arm),
 * so the else arm repeats the real assignment; accepted by user decision because that second store is in retail. */
typedef int int32_t; typedef unsigned char uint8_t; typedef unsigned int uint32_t;
typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
typedef struct { int32_t a, b; } Pair;
typedef struct Obj {
    uint8_t _0[0x20];
    VECTOR p20;
    uint8_t _30[0x50];
    VECTOR p80;
    uint8_t _90[0x10];
    VECTOR pA0;
    uint8_t _B0[0x40];
    int32_t fF0;
    int32_t fF4;
    int32_t fF8;
    uint8_t _FC[0x58];
    int32_t f154;
} Obj;
typedef struct GObj {
    int32_t _0[3];
    Obj *obj;
    uint32_t flags;
} GObj;
typedef struct Info { uint8_t _0[0xC]; uint8_t type; } Info;
extern VECTOR D_8010D4BC;
extern void func_800231BC(VECTOR *, Pair *);
#define OBJ_FLAG(g, n) ({ uint32_t _p = (uint32_t)(g)->flags; int32_t _b = (n); if (_p & 3) { _b = (_p & 3) * 8 + (n); _p &= ~3; } ((uint32_t *)_p)[_b >> 5] & (1 << (_b & 31)); })
void iMovementGobjLean(GObj *gobj) {
    VECTOR pos;
    VECTOR tgt;
    VECTOR p;
    Pair ang;
    VECTOR vel;
    Pair lim;
    VECTOR d;
    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            uint32_t mask = 1 << (bit & 31);
            return bits[word] & mask;
        }
    }
    tgt = D_8010D4BC;
    if (((Info *)gobj->flags)->type != 0x11) {
        pos = gobj->obj->p80;
        pos.vx <<= 12;
        pos.vy <<= 12;
        pos.vz <<= 12;
        if (testBit((uint32_t *)gobj->flags, 3) && ((Info *)gobj->flags)->type == 1 && !(gobj->obj->f154 & 0x80)) {
            p = gobj->obj->p20;
            p.vy = 0;
            func_800231BC(&p, &ang);
            if (pos.vz > 0x4FA4F ? ang.a >= 0x3321 : ang.a > 0xB320) {
                vel = gobj->obj->pA0;
                lim.a = -vel.vy * 4;
                if (lim.a > 0xC16C1) lim.a = 0xC16C1;
                else if (lim.a < -0xC16C1) lim.a = -0xC16C1;
                else lim.a = -vel.vy * 4;
                tgt.vz = lim.a - pos.vz;
                tgt.vz = tgt.vz / 8;
                goto done;
            }
        }
        tgt.vz = -(pos.vz / 2);
    done:
        vel = gobj->obj->pA0;
        tgt.vx = -(pos.vx + vel.vx) / 2;
        d.vx = tgt.vx - vel.vx;
        d.vy = tgt.vy - vel.vy;
        d.vz = tgt.vz - vel.vz;
        d.vy = 0;
        gobj->obj->fF0 += d.vx;
        gobj->obj->fF4 += d.vy;
        gobj->obj->fF8 += d.vz;
    }
}